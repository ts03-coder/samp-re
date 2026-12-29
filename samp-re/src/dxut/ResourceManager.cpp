// DXUTgui: CGrowableArray and CDXUTDialogResourceManager (shared fonts, textures, sprite, state block).
// Not rebuilt because nothing calls them: the manager's destructor 0x1008C610, OnDestroyDevice 0x10086930, 0x1008C850 (font replacement),
// RemoveAll for textures 0x10089370 and fonts 0x100893B0, CGrowableArray::Insert 0x10089470.
#include <cstdio>
#include <cstring>
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "../core/D3DX.h"
#include "DXUT.h"

dxut::CDXUTDialogResourceManager* dxut::CDXUTDialogResourceManager::ConstructImpl() {
    m_TextureCache = {};
    m_FontCache = {};
    m_pd3dDevice = nullptr;
    m_pStateBlock = nullptr;
    m_pSprite = nullptr;
    return this;
}

long dxut::CDXUTDialogResourceManager::OnCreateDeviceImpl(void* device) {
    m_pd3dDevice = device;
    for (int i = 0; i < m_FontCache.m_nSize; ++i)
        if (const long hr = CreateFont_(i); hr < 0) return hr;
    for (int i = 0; i < m_TextureCache.m_nSize; ++i)
        if (const long hr = CreateTexture(i); hr < 0) return hr;
    if (const long hr = d3dx::CreateSprite(device, &m_pSprite); hr < 0) return hr;
    dxut::CDXUTIMEEditBox::StaticOnCreateDevice();
    return S_OK;
}

long dxut::CDXUTDialogResourceManager::OnResetDeviceImpl() {
    for (int i = 0; i < m_FontCache.m_nSize; ++i)
        if (void* font = m_FontCache.m_pData[i]->pFont) ComCall<long, 0x44>(font);
    if (m_pSprite) ComCall<long, 0x34>(m_pSprite);
    ComCall<long, 0xEC>(m_pd3dDevice, 1u, &m_pStateBlock);   // CreateStateBlock(D3DSBT_ALL)
    return S_OK;
}

void dxut::CDXUTDialogResourceManager::OnLostDeviceImpl() {
    for (int i = 0; i < m_FontCache.m_nSize; ++i)
        if (void* font = m_FontCache.m_pData[i]->pFont) ComCall<long, 0x40>(font);
    if (m_pSprite) ComCall<long, 0x30>(m_pSprite);
    if (m_pStateBlock) {
        ComCall<unsigned long, 0x08>(m_pStateBlock);
        m_pStateBlock = nullptr;
    }
}

int dxut::CDXUTDialogResourceManager::AddFont(const char* face, int height, int weight) {
    for (int i = 0; i < m_FontCache.m_nSize; ++i) {
        const DXUTFontNode* node = m_FontCache.m_pData[i];
        if (!_strnicmp(node->strFace, face, 0x103) && node->nHeight == height && node->nWeight == weight) return i;
    }
    auto* node = static_cast<DXUTFontNode*>(samp::crt::New(sizeof(DXUTFontNode)));
    if (!node) return -1;
    std::memset(node, 0, sizeof *node);
    StringCchCopyA_(node->strFace, sizeof node->strFace, face);
    node->nHeight = height;
    node->nWeight = weight;
    m_FontCache.Add(node);
    const int index = m_FontCache.m_nSize - 1;
    if (m_pd3dDevice) CreateFont_(index);
    return index;
}

int dxut::CDXUTDialogResourceManager::AddTexture(const char* filename) {
    for (int i = 0; i < m_TextureCache.m_nSize; ++i)
        if (!_strnicmp(m_TextureCache.m_pData[i]->strFilename, filename, 0x103)) return i;
    auto* node = static_cast<DXUTTextureNode*>(samp::crt::New(sizeof(DXUTTextureNode)));
    if (!node) return -1;
    std::memset(node, 0, sizeof *node);
    StringCchCopyA_(node->strFilename, sizeof node->strFilename, filename);
    m_TextureCache.Add(node);
    const int index = m_TextureCache.m_nSize - 1;
    if (m_pd3dDevice) CreateTexture(index);
    return index;
}

// SA-MP change: the font is wrapped in the 0x100EA3B8 proxy (same as in CFonts). D3DXCreateFont errors aren't checked.
long dxut::CDXUTDialogResourceManager::CreateFont_(unsigned index) {
    DXUTFontNode* node = m_FontCache.m_pData[index];
    if (node->pFont) {
        ComCall<unsigned long, 0x08>(node->pFont);
        node->pFont = nullptr;
    }
    d3dx::CreateD3DXFont(m_pd3dDevice, node->nHeight, 0, node->nWeight, 1, 0, 1, 0, 0, 0,
                        static_cast<const char*>(node->strFace), &node->pFont);
    auto* proxy = static_cast<uintptr_t*>(samp::crt::New(8));
    if (proxy) proxy[0] = samp::VA(0x100EA3B8);
    proxy[1] = reinterpret_cast<uintptr_t>(node->pFont);
    node->pFont = proxy;
    char trace[0x104];   // the string isn't printed anywhere
    std::snprintf(trace, sizeof trace, "CDXUTDialogResourceManager::CreateFont(pFont=0x%X,pD3DDevice=0x%X)",
                  reinterpret_cast<unsigned>(node->pFont), reinterpret_cast<unsigned>(m_pd3dDevice));
    return S_OK;
}

