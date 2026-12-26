// src: RTTI (.?AVCSave@@; all 16 unbound Write*Data heads -> 48 rows across
//            client.dll [8 heads / 24 rows] + server.dll [8 heads / 24 rows];
//            skips already-linked 16 Write* named-array rows in 0x6f89a0_CSave_WriteArray.cpp);
//      imp:tier0.dll!Warning; disasm client.dll:0x6f7c20..0x6f8aa0, server.dll:0x737dd0..0x738c50.
// Canonical recipe: area=engine (14.29.30037, --profile valve, /Iwork/include /Iwork/include/source2;
//      reuses read-only entity2saverestore.h & mathlib_types.h).

#include "source2/csave_block_ops.h"

// client.dll:0x6f7c20, server.dll:0x737dd0 (66+28+11 = 105 B, 2-byte stride, slot 11)
void CSave::WriteShortData(const int16_t* value, int count) {
    WriteData(value, count * static_cast<int>(sizeof(int16_t)));
}

// client.dll:0x6f7c90, server.dll:0x737e40 (70+28+11 = 109 B, 4-byte stride, slots 13/15/23)
void CSave::WriteIntData(const int32_t* value, int count) {
    WriteData(value, count * static_cast<int>(sizeof(int32_t)));
}

// client.dll:0x6f7d00, server.dll:0x737eb0 (70+28+11 = 109 B, 8-byte stride, slots 17/19/25/40)
void CSave::WriteInt64Data(const int64_t* value, int count) {
    WriteData(value, count * static_cast<int>(sizeof(int64_t)));
}

// client.dll:0x6f7d70, server.dll:0x737f20 (68+22+11 = 101 B, 1-byte stride, slots 21/27)
void CSave::WriteBoolData(const bool* value, int count) {
    WriteData(value, count);
}

// client.dll:0x6f7f70, server.dll:0x738120 (69+28+11 = 108 B, 12-byte stride, slot 36)
void CSave::WriteVectorData(const Vector* value, int count) {
    WriteData(value, count * static_cast<int>(sizeof(Vector)));
}

// client.dll:0x6f8060, server.dll:0x738210 (68+28+11 = 107 B, 16-byte stride, slots 44/48/55/78)
void CSave::WriteQuaternionData(const Quaternion* value, int count) {
    WriteData(value, count * static_cast<int>(sizeof(Quaternion)));
}

// client.dll:0x6f8730, server.dll:0x7388e0 (68+28+11 = 107 B, 64-byte stride, slot 51)
void CSave::WriteVMatrixData(const CSaveVMatrix* value, int count) {
    WriteData(value, count * static_cast<int>(sizeof(CSaveVMatrix)));
}

// client.dll:0x6f8a40, server.dll:0x738bf0 (68+28+11 = 107 B, 32-byte stride, slots 53/76)
void CSave::WriteTransformData(const CSaveTransform32* value, int count) {
    WriteData(value, count * static_cast<int>(sizeof(CSaveTransform32)));
}
