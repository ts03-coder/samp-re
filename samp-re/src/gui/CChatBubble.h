// Chat text above a player's head.
#pragma once
#include "../core/Base.h"
#include "../net/Pools.h"

struct ChatBubbleEntry {
    int      m_bActive;         // +0x000
    char     m_szText[0x100];   // +0x004 up to 0x90 characters, wrapped at 0x24
    uint32_t m_shownAt;         // +0x104 GetTickCount
    uint32_t m_duration;        // +0x108 ms
    uint32_t m_color;           // +0x10C ARGB
    float    m_fDrawDistance;   // +0x110
    int      m_nLines;          // +0x114
};
VALIDATE_SIZE(ChatBubbleEntry, 0x118);
class CChatBubble {
public:
    ChatBubbleEntry m_entries[MAX_PLAYERS];   // +0x0 by player id

    CChatBubble* Construct() { return samp::Thiscall<CChatBubble*>(0x10066670, this); }
    void Add(uint16_t player, const char* text, uint32_t rgba, float dist, int duration) {
        samp::Thiscall<void>(0x100666A0, this, player, text, rgba, dist, duration);
    }
    void Draw() { samp::Thiscall<void>(0x10066760, this); }

    // Implementations of the methods above that are called through their original addresses.
    CChatBubble* ConstructImpl();
    void AddImpl(uint16_t player, const char* text, uint32_t rgba, float dist, int duration);
    void DrawImpl();
};
