// RakNet 2.x BitStream (BitStream.cpp) as built into samp.dll, plus the expanded templates Read(bool), ReadNormQuat, ReadVector.
// Buffers have to come from samp.dll's CRT, because the original's code frees and reallocates them too.
#include "BitStream.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include <cmath>
#include <cstring>

using raknet::BitStream;

namespace {
constexpr int kStackBytes = 256;
inline int BitsToBytes(int bits) { return (bits + 7) >> 3; }
}

// 0x1001F020
raknet::BitStream* raknet::BitStream::ConstructSized(int initialBytesToAllocate) {
    numberOfBitsUsed = 0;
    readOffset = 0;
    if (initialBytesToAllocate <= kStackBytes) {
        data = stackData;
        numberOfBitsAllocated = kStackBytes * 8;
    } else {
        data = static_cast<uint8_t*>(samp::crt::Malloc(initialBytesToAllocate));
        numberOfBitsAllocated = initialBytesToAllocate << 3;
    }
    copyData = true;
    return this;
}

// 0x1001F100 — BitStream(unsigned char*, unsigned, bool).
raknet::BitStream* raknet::BitStream::ConstructBytes(const uint8_t* _data, uint32_t lengthInBytes, bool _copyData) {
    numberOfBitsUsed = lengthInBytes << 3;
    readOffset = 0;
    copyData = _copyData;
    numberOfBitsAllocated = lengthInBytes << 3;
    if (copyData) {
        if (lengthInBytes > 0) {
            if (lengthInBytes < static_cast<uint32_t>(kStackBytes)) {
                data = stackData;
                numberOfBitsAllocated = kStackBytes * 8;
            } else {
                data = static_cast<uint8_t*>(samp::crt::Malloc(lengthInBytes));
            }
            std::memcpy(data, _data, lengthInBytes);
        } else {
            data = nullptr;
        }
    } else {
        data = const_cast<uint8_t*>(_data);
    }
    return this;
}
// 0x1001F080: BitStream(const char*, unsigned, bool): a copy of the same body.
raknet::BitStream* raknet::BitStream::ConstructChars(const char* _data, uint32_t lengthInBytes, bool _copyData) {
    return ConstructBytes(reinterpret_cast<const uint8_t*>(_data), lengthInBytes, _copyData);
}

// 0x1001F190
void raknet::BitStream::Destruct() {
    if (copyData && numberOfBitsAllocated > kStackBytes * 8) samp::crt::Free(data);
}

// 0x1001F1B0
void raknet::BitStream::Reset() {
    numberOfBitsUsed = 0;
    readOffset = 0;
}
// 0x1001F1D0
void raknet::BitStream::ResetWritePointer() { numberOfBitsUsed = 0; }

// 0x1001F1E0
bool raknet::BitStream::ReadBitUnchecked() {
    const bool result = (data[readOffset >> 3] & (0x80 >> (readOffset & 7))) != 0;
    ++readOffset;
    return result;
}

// 0x1001F220
void raknet::BitStream::AlignWriteToByteBoundary() {
    if (numberOfBitsUsed) numberOfBitsUsed += 8 - (((numberOfBitsUsed - 1) & 7) + 1);
}
// 0x1001F240
void raknet::BitStream::AlignReadToByteBoundary() {
    if (readOffset) readOffset += 8 - (((readOffset - 1) & 7) + 1);
}

