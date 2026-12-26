// src: RTTI .?AVCSave@@ (ISave vtable client.dll:0xe51780, server.dll:0xef3760; the slot of each function is in csave_block_ops.h);
//      public SDK game/shared/saverestore.cpp: the simple types go through BufferField, the vector types write the header and the data themselves.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include <string.h>

#include "source2/csave_block_ops.h"

// client.dll:0x6f8150, server.dll:0x738300
void CSave::WriteShort(const char* pname, const int16_t* value, int32_t count)
{
    BufferField(pname, sizeof(int16_t) * count, value);
}

// client.dll:0x6f81d0, server.dll:0x738380 (also WriteUInt and WriteFloat)
void CSave::WriteInt(const char* pname, const int32_t* value, int32_t count)
{
    BufferField(pname, sizeof(int32_t) * count, value);
}

// client.dll:0x6f8260, server.dll:0x738410 (also WriteUInt64 and WriteDouble)
void CSave::WriteInt64(const char* pname, const int64_t* value, int32_t count)
{
    BufferField(pname, sizeof(int64_t) * count, value);
}

// client.dll:0x6f82f0, server.dll:0x7384a0
void CSave::WriteBool(const char* pname, const bool* value, int32_t count)
{
    BufferField(pname, sizeof(bool) * count, value);
}

// client.dll:0x6f80d0, server.dll:0x738280
void CSave::WriteRawData(const char* pname, int32_t size, const void* pData)
{
    BufferField(pname, size, pData);
}

// client.dll:0x6f8370, server.dll:0x738520
void CSave::WriteString(const char* pname, const char* pValue)
{
    BufferField(pname, static_cast<int32_t>(strlen(pValue)) + 1, pValue);
}

// client.dll:0x6f7de0, server.dll:0x737f90
void CSave::WriteStringData(const char* pValue)
{
    WriteData(pValue, static_cast<int32_t>(strlen(pValue)) + 1);
}

// client.dll:0x6f8550, server.dll:0x738700
void CSave::WriteVector(const char* pname, const Vector* value, int32_t count)
{
    WriteHeader(pname, sizeof(Vector) * count);
    WriteData(value, sizeof(Vector) * count);
}

// client.dll:0x6f85f0, server.dll:0x7387a0
void CSave::WriteVector2D(const char* pname, const Vector2D* value, int32_t count)
{
    WriteHeader(pname, sizeof(Vector2D) * count);
    WriteData(value, sizeof(Vector2D) * count);
}

// client.dll:0x6f8690, server.dll:0x738840 (also WriteVector4D and slots 54 and 77)
void CSave::WriteQuaternion(const char* pname, const Quaternion* value, int32_t count)
{
    WriteHeader(pname, sizeof(Quaternion) * count);
    WriteData(value, sizeof(Quaternion) * count);
}

// client.dll:0x6f87a0, server.dll:0x738950
void CSave::WriteVMatrix(const char* pname, const CSaveVMatrix* value, int32_t count)
{
    WriteHeader(pname, sizeof(CSaveVMatrix) * count);
    WriteData(value, sizeof(CSaveVMatrix) * count);
}

// client.dll:0x6f8ab0, server.dll:0x738c60 (also slot 75)
void CSave::WriteTransform(const char* pname, const CSaveTransform32* value, int32_t count)
{
    WriteHeader(pname, sizeof(CSaveTransform32) * count);
    WriteData(value, sizeof(CSaveTransform32) * count);
}

// client.dll:0x6f8bc0, server.dll:0x738d70
void CSave::WriteTypedVector(uint8_t nType, const char* pname, const Vector* value, int32_t count)
{
    WriteHeader(pname, sizeof(Vector) * count);
    WriteTypedVectorData(nType, value, count);
}

// client.dll:0x6f8b40, server.dll:0x738cf0
void CSave::WriteTypedVectorData(uint8_t nType, const Vector* value, int32_t count)
{
    WriteData(value, sizeof(Vector) * count);
}
