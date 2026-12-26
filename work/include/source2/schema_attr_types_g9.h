#pragma once
// src: RTTI (.?AVCSchemaAttributeType_Vector@@, .?AVCSchemaAttributeType_Socket@@);
//      disasm server.dll:0x9c8c40 (29 B) / 0x9ce270 (86 B), client.dll:0x91eb00 / 0x925610.
// Source 2 CSchemaAttributeType_Vector and CSchemaAttributeType_Socket shared header.

#include <stdint.h>

struct SchemaAttrVec3 {
    float x, y, z;
};

// volatile: required by MSVC _InterlockedDecrement signature on global atomic allocation counter
extern volatile long g_nSchemaAttrVecAllocCount;

class CSchemaAttributeType_Vector {
public:
    virtual void DestroyValue(SchemaAttrVec3** ppVal);
};

class ISocketAttributeValue {
public:
    virtual ~ISocketAttributeValue();
};

extern void AssignSocketAttributeValue(void* pDest, void* pSpec, ISocketAttributeValue** ppVal);

class CSchemaAttributeType_Socket {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void LoadValue(void* pSrc, ISocketAttributeValue** ppOut); // slot 12 (+0x60)
    virtual void ConvertAndAssign(void* pDest, void* pSpec, void* pSrc);
};