// 0x1001F270
bool raknet::BitStream::ReadBits(void* outVoid, int numberOfBitsToRead, bool alignBitsToRight) {
    if (numberOfBitsToRead <= 0) return false;
    if (readOffset + numberOfBitsToRead > numberOfBitsUsed) return false;
    uint8_t* output = static_cast<uint8_t*>(outVoid);
    std::memset(output, 0, BitsToBytes(numberOfBitsToRead));
    const int readOffsetMod8 = readOffset & 7;
    int offset = 0;
    while (numberOfBitsToRead > 0) {
        output[offset] |= static_cast<uint8_t>(data[readOffset >> 3] << readOffsetMod8);
        if (readOffsetMod8 > 0 && numberOfBitsToRead > 8 - readOffsetMod8)
            output[offset] |= static_cast<uint8_t>(data[(readOffset >> 3) + 1] >> (8 - readOffsetMod8));
        numberOfBitsToRead -= 8;
        if (numberOfBitsToRead < 0) {
            if (alignBitsToRight) output[offset] >>= -numberOfBitsToRead;
            readOffset += 8 + numberOfBitsToRead;
        } else {
            readOffset += 8;
        }
        ++offset;
    }
    return true;
}

// 0x1001F330
bool raknet::BitStream::ReadCompressed(uint8_t* output, int size, bool unsignedData) {
    int currentByte = (size >> 3) - 1;
    const uint8_t byteMatch = unsignedData ? 0x00 : 0xFF;
    const uint8_t halfByteMatch = unsignedData ? 0x00 : 0xF0;
    uint8_t b;
    while (currentByte > 0) {
        if (!ReadBit(&b)) return false;
        if (!b) return ReadBits(output, (currentByte + 1) << 3, true);
        output[currentByte] = byteMatch;
        --currentByte;
    }
    if (readOffset + 1 > numberOfBitsUsed) return false;
    if (!ReadBit(&b)) return false;
    if (b) {
        if (!ReadBits(output + currentByte, 4, true)) return false;
        output[currentByte] |= halfByteMatch;
    } else {
        if (!ReadBits(output + currentByte, 8, true)) return false;
    }
    return true;
}

// 0x1001F430
void raknet::BitStream::AddBitsAndReallocate(int numberOfBitsToWrite) {
    if (numberOfBitsToWrite <= 0) return;
    int newNumberOfBitsAllocated = numberOfBitsToWrite + numberOfBitsUsed;
    if (newNumberOfBitsAllocated > 0 && ((numberOfBitsAllocated - 1) >> 3) < ((newNumberOfBitsAllocated - 1) >> 3)) {
        newNumberOfBitsAllocated = (numberOfBitsToWrite + numberOfBitsUsed) * 2;
        const int amountToAllocate = BitsToBytes(newNumberOfBitsAllocated);
        if (data == stackData) {
            if (amountToAllocate > kStackBytes) {
                data = static_cast<uint8_t*>(samp::crt::Malloc(amountToAllocate));
                std::memcpy(data, stackData, BitsToBytes(numberOfBitsAllocated));
            }
        } else {
            data = static_cast<uint8_t*>(samp::crt::Realloc(data, amountToAllocate));
        }
    }
    if (newNumberOfBitsAllocated > numberOfBitsAllocated) numberOfBitsAllocated = newNumberOfBitsAllocated;
}

// 0x1001F570: copies the data into samp.dll's new[]; returns the number of bits.
int raknet::BitStream::CopyData(uint8_t** _data) {
    *_data = static_cast<uint8_t*>(samp::crt::New(BitsToBytes(numberOfBitsUsed)));
    std::memcpy(*_data, data, BitsToBytes(numberOfBitsUsed));
    return numberOfBitsUsed;
}

// 0x1001F5B0
void raknet::BitStream::IgnoreBits(int numberOfBits) { readOffset += numberOfBits; }
// 0x1001F5C0
void raknet::BitStream::SetWriteOffset(int offset) { numberOfBitsUsed = offset; }

// 0x1001F680: Write(BitStream*, int): copies bit by bit from the source's read position.
void raknet::BitStream::WriteFrom(BitStream* bitStream, int numberOfBits) {
    AddBitsAndReallocate(numberOfBits);
    while (numberOfBits-- > 0 && bitStream->readOffset + 1 <= bitStream->numberOfBitsUsed) {
        const int numberOfBitsMod8 = numberOfBitsUsed & 7;
        const int off = bitStream->readOffset++;
        const bool bit = (bitStream->data[off >> 3] & (0x80 >> (off % 8))) != 0;
        if (numberOfBitsMod8 == 0) {
            data[numberOfBitsUsed >> 3] = bit ? 0x80 : 0x00;
        } else if (bit) {
            data[numberOfBitsUsed >> 3] |= 0x80 >> numberOfBitsMod8;
        }
        ++numberOfBitsUsed;
    }
}

