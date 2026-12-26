// Compiler: MSVC 14.16 (--toolset 14.16)
// src: RTTI CSchemaAttributeType_Vector AppendAttribute (server.dll:0x9ce2f0; client.dll twin), sibling of 0x9ce140 Uint32
#include <stdint.h>
#include <stddef.h>
class Vector { public: float x, y, z; };
class CSchemaAttributeType_Vector {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void ConvertValue(const void* pSrc, Vector* pValue);  // slot 12 (+0x60)
    void AppendAttribute(void* pOut, const void* pKey, const void* pSrc);
};
void CSchemaAttributeType_Helper(void* pOut, const void* pKey, const Vector* pValue);
void CSchemaAttributeType_Vector::AppendAttribute(void* pOut, const void* pKey, const void* pSrc)
{
    Vector value;
    ConvertValue(pSrc, &value);
    return CSchemaAttributeType_Helper(pOut, pKey, &value);
}
