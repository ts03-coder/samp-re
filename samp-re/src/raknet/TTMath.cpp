// ttmath UInt<100> and its exceptions, 0x10057D60–0x1005F850. The template bodies are in TTMath.h.
// Dead code, not rebuilt: Mul1 0x10059EF0 (with Rcl2_one 0x100573F0 and ttmath::ReferenceError 0x10057FA0, 0x10058030,
// 0x10058050), Mul2 0x1005ABA0, Mul2Big 0x1005A050, Mul3 0x1005F610, the Mul algorithm selector 0x1005F6E0, Rcl2/Rcr 0x10058380 and so on.
// The exception copy constructors 0x100581B0, 0x10058250, 0x1005A010 would only run for a catch by value, and there is none.
#include <intrin.h>
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "TTMath.h"

namespace {
constexpr uintptr_t kLogicErrorVtbl = 0x100F0228;
constexpr uintptr_t kRuntimeErrorVtbl = 0x100E9380;
constexpr uintptr_t kTtmathErrorVtbl = 0x100E93A0;

void ExceptionConstruct(void* e) { samp::Thiscall<void*>(0x100C96CD, e); }                             // std::exception()
void ExceptionCopy(void* e, const void* other) { samp::Thiscall<void*>(0x100C971B, e, other); }        // std::exception(const exception&)
void ExceptionDestruct(void* e) { samp::Thiscall<void>(0x100C9765, e); }                               // ~exception
} // namespace

// ---------------- exceptions ----------------
// 0x10057EA0
msvc71::logic_error* msvc71::logic_error::Construct(const string* message) {
    ExceptionConstruct(this);
    vtbl = samp::VA(kLogicErrorVtbl);
    text.construct_copy(message);
    return this;
}
// 0x10059FA0
msvc71::logic_error* msvc71::logic_error::ConstructCopy(const logic_error* other) {
    ExceptionCopy(this, other);
    vtbl = samp::VA(kLogicErrorVtbl);
    text.construct_copy(&other->text);
    return this;
}
// 0x10057D60
void msvc71::logic_error::Destruct() {
    vtbl = samp::VA(kLogicErrorVtbl);
    text.tidy();
    ExceptionDestruct(this);
}
// 0x10057DB0
msvc71::logic_error* msvc71::logic_error::ScalarDelete(uint8_t flags) {
    msvc71::logic_error::Destruct();
    if (flags & 1) samp::crt::Delete(this);
    return this;
}
// 0x10057DA0
const char* msvc71::logic_error::What() { return text.c_str(); }
// 0x10057F00
msvc71::runtime_error* msvc71::runtime_error::Construct(const string* message) {
    ExceptionConstruct(this);
    vtbl = samp::VA(kRuntimeErrorVtbl);
    text.construct_copy(message);
    return this;
}
// 0x10057DD0
void msvc71::runtime_error::Destruct() {
    vtbl = samp::VA(kRuntimeErrorVtbl);
    text.tidy();
    ExceptionDestruct(this);
}
// 0x10057E20
msvc71::runtime_error* msvc71::runtime_error::ScalarDelete(uint8_t flags) {
    msvc71::runtime_error::Destruct();
    if (flags & 1) samp::crt::Delete(this);
    return this;
}
// 0x10057E10
const char* msvc71::runtime_error::What() { return text.c_str(); }
// 0x10058090
ttmath::RuntimeError* ttmath::RuntimeError::ConstructError(const char* fileName, int lineNumber) {
    msvc71::string message;
    message.init();
    samp::Thiscall<void*>(0x1000B470, &message, "internal error", 14u);   // assign
    msvc71::runtime_error& parent = base;
    parent.Construct(&message);
    message.tidy();
    file = fileName;
    line = lineNumber;
    base.vtbl = samp::VA(kTtmathErrorVtbl);
    return this;
}
// 0x10058140
void ttmath::RuntimeError::DestructError() {
    base.vtbl = samp::VA(kRuntimeErrorVtbl);
    base.text.tidy();
    ExceptionDestruct(this);
}
// 0x10058120
ttmath::RuntimeError* ttmath::RuntimeError::ScalarDeleteError(uint8_t flags) {
    ttmath::RuntimeError::DestructError();
    if (flags & 1) samp::crt::Delete(this);
    return this;
}
// throw RuntimeError(file, line), done through samp's CRT with the original's type descriptor.
void ttmath::ThrowRuntimeError(uintptr_t fileName, int line) {
    ttmath::RuntimeError error;
    error.ConstructError(reinterpret_cast<const char*>(samp::VA(fileName)), line);
    samp::Stdcall<void>(0x100C7E05, &error, reinterpret_cast<void*>(samp::VA(0x100FB47C)));   // _CxxThrowException
}

