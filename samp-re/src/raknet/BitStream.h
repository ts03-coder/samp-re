// RakNet 2.x BitStream with samp.dll's layout (0x114 bytes: 4 fields, the copyData flag, stackData[256]).
// Implemented in raknet/BitStream.cpp (0x1001EFF0–0x1001FA90 + expanded templates 0x100080B0/0x10009310/0x1000A040).
#pragma once
#include "../core/Base.h"

namespace raknet {

class BitStream {
public:
    BitStream()                                          { Construct(); }
    explicit BitStream(int initialBytesToAllocate)       { ConstructSized(initialBytesToAllocate); }
    BitStream(const uint8_t* data, uint32_t lengthInBytes, bool copyData) { ConstructBytes(data, lengthInBytes, copyData); }
    BitStream(const char* data, uint32_t lengthInBytes, bool copyData)    { ConstructChars(data, lengthInBytes, copyData); }
    ~BitStream()                                         { Destruct(); }
    BitStream(const BitStream&) = delete;
    BitStream& operator=(const BitStream&) = delete;

    // Constructor/destructor bodies (hooked at the original's addresses).
    BitStream* Construct();                                                          // 0x1001EFF0
    BitStream* ConstructSized(int initialBytesToAllocate);                           // 0x1001F020
    BitStream* ConstructBytes(const uint8_t* data, uint32_t lengthInBytes, bool copyData);   // 0x1001F100
    BitStream* ConstructChars(const char* data, uint32_t lengthInBytes, bool copyData);      // 0x1001F080
    void Destruct();                                                                 // 0x1001F190

    int  GetNumberOfBitsUsed() const { return numberOfBitsUsed; }   // 0x1001F670 (inlined in the original)
    int  GetReadOffset() const { return readOffset; }               // inline in the original
    uint8_t* GetData() const { return data; }                       // inline in the original
    void Reset();                                        // 0x1001F1B0
    void ResetWritePointer();                            // 0x1001F1D0
    bool ReadBitUnchecked();                             // 0x1001F1E0: ReadBit() without a bounds check
    void AlignWriteToByteBoundary();                     // 0x1001F220
    void AlignReadToByteBoundary();                      // 0x1001F240
    bool ReadBits(void* out, int bits, bool alignRight = true);                 // 0x1001F270
    bool ReadCompressed(uint8_t* out, int size, bool unsignedData);            // 0x1001F330
    void AddBitsAndReallocate(int numberOfBitsToWrite);                         // 0x1001F430
    int  CopyData(uint8_t** out);                                               // 0x1001F570
    void IgnoreBits(int numberOfBits);                                          // 0x1001F5B0
    void SetWriteOffset(int offset);                                            // 0x1001F5C0
    void WriteFrom(BitStream* bitStream, int numberOfBits);                     // 0x1001F680
    bool ReadBytes(char* out, int bytes);                                       // 0x1001F760
    bool Read(char* out, int bytes)                      { return ReadBytes(out, bytes); }
    void Write0();                                                              // 0x1001F7D0
    void Write1();                                                              // 0x1001F7F0
    bool ReadAlignedBytes(uint8_t* out, int bytes);                             // 0x1001F830
    void WriteBits(const void* in, int bits, bool alignRight = true);          // 0x1001F8A0
    void WriteBytes(const char* in, int bytes);                                 // 0x1001F950
    void Write(const char* in, int bytes)                { WriteBytes(in, bytes); }
    void WriteAlignedBytes(const uint8_t* in, int bytes);                       // 0x1001F9E0
    void WriteCompressed(const uint8_t* in, int size, bool unsignedData);      // 0x1001F9F0

    // RakNet inline templates that are expanded in samp.dll.
    // ReadBit writes to *out only on success; the ID_MARKERS_SYNC code depends on that.
    bool ReadBit(uint8_t* out);                                                 // 0x100080B0
    bool ReadNormQuat(float* w, float* x, float* y, float* z);                 // 0x10009310
    bool ReadVector(float* x, float* y, float* z);                              // 0x1000A040

    // Same as RakNet's Read<T>/Write<T> templates (expanded into ReadBits/WriteBits in the original).
    template <typename T> bool Read(T& v)        { return ReadBits(&v, sizeof(T) * 8, true); }
    template <typename T> void Write(const T& v) { WriteBits(&v, sizeof(T) * 8, true); }

private:
    int numberOfBitsUsed;          // +0x00
    int numberOfBitsAllocated;     // +0x04
    int readOffset;                // +0x08
    uint8_t* data;                 // +0x0C
    bool copyData;                 // +0x10
    uint8_t stackData[256];        // +0x11
};
VALIDATE_SIZE(BitStream, 0x114);

} // namespace raknet
