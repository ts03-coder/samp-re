// Data tables of the standalone samp.dll: strings, constants, virtual tables and initial values of variables.
// The files in data/ list them by their address in the original image, since that is how the rest of the code refers to them.
#include "Data.h"
#include "core/Base.h"
#include <cstring>
#include <initializer_list>
#include <iterator>

namespace {
template <typename T> void Put(uintptr_t at, const T* values, size_t count) {
    std::memcpy(reinterpret_cast<void*>(samp::VA(at)), values, count * sizeof(T));
}
void Text(uintptr_t at, const char* s) { Put(at, s, std::strlen(s) + 1); }
void Ints(uintptr_t at, std::initializer_list<int64_t> values) {   // int64_t takes both -1 and 0xFFFFFFFF
    for (const int64_t v : values) {
        samp::Var<uint32_t>(at) = static_cast<uint32_t>(v);
        at += 4;
    }
}
void Words(uintptr_t at, std::initializer_list<uint16_t> values) { Put(at, values.begin(), values.size()); }
void Bytes(uintptr_t at, std::initializer_list<uint8_t> values) { Put(at, values.begin(), values.size()); }
void Floats(uintptr_t at, std::initializer_list<float> values) { Put(at, values.begin(), values.size()); }
void Doubles(uintptr_t at, std::initializer_list<double> values) { Put(at, values.begin(), values.size()); }
void Pointers(uintptr_t at, std::initializer_list<uintptr_t> values) {
    for (const uintptr_t v : values) {
        samp::Var<uintptr_t>(at) = samp::VA(v);
        at += 4;
    }
}
// Every byte is XORed with 0x55, including the terminator.
void Masked(uintptr_t at, const char* s) {
    auto* out = reinterpret_cast<uint8_t*>(samp::VA(at));
    do *out++ = static_cast<uint8_t>(*s ^ 0x55);
    while (*s++);
}
// SCRIPT_COMMAND: the opcode, then the argument types as a string.
void Command(uintptr_t at, uint16_t opcode, const char* params) {
    Put(at, &opcode, 1);
    Text(at + 2, params);
}

const char kAnimNames[1812][36] = {
#include "data/AnimNames.inc"
};
const uint32_t kPlayerColors[1000] = {
#include "data/PlayerColors.inc"
};

#pragma pack(push, 1)
struct ModelInfoRef { uint32_t address; uint8_t opcode; };
#pragma pack(pop)
const ModelInfoRef kModelInfoRefsUS[707] = {
#include "data/ModelInfoRefsUS.inc"
};
const ModelInfoRef kModelInfoRefsEU[707] = {
#include "data/ModelInfoRefsEU.inc"
};

struct Bone { int node; float rotation[4]; };
const Bone kHandPose[12] = {
#include "data/HandPose.inc"
};
const Bone kFingerPose[9] = {
#include "data/FingerPose.inc"
};

struct BarVertex { float x, y, z, rhw; uint32_t color; };
const BarVertex kHealthBar[12] = {
#include "data/HealthBar.inc"
};
} // namespace

void FillImageData() {
#include "data/Strings.inc"
#include "data/Numbers.inc"
#include "data/ScriptCommands.inc"
#include "data/Pointers.inc"
    Put(0x101039D0, kAnimNames, std::size(kAnimNames));
    Put(0x10113B30, kPlayerColors, std::size(kPlayerColors));
    Put(0x10114AF8, kModelInfoRefsUS, std::size(kModelInfoRefsUS));
    Put(0x101158C8, kModelInfoRefsEU, std::size(kModelInfoRefsEU));
    Put(0x10117140, kHandPose, std::size(kHandPose));
    Put(0x101172A8, kFingerPose, std::size(kFingerPose));
    Put(0x10102878, kHealthBar, std::size(kHealthBar));
}