// ---------------- words and vectors ----------------
// 0x100572B0
void __cdecl ttmath::MulTwoWords(uint32_t a, uint32_t b, uint32_t* resultHigh, uint32_t* resultLow) {
    const uint64_t product = static_cast<uint64_t>(a) * b;
    *resultLow = static_cast<uint32_t>(product);
    *resultHigh = static_cast<uint32_t>(product >> 32);
}
// 0x10058420
void __cdecl ttmath::DivTwoWords(uint32_t high, uint32_t low, uint32_t divisor, uint32_t* quotient, uint32_t* rest) {
    Assert(divisor != 0, kUIntX86File, 0x613);
    unsigned remainder;
    const uint32_t result = _udiv64(static_cast<uint64_t>(high) << 32 | low, divisor, &remainder);
    *quotient = result;
    *rest = remainder;
}
uint32_t ttmath::AddCarry(uint32_t* table, unsigned index, unsigned size, uint32_t carry) {
    for (; carry != 0 && index < size; ++index) {
        table[index] += carry;
        carry = table[index] < carry;
    }
    return carry;
}
// 0x10058500
uint32_t __cdecl ttmath::AddVector(const uint32_t* ss1, const uint32_t* ss2, unsigned size1, unsigned size2, uint32_t* result) {
    Assert(size1 >= size2, kUIntX86File, 0x1C3);
    uint32_t carry = 0;
    for (unsigned i = 0; i < size1; ++i) {
        const uint64_t sum = static_cast<uint64_t>(ss1[i]) + (i < size2 ? ss2[i] : 0) + carry;
        result[i] = static_cast<uint32_t>(sum);
        carry = static_cast<uint32_t>(sum >> 32);
    }
    return carry;
}
// 0x10058580
uint32_t __cdecl ttmath::SubVector(const uint32_t* ss1, const uint32_t* ss2, unsigned size1, unsigned size2, uint32_t* result) {
    Assert(size1 >= size2, kUIntX86File, 0x306);
    uint32_t borrow = 0;
    for (unsigned i = 0; i < size1; ++i) {
        const uint64_t difference = static_cast<uint64_t>(ss1[i]) - (i < size2 ? ss2[i] : 0) - borrow;
        result[i] = static_cast<uint32_t>(difference);
        borrow = static_cast<uint32_t>(difference >> 32) & 1;
    }
    return borrow;
}

