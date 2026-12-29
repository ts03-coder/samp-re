// RakNet DataBlockEncryptor: datagram encryption. Layout before encryption (the length is a multiple of 8):
//   [0] checksum, [1] random nibble << 4 | number of padding bytes, padding (0..7 random bytes), data.
// Not rebuilt: the empty destructor 0x10024E90 (ret) and the thunk to it at 0x10056240.
#include <cstring>
#include "../core/Base.h"
#include "../core/Hook.h"
#include "CheckSum.h"
#include "DataBlockEncryptor.h"

namespace raknet {
uint32_t __cdecl randomMT();   // Rand.cpp, 0x100434C0
}

namespace {
constexpr int kBlockSize = 8;
constexpr int kHeaderSize = 2;                       // checksum + padding length
constexpr int kRounds = 32;
constexpr uint32_t kDeltaMask = 0x5E94A3CF;          // Var(0x10102220) ^ mask = 0x9E3779B9

uint32_t Mix(uint32_t v) { return ((v << 4) ^ (v >> 5)) + v; }
uint8_t FoldCheckSum(const raknet::CheckSum& checkSum) {
    const uint8_t sum = static_cast<uint8_t>(checkSum.Get());
    return static_cast<uint8_t>(sum ^ (sum << 4));
}
} // namespace

// 0x10024E80
raknet::DataBlockEncryptorBase* raknet::DataBlockEncryptorBase::Construct() {
    keySet = false;
    return this;
}

// 0x10056210
raknet::DataBlockEncryptor* raknet::DataBlockEncryptor::ConstructImpl() {
    raknet::DataBlockEncryptorBase::Construct();
    delta = samp::Var<uint32_t>(0x10102220) ^ kDeltaMask;
    initialSum = delta << 5;   // * kRounds
    keySet = false;
    return this;
}

// 0x10056250
bool raknet::DataBlockEncryptor::IsKeySetImpl() const { return keySet; }

// 0x10056260: the original ignores the key it is given, so key stays uninitialized.
void raknet::DataBlockEncryptor::SetKeyImpl(const uint8_t*) { keySet = true; }

// 0x10056270
void raknet::DataBlockEncryptor::UnsetKeyImpl() { keySet = false; }

// 0x10056280 — XTEA.
void raknet::DataBlockEncryptor::EncryptBlock(uint32_t* v0, uint32_t* v1) {
    uint32_t sum = 0;
    for (int i = 0; i < kRounds; i++) {
        *v0 += Mix(*v1) ^ (sum + key[sum & 3]);
        sum += delta;
        *v1 += Mix(*v0) ^ (sum + key[(sum >> 11) & 3]);
    }
}

// 0x10056400
void raknet::DataBlockEncryptor::DecryptBlock(uint32_t* v0, uint32_t* v1) {
    uint32_t sum = initialSum;
    for (int i = 0; i < kRounds; i++) {
        *v1 -= Mix(*v0) ^ (sum + key[(sum >> 11) & 3]);
        sum -= delta;
        *v0 -= Mix(*v1) ^ (sum + key[sum & 3]);
    }
}

// 0x10056590: output may be the same as input and needs room for up to 9 more bytes.
void raknet::DataBlockEncryptor::EncryptImpl(const uint8_t* input, int inputLength, uint8_t* output, int* outputLength) {
    raknet::CheckSum checkSum;
    const uint8_t padding = static_cast<uint8_t>(-(inputLength + kHeaderSize) & (kBlockSize - 1));
    *outputLength = inputLength + kHeaderSize + padding;
    const uint8_t encodedPadding = static_cast<uint8_t>((raknet::randomMT() << 4) | padding);

    uint8_t* data = output + kHeaderSize + padding;
    if (input == output) memmove(data, input, inputLength);
    else memcpy(data, input, inputLength);
    output[1] = encodedPadding;
    for (unsigned i = 0; i < padding; i++) output[kHeaderSize + i] = static_cast<uint8_t>(raknet::randomMT());

    checkSum.AddBuffer(output + 1, inputLength + padding + 1);
    output[0] = FoldCheckSum(checkSum);
    for (int i = 0; i < *outputLength; i += kBlockSize)
        EncryptBlock(reinterpret_cast<uint32_t*>(output + i), reinterpret_cast<uint32_t*>(output + i + 4));
}

// 0x100566A0: decrypts input in place. Like the original, it reads the checksum and the padding length from output, so it
// only works when input == output. Padding longer than the data isn't checked (*outputLength goes negative).
bool raknet::DataBlockEncryptor::DecryptImpl(uint8_t* input, int inputLength, uint8_t* output, int* outputLength) {
    raknet::CheckSum checkSum;
    if (input == nullptr || inputLength < kBlockSize || inputLength % kBlockSize != 0) return false;
    for (int i = 0; i < inputLength; i += kBlockSize)
        DecryptBlock(reinterpret_cast<uint32_t*>(input + i), reinterpret_cast<uint32_t*>(input + i + 4));

    const uint8_t storedCheckSum = output[0];
    const int padding = output[1] & 0x0F;
    *outputLength = inputLength - padding - kHeaderSize;
    checkSum.AddBuffer(input + 1, *outputLength + padding + 1);
    if (FoldCheckSum(checkSum) != storedCheckSum) return false;

    if (input == output) memmove(output, input + padding + kHeaderSize, *outputLength);
    else memcpy(output, input + padding + kHeaderSize, *outputLength);
    return true;
}

void InjectDataBlockEncryptorHooks() {
    RH_METHOD("DataBlockEncryptorBase::DataBlockEncryptorBase", 0x10024E80, &raknet::DataBlockEncryptorBase::Construct);
    RH_METHOD("DataBlockEncryptor::DataBlockEncryptor", 0x10056210, &raknet::DataBlockEncryptor::ConstructImpl);
    RH_METHOD("DataBlockEncryptor::IsKeySet", 0x10056250, &raknet::DataBlockEncryptor::IsKeySetImpl);
    RH_METHOD("DataBlockEncryptor::SetKey", 0x10056260, &raknet::DataBlockEncryptor::SetKeyImpl);
    RH_METHOD("DataBlockEncryptor::UnsetKey", 0x10056270, &raknet::DataBlockEncryptor::UnsetKeyImpl);
    RH_METHOD("DataBlockEncryptor::EncryptBlock", 0x10056280, &raknet::DataBlockEncryptor::EncryptBlock);
    RH_METHOD("DataBlockEncryptor::DecryptBlock", 0x10056400, &raknet::DataBlockEncryptor::DecryptBlock);
    RH_METHOD("DataBlockEncryptor::Encrypt", 0x10056590, &raknet::DataBlockEncryptor::EncryptImpl);
    RH_METHOD("DataBlockEncryptor::Decrypt", 0x100566A0, &raknet::DataBlockEncryptor::DecryptImpl);
}