// 0x1001F760
bool raknet::BitStream::ReadBytes(char* output, int numberOfBytes) {
    if ((readOffset & 7) == 0) {
        if (readOffset + (numberOfBytes << 3) > numberOfBitsUsed) return false;
        std::memcpy(output, data + (readOffset >> 3), numberOfBytes);
        readOffset += numberOfBytes << 3;
        return true;
    }
    return ReadBits(output, numberOfBytes * 8, true);
}

// 0x1001F7D0
void raknet::BitStream::Write0() {
    AddBitsAndReallocate(1);
    if ((numberOfBitsUsed & 7) == 0) data[numberOfBitsUsed >> 3] = 0;
    ++numberOfBitsUsed;
}
// 0x1001F7F0
void raknet::BitStream::Write1() {
    AddBitsAndReallocate(1);
    const int numberOfBitsMod8 = numberOfBitsUsed & 7;
    if (numberOfBitsMod8 == 0)
        data[numberOfBitsUsed >> 3] = 0x80;
    else
        data[numberOfBitsUsed >> 3] |= 0x80 >> numberOfBitsMod8;
    ++numberOfBitsUsed;
}

// 0x1001F830
bool raknet::BitStream::ReadAlignedBytes(uint8_t* output, int numberOfBytesToRead) {
    if (numberOfBytesToRead <= 0) return false;
    AlignReadToByteBoundary();
    if (readOffset + (numberOfBytesToRead << 3) > numberOfBitsUsed) return false;
    std::memcpy(output, data + (readOffset >> 3), numberOfBytesToRead);
    readOffset += numberOfBytesToRead << 3;
    return true;
}

// 0x1001F8A0
void raknet::BitStream::WriteBits(const void* inVoid, int numberOfBitsToWrite, bool rightAlignedBits) {
    if (numberOfBitsToWrite <= 0) return;
    AddBitsAndReallocate(numberOfBitsToWrite);
    const uint8_t* input = static_cast<const uint8_t*>(inVoid);
    const int numberOfBitsUsedMod8 = numberOfBitsUsed & 7;
    int offset = 0;
    while (numberOfBitsToWrite > 0) {
        uint8_t dataByte = input[offset];
        if (numberOfBitsToWrite < 8 && rightAlignedBits) dataByte <<= 8 - numberOfBitsToWrite;
        if (numberOfBitsUsedMod8 == 0) {
            data[numberOfBitsUsed >> 3] = dataByte;
        } else {
            data[numberOfBitsUsed >> 3] |= dataByte >> numberOfBitsUsedMod8;
            if (8 - numberOfBitsUsedMod8 < 8 && 8 - numberOfBitsUsedMod8 < numberOfBitsToWrite)
                data[(numberOfBitsUsed >> 3) + 1] = static_cast<uint8_t>(dataByte << (8 - numberOfBitsUsedMod8));
        }
        if (numberOfBitsToWrite >= 8)
            numberOfBitsUsed += 8;
        else
            numberOfBitsUsed += numberOfBitsToWrite;
        numberOfBitsToWrite -= 8;
        ++offset;
    }
}

// 0x1001F950
void raknet::BitStream::WriteBytes(const char* input, int numberOfBytes) {
    if (numberOfBytes == 0) return;
    if (input == nullptr) return;
    if ((numberOfBitsUsed & 7) == 0) {
        AddBitsAndReallocate(numberOfBytes << 3);
        std::memcpy(data + BitsToBytes(numberOfBitsUsed), input, numberOfBytes);
        numberOfBitsUsed += numberOfBytes << 3;
    } else {
        WriteBits(input, numberOfBytes * 8, true);
    }
}

