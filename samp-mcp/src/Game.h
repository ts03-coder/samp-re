// Access to the game: main thread, safe memory reads, encodings.
#pragma once
#include "core/Base.h"
#include <functional>
#include <stdexcept>
#include <string>

namespace game_link {
struct ToolError : std::runtime_error { using runtime_error::runtime_error; };

HWND Window();                                       // the game window or nullptr
void KeepMessageHook();                              // never returns: the hook lives as long as the thread that installed it
bool SampReady();                                    // samp.dll 0.3.7-R3-1 is loaded and samp::g_base is set
void RequireSamp();                                  // otherwise ToolError

// Runs a function on the game's main thread between frames and waits for the result. ToolError if the thread didn't answer (the game hangs).
void OnMainThread(std::function<void()> work, DWORD timeoutMs = 5000);

bool Read(uintptr_t address, void* out, size_t size);   // doesn't crash on unreadable memory
template <class T> T Peek(uintptr_t address, T fallback = {}) {
    T v;
    return Read(address, &v, sizeof v) ? v : fallback;
}

std::string ToUtf8(const char* cp1251, size_t max = static_cast<size_t>(-1));
std::string FromUtf8(const std::string& utf8);       // to CP1251, which is what samp expects
std::string GameFolder();                            // with a trailing backslash
void Log(const char* format, ...);

// Captures the frame right before Present. JPEG or PNG in memory; the frame size goes to width/height.
std::string CaptureFrame(int maxWidth, bool png, int& width, int& height);
} // namespace game_link