void InjectTTMathHooks() {
    RH_METHOD("std::logic_error::logic_error", 0x10057EA0, &msvc71::logic_error::Construct);
    RH_METHOD("std::logic_error::logic_error(copy)", 0x10059FA0, &msvc71::logic_error::ConstructCopy);
    RH_METHOD("std::logic_error::~logic_error", 0x10057D60, &msvc71::logic_error::Destruct);
    RH_METHOD("std::logic_error::ScalarDelete", 0x10057DB0, &msvc71::logic_error::ScalarDelete);
    RH_METHOD("std::logic_error::what", 0x10057DA0, &msvc71::logic_error::What);
    RH_METHOD("std::runtime_error::runtime_error", 0x10057F00, &msvc71::runtime_error::Construct);
    RH_METHOD("std::runtime_error::~runtime_error", 0x10057DD0, &msvc71::runtime_error::Destruct);
    RH_METHOD("std::runtime_error::ScalarDelete", 0x10057E20, &msvc71::runtime_error::ScalarDelete);
    RH_METHOD("std::runtime_error::what", 0x10057E10, &msvc71::runtime_error::What);
    RH_METHOD("ttmath::RuntimeError::RuntimeError", 0x10058090, &ttmath::RuntimeError::ConstructError);
    RH_METHOD("ttmath::RuntimeError::~RuntimeError", 0x10058140, &ttmath::RuntimeError::DestructError);
    RH_METHOD("ttmath::RuntimeError::ScalarDelete", 0x10058120, &ttmath::RuntimeError::ScalarDeleteError);
    RH_FN("ttmath::MulTwoWords", 0x100572B0, &ttmath::MulTwoWords);
    RH_FN("ttmath::DivTwoWords", 0x10058420, &ttmath::DivTwoWords);
    RH_FN("ttmath::AddVector", 0x10058500, &ttmath::AddVector);
    RH_FN("ttmath::SubVector", 0x10058580, &ttmath::SubVector);
    RH_METHOD("ttmath::UInt<100>::AddInt", 0x10058290, &ttmath::UInt100::AddInt);
    RH_METHOD("ttmath::UInt<6>::AddTwoInts", 0x10058C10, &ttmath::UInt6::AddTwoInts);
    RH_METHOD("ttmath::UInt<8>::AddTwoInts", 0x10058B90, &ttmath::UInt8::AddTwoInts);
    RH_METHOD("ttmath::UInt<100>::AddTwoInts", 0x10058300, &ttmath::UInt100::AddTwoInts);
    RH_METHOD("ttmath::UInt<200>::AddTwoInts", 0x10058480, &ttmath::UInt200::AddTwoInts);
    RH_METHOD("ttmath::UInt<100>::Add", 0x10057430, &ttmath::UInt100::Add);
    RH_METHOD("ttmath::UInt<100>::MulInt", 0x10059180, &ttmath::UInt100::MulInt);
    RH_METHOD("ttmath::UInt<100>::DivInt", 0x10059240, &ttmath::UInt100::DivInt);
    RH_METHOD("ttmath::UInt<100>::MulFastestBig", 0x1005F550, &ttmath::UInt100::MulFastestBig);
    RH_METHOD("ttmath::UInt<100>::MulFastest", 0x1005F680, &ttmath::UInt100::MulFastest);
    RH_METHOD("ttmath::UInt<100>::FromString", 0x1005F730, &ttmath::UInt100::FromString);
    RH_METHOD("ttmath::UInt<100>::ToString", 0x10059E20, &ttmath::UInt100::ToString);
    RH_METHOD("ttmath::UInt<100>::ToStringValue", 0x1005A710, &ttmath::UInt100::ToStringValue);
    RH_METHOD("ttmath::Karatsuba<3>::Mul2Big3", 0x10059C50, &ttmath::Karatsuba3::Mul2Big3);
    RH_METHOD("ttmath::Karatsuba<4>::Mul2Big3", 0x10059BB0, &ttmath::Karatsuba4::Mul2Big3);
    RH_METHOD("ttmath::Karatsuba<100>::Mul2Big3", 0x100593C0, &ttmath::Karatsuba100::Mul2Big3);
    RH_METHOD("ttmath::Karatsuba<3>::Mul2Big2", 0x1005A650, &ttmath::Karatsuba3::Mul2Big2);
    RH_METHOD("ttmath::Karatsuba<4>::Mul2Big2", 0x1005A5D0, &ttmath::Karatsuba4::Mul2Big2);
    RH_METHOD("ttmath::Karatsuba<3>::Mul3Big2", 0x1005B850, &ttmath::Karatsuba3::Mul3Big2);
    RH_METHOD("ttmath::Karatsuba<4>::Mul3Big2", 0x1005C140, &ttmath::Karatsuba4::Mul3Big2);
    RH_METHOD("ttmath::Karatsuba<6>::Mul3Big2", 0x1005CAF0, &ttmath::Karatsuba6::Mul3Big2);
    RH_METHOD("ttmath::Karatsuba<7>::Mul3Big2", 0x1005CAD0, &ttmath::Karatsuba7::Mul3Big2);
    RH_METHOD("ttmath::Karatsuba<12>::Mul3Big2", 0x1005D960, &ttmath::Karatsuba12::Mul3Big2);
    RH_METHOD("ttmath::Karatsuba<13>::Mul3Big2", 0x1005D940, &ttmath::Karatsuba13::Mul3Big2);
    RH_METHOD("ttmath::Karatsuba<25>::Mul3Big2", 0x1005E410, &ttmath::Karatsuba25::Mul3Big2);
    RH_METHOD("ttmath::Karatsuba<50>::Mul3Big2", 0x1005F030, &ttmath::Karatsuba50::Mul3Big2);
    RH_METHOD("ttmath::Karatsuba<100>::Mul3Big2", 0x1005F500, &ttmath::Karatsuba100::Mul3Big2);
    RH_METHOD("ttmath::KaratsubaStep<3,3>::Mul3Big3", 0x1005BF20, &ttmath::Step3x3::Mul3Big3);
    RH_METHOD("ttmath::KaratsubaStep<4,3>::Mul3Big3", 0x1005C610, &ttmath::Step4x3::Mul3Big3);
    RH_METHOD("ttmath::KaratsubaStep<6,6>::Mul3Big3", 0x1005D6F0, &ttmath::Step6x6::Mul3Big3);
    RH_METHOD("ttmath::KaratsubaStep<7,6>::Mul3Big3", 0x1005CFC0, &ttmath::Step7x6::Mul3Big3);
    RH_METHOD("ttmath::KaratsubaStep<13,12>::Mul3Big3", 0x1005DEA0, &ttmath::Step13x12::Mul3Big3);
    RH_METHOD("ttmath::KaratsubaStep<25,25>::Mul3Big3", 0x1005ED30, &ttmath::Step25x25::Mul3Big3);
    RH_METHOD("ttmath::KaratsubaStep<50,50>::Mul3Big3", 0x1005F2C0, &ttmath::Step50x50::Mul3Big3);
}