// 0x1001F9E0
void raknet::BitStream::WriteAlignedBytes(const uint8_t* input, int numberOfBytesToWrite) {
    AlignWriteToByteBoundary();
    WriteBytes(reinterpret_cast<const char*>(input), numberOfBytesToWrite);
}

// 0x1001F9F0
void raknet::BitStream::WriteCompressed(const uint8_t* input, int size, bool unsignedData) {
    int currentByte = (size >> 3) - 1;
    const uint8_t byteMatch = unsignedData ? 0x00 : 0xFF;
    while (currentByte > 0) {
        if (input[currentByte] != byteMatch) {
            Write0();
            WriteBits(input, (currentByte + 1) << 3, true);
            return;
        }
        Write1();
        --currentByte;
    }
    if ((unsignedData && (input[currentByte] & 0xF0) == 0x00) || (!unsignedData && (input[currentByte] & 0xF0) == 0xF0)) {
        Write1();
        WriteBits(input + currentByte, 4, true);
    } else {
        Write0();
        WriteBits(input + currentByte, 8, true);
    }
}

// 0x1001EFF0
raknet::BitStream* raknet::BitStream::Construct() {
    numberOfBitsUsed = 0;
    numberOfBitsAllocated = 256 * 8;
    readOffset = 0;
    data = stackData;
    copyData = true;
    return this;
}

// 0x100080B0 — Read(bool&).
bool raknet::BitStream::ReadBit(uint8_t* out) {
    if (readOffset + 1 > numberOfBitsUsed) return false;
    const int off = readOffset++;
    *out = (data[off >> 3] & (0x80 >> (off % 8))) ? 1 : 0;
    return true;
}

// 0x10009310: ReadNormQuat<float>: 4 signs, 3 components of 16 bits (/65535), w from the norm.
// Only the result of reading the last component is checked.
bool raknet::BitStream::ReadNormQuat(float* w, float* x, float* y, float* z) {
    uint8_t cwNeg, cxNeg, cyNeg, czNeg;
    uint16_t cx, cy, cz;
    ReadBit(&cwNeg);
    ReadBit(&cxNeg);
    ReadBit(&cyNeg);
    ReadBit(&czNeg);
    ReadBits(&cx, 16, true);
    ReadBits(&cy, 16, true);
    if (!ReadBits(&cz, 16, true)) return false;
    constexpr double kScale = 1.0 / 65535.0;
    *x = static_cast<float>(static_cast<int>(cx) * kScale);
    *y = static_cast<float>(static_cast<int>(cy) * kScale);
    *z = static_cast<float>(static_cast<int>(cz) * kScale);
    if (cxNeg) *x = -*x;
    if (cyNeg) *y = -*y;
    if (czNeg) *z = -*z;
    double difference = 1.0f - static_cast<double>(*x) * *x - static_cast<double>(*y) * *y - static_cast<double>(*z) * *z;
    if (difference < 0.0f) difference = 0.0f;
    *w = static_cast<float>(std::sqrt(difference));
    if (cwNeg) *w = -*w;
    return true;
}

// 0x1000A040: ReadVector<float>: length (float) and 3 components of 16 bits in [-1, 1];
// length <= 0.00001 gives a zero vector. If reading x/y fails, the original leaves stack garbage there (0 here).
bool raknet::BitStream::ReadVector(float* x, float* y, float* z) {
    float magnitude;
    if (!ReadBits(&magnitude, 32, true)) return false;
    if (!(magnitude > 0.00001f)) {
        *x = 0.0f;
        *y = 0.0f;
        *z = 0.0f;
        return true;
    }
    constexpr double kScale = 1.0f / 32767.5f;
    uint16_t s;
    float fx = 0.0f, fy = 0.0f;
    if (ReadBits(&s, 16, true)) fx = static_cast<float>(static_cast<int>(s) * kScale - 1.0f);
    if (ReadBits(&s, 16, true)) fy = static_cast<float>(static_cast<int>(s) * kScale - 1.0f);
    if (!ReadBits(&s, 16, true)) return false;
    const double fz = static_cast<int>(s) * kScale - 1.0f;
    *x = fx;
    *y = fy;
    *z = static_cast<float>(fz);
    *x = static_cast<float>(static_cast<double>(magnitude) * *x);
    *y = static_cast<float>(static_cast<double>(magnitude) * *y);
    *z = static_cast<float>(static_cast<double>(magnitude) * *z);
    return true;
}