long dxut::CDXUTDialogResourceManager::CreateTexture(unsigned index) {
    DXUTTextureNode* node = m_TextureCache.m_pData[index];
    if (!node->strFilename[0]) return S_OK;
    char path[0x104];
    long hr = dxut::DXUTFindDXSDKMediaFileCch(&path[0], 0x104, static_cast<const char*>(node->strFilename));
    if (hr < 0) return hr;
    unsigned info[7];   // D3DXIMAGE_INFO: width, height, …
    hr = d3dx::CreateTextureFromFileEx(m_pd3dDevice, &path[0], d3dx::kDefault, d3dx::kDefault, d3dx::kDefault, 0, 0, 1,
                                       d3dx::kDefault, d3dx::kDefault, 0, &info[0], nullptr, &node->pTexture);
    if (hr < 0) return hr;
    node->dwWidth = info[0];
    node->dwHeight = info[1];
    return S_OK;
}

void InjectDxutResourceManagerHooks() {
    RH_METHOD("IntArray::SetAt", 0x1007B930, &dxut::IntArray::SetAt);
    RH_METHOD("IntArray::SetSizeInternal", 0x1007B9B0, &dxut::IntArray::SetSizeInternal);
    RH_METHOD("IntArray::SetSize", 0x1007C110, &dxut::IntArray::SetSize);
    RH_METHOD("IntArray::Add", 0x1007C120, &dxut::IntArray::Add);
    RH_METHOD("ControlArray::SetSizeInternal", 0x10086280, &dxut::ControlArray::SetSizeInternal);
    RH_METHOD("ControlArray::SetSize", 0x100892F0, &dxut::ControlArray::SetSize);
    RH_METHOD("ControlArray::Add", 0x10089300, &dxut::ControlArray::Add);
    RH_METHOD("ElementHolderArray::SetSizeInternal", 0x10086310, &dxut::ElementHolderArray::SetSizeInternal);
    RH_METHOD("ElementHolderArray::SetSize", 0x10089330, &dxut::ElementHolderArray::SetSize);
    RH_METHOD("ElementHolderArray::Add", 0x10089340, &dxut::ElementHolderArray::Add);
    RH_METHOD("TextureNodeArray::SetSizeInternal", 0x100863A0, &dxut::TextureNodeArray::SetSizeInternal);
    RH_METHOD("TextureNodeArray::Add", 0x10089380, &dxut::TextureNodeArray::Add);
    RH_METHOD("FontNodeArray::SetSizeInternal", 0x10086430, &dxut::FontNodeArray::SetSizeInternal);
    RH_METHOD("FontNodeArray::Add", 0x100893C0, &dxut::FontNodeArray::Add);
    RH_METHOD("ElementArray::SetSizeInternal", 0x100864C0, &dxut::ElementArray::SetSizeInternal);
    RH_METHOD("ElementArray::SetSize", 0x100893F0, &dxut::ElementArray::SetSize);
    RH_METHOD("ElementArray::Add", 0x10089400, &dxut::ElementArray::Add);
    RH_METHOD("ListItemArray::SetSizeInternal", 0x10086550, &dxut::ListItemArray::SetSizeInternal);
    RH_METHOD("ListItemArray::SetSize", 0x10089430, &dxut::ListItemArray::SetSize);
    RH_METHOD("ListItemArray::Add", 0x10089440, &dxut::ListItemArray::Add);
    RH_METHOD("LocaleArray::SetSizeInternal", 0x10086670, &dxut::LocaleArray::SetSizeInternal);
    RH_METHOD("LocaleArray::SetSize", 0x10089510, &dxut::LocaleArray::SetSize);
    RH_METHOD("LocaleArray::Add", 0x10089520, &dxut::LocaleArray::Add);
    RH_METHOD("CDXUTDialogResourceManager::CDXUTDialogResourceManager", 0x1008C5F0, &dxut::CDXUTDialogResourceManager::ConstructImpl);
    RH_METHOD("CDXUTDialogResourceManager::OnCreateDevice", 0x1008C6D0, &dxut::CDXUTDialogResourceManager::OnCreateDeviceImpl);
    RH_METHOD("CDXUTDialogResourceManager::OnResetDevice", 0x10086870, &dxut::CDXUTDialogResourceManager::OnResetDeviceImpl);
    RH_METHOD("CDXUTDialogResourceManager::OnLostDevice", 0x100868D0, &dxut::CDXUTDialogResourceManager::OnLostDeviceImpl);
    RH_METHOD("CDXUTDialogResourceManager::AddFont", 0x1008C760, &dxut::CDXUTDialogResourceManager::AddFont);
    RH_METHOD("CDXUTDialogResourceManager::AddTexture", 0x10089640, &dxut::CDXUTDialogResourceManager::AddTexture);
    RH_METHOD("CDXUTDialogResourceManager::CreateFont", 0x1008BFE0, &dxut::CDXUTDialogResourceManager::CreateFont_);
    RH_METHOD("CDXUTDialogResourceManager::CreateTexture", 0x10087320, &dxut::CDXUTDialogResourceManager::CreateTexture);
}
