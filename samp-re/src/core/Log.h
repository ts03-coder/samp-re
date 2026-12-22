#pragma once
namespace samp::log {
void Open(const char* path);
void Write(const char* fmt, ...);
}