void InjectBitStreamHooks() {
    RH_METHOD("BitStream::BitStream", 0x1001EFF0, &raknet::BitStream::Construct);
    RH_METHOD("BitStream::BitStream(int)", 0x1001F020, &raknet::BitStream::ConstructSized);
    RH_METHOD("BitStream::BitStream(char)", 0x1001F080, &raknet::BitStream::ConstructChars);
    RH_METHOD("BitStream::BitStream(data)", 0x1001F100, &raknet::BitStream::ConstructBytes);
    RH_METHOD("BitStream::~BitStream", 0x1001F190, &raknet::BitStream::Destruct);
    RH_METHOD("BitStream::Reset", 0x1001F1B0, &raknet::BitStream::Reset);
    RH_METHOD("BitStream::ResetWritePointer", 0x1001F1D0, &raknet::BitStream::ResetWritePointer);
    RH_METHOD("BitStream::ReadBitUnchecked", 0x1001F1E0, &raknet::BitStream::ReadBitUnchecked);
    RH_METHOD("BitStream::AlignWriteToByteBoundary", 0x1001F220, &raknet::BitStream::AlignWriteToByteBoundary);
    RH_METHOD("BitStream::AlignReadToByteBoundary", 0x1001F240, &raknet::BitStream::AlignReadToByteBoundary);
    RH_METHOD("BitStream::ReadBits", 0x1001F270, &raknet::BitStream::ReadBits);
    RH_METHOD("BitStream::ReadCompressed", 0x1001F330, &raknet::BitStream::ReadCompressed);
    RH_METHOD("BitStream::AddBitsAndReallocate", 0x1001F430, &raknet::BitStream::AddBitsAndReallocate);
    RH_METHOD("BitStream::CopyData", 0x1001F570, &raknet::BitStream::CopyData);
    RH_METHOD("BitStream::IgnoreBits", 0x1001F5B0, &raknet::BitStream::IgnoreBits);
    RH_METHOD("BitStream::SetWriteOffset", 0x1001F5C0, &raknet::BitStream::SetWriteOffset);
    RH_METHOD("BitStream::Write(BitStream)", 0x1001F680, &raknet::BitStream::WriteFrom);
    RH_METHOD("BitStream::Read", 0x1001F760, &raknet::BitStream::ReadBytes);
    RH_METHOD("BitStream::Write0", 0x1001F7D0, &raknet::BitStream::Write0);
    RH_METHOD("BitStream::Write1", 0x1001F7F0, &raknet::BitStream::Write1);
    RH_METHOD("BitStream::ReadAlignedBytes", 0x1001F830, &raknet::BitStream::ReadAlignedBytes);
    RH_METHOD("BitStream::WriteBits", 0x1001F8A0, &raknet::BitStream::WriteBits);
    RH_METHOD("BitStream::Write", 0x1001F950, &raknet::BitStream::WriteBytes);
    RH_METHOD("BitStream::WriteAlignedBytes", 0x1001F9E0, &raknet::BitStream::WriteAlignedBytes);
    RH_METHOD("BitStream::WriteCompressed", 0x1001F9F0, &raknet::BitStream::WriteCompressed);
    RH_METHOD("BitStream::ReadBit", 0x100080B0, &raknet::BitStream::ReadBit);
    RH_METHOD("BitStream::ReadNormQuat", 0x10009310, &raknet::BitStream::ReadNormQuat);
    RH_METHOD("BitStream::ReadVector", 0x1000A040, &raknet::BitStream::ReadVector);
}
