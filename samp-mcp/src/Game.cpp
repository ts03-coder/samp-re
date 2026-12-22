#include "Game.h"
#include "core/Version.h"
#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <deque>
#include <memory>
#include <mutex>

namespace game_link {
namespace {
struct Task {
    std::function<void()> work;
    std::string error;
    bool failed = false;
    HANDLE done = CreateEventA(nullptr, TRUE, FALSE, nullptr);
    ~Task() { CloseHandle(done); }
};
std::mutex g_mutex;
std::deque<std::shared_ptr<Task>> g_tasks;
std::atomic<DWORD> g_thread = 0;   // the thread the hook is on

void Run(Task& task) {
    try {
        task.work();
    } catch (const std::exception& e) {
        task.failed = true;
        task.error = e.what();
    } catch (...) {   // /EHa: access violations end up here too
        task.failed = true;
        task.error = "exception (probably access violation) in the main thread";
    }
    SetEvent(task.done);
}

// GTA calls PeekMessage every frame, so there is no need to patch game code for this.
LRESULT CALLBACK MessageHook(int code, WPARAM wParam, LPARAM lParam) {
    static bool busy = false;
    if (code >= 0 && !busy) {
        busy = true;
        for (;;) {
            std::shared_ptr<Task> task;
            {
                std::lock_guard lock(g_mutex);
                if (g_tasks.empty()) break;
                task = g_tasks.front();
                g_tasks.pop_front();
            }
            Run(*task);
        }
        busy = false;
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

BOOL CALLBACK FindWindowProc(HWND wnd, LPARAM out) {
    DWORD pid = 0;
    char name[64]{};
    GetWindowThreadProcessId(wnd, &pid);
    GetClassNameA(wnd, name, sizeof name);
    if (pid != GetCurrentProcessId() || std::strcmp(name, "Grand theft auto San Andreas")) return TRUE;
    *reinterpret_cast<HWND*>(out) = wnd;
    return FALSE;
}

std::string Convert(const char* s, int size, UINT from, UINT to) {
    if (!size) return {};
    std::wstring wide(static_cast<size_t>(MultiByteToWideChar(from, 0, s, size, nullptr, 0)), 0);
    MultiByteToWideChar(from, 0, s, size, wide.data(), static_cast<int>(wide.size()));
    std::string out(static_cast<size_t>(WideCharToMultiByte(to, 0, wide.data(), static_cast<int>(wide.size()), nullptr, 0, nullptr, nullptr)), 0);
    WideCharToMultiByte(to, 0, wide.data(), static_cast<int>(wide.size()), out.data(), static_cast<int>(out.size()), nullptr, nullptr);
    return out;
}
} // namespace

HWND Window() {
    HWND wnd = nullptr;
    EnumWindows(FindWindowProc, reinterpret_cast<LPARAM>(&wnd));
    return wnd;
}

void KeepMessageHook() {
    HHOOK hook = nullptr;
    for (;; Sleep(100)) {
        const HWND wnd = Window();
        const DWORD thread = wnd ? GetWindowThreadProcessId(wnd, nullptr) : 0;
        if (!thread || thread == g_thread) continue;
        if (hook) UnhookWindowsHookEx(hook);
        hook = SetWindowsHookExA(WH_GETMESSAGE, MessageHook, nullptr, thread);
        if (hook) g_thread = thread;
    }
}

bool SampReady() {
    if (samp::g_base) return true;
    const auto base = reinterpret_cast<uintptr_t>(GetModuleHandleA("samp.dll"));
    if (!base) return false;
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(base + reinterpret_cast<const IMAGE_DOS_HEADER*>(base)->e_lfanew);
    const bool original = nt->OptionalHeader.AddressOfEntryPoint == samp::version::kEntryPointRva && nt->FileHeader.TimeDateStamp == samp::version::kTimeDateStamp;
    // The standalone samp-re build has the same data layout; we recognize it by the R3-1 string being in its place.
    const bool rebuilt = nt->OptionalHeader.SizeOfImage > samp::kOrigImageSize && !std::memcmp(reinterpret_cast<const void*>(base + 0xE98BC), "ShowCursor", 11);
    if (!original && !rebuilt) return false;
    samp::g_base = base;
    return true;
}

void RequireSamp() {
    if (!SampReady()) throw ToolError(GetModuleHandleA("samp.dll") ? "samp.dll is not 0.3.7-R3-1, its structures are unknown" : "samp.dll is not loaded yet");
}

void OnMainThread(std::function<void()> work, DWORD timeoutMs) {
    const HWND wnd = Window();
    if (!wnd) throw ToolError("the game window does not exist yet");
    const DWORD thread = GetWindowThreadProcessId(wnd, nullptr);
    for (int i = 0; g_thread != thread; ++i) {
        if (i == 40) throw ToolError("SetWindowsHookEx failed");
        Sleep(50);
    }
    auto task = std::make_shared<Task>();
    task->work = std::move(work);
    {
        std::lock_guard lock(g_mutex);
        g_tasks.push_back(task);
    }
    PostThreadMessageA(thread, WM_NULL, 0, 0);
    if (WaitForSingleObject(task->done, timeoutMs) != WAIT_OBJECT_0) {
        std::lock_guard lock(g_mutex);
        // Drop a task that hasn't started, so it doesn't suddenly run later.
        const bool removed = std::erase(g_tasks, task) != 0;
        throw ToolError(removed ? "the main thread does not process messages: the game is frozen or still loading" : "the main thread is stuck inside the requested action");
    }
    if (task->failed) throw ToolError(task->error);
}

bool Read(uintptr_t address, void* out, size_t size) {
    SIZE_T got = 0;
    return ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(address), out, size, &got) && got == size;
}

std::string ToUtf8(const char* s, size_t max) { return Convert(s, static_cast<int>(strnlen(s, max)), 1251, CP_UTF8); }
std::string FromUtf8(const std::string& s) { return Convert(s.data(), static_cast<int>(s.size()), CP_UTF8, 1251); }

std::string GameFolder() {
    char path[MAX_PATH]{};
    GetModuleFileNameA(nullptr, path, MAX_PATH);
    if (char* slash = std::strrchr(path, '\\')) slash[1] = 0;
    return path;
}

void Log(const char* format, ...) {
    static std::mutex mutex;
    std::lock_guard lock(mutex);
    if (FILE* f = std::fopen((GameFolder() + "samp-mcp.log").c_str(), "a")) {
        SYSTEMTIME t;
        GetLocalTime(&t);
        std::fprintf(f, "[%02d:%02d:%02d] ", t.wHour, t.wMinute, t.wSecond);
        va_list args;
        va_start(args, format);
        std::vfprintf(f, format, args);
        va_end(args);
        std::fputc('\n', f);
        std::fclose(f);
    }
}
} // namespace game_link
