// Compiler: MSVC 14.16 (--toolset 14.16)
// src: RTTI CSchemaAttributeType_Uint32 (server.dll:0x9ce140 [57 B x6 incl. client.dll twins])
#include <stdint.h>
#include <stddef.h>
class CEconItemAttribute;
class CSchemaAttributeType_Uint32 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void ConvertValue(const void* pSrc, uint64_t* pValue);  // slot 12 (+0x60)
    void AppendAttribute(void* pOut, const void* pKey, const void* pSrc);
};
void CSchemaAttributeType_Helper(void* pOut, const void* pKey, const uint64_t* pValue);
void CSchemaAttributeType_Uint32::AppendAttribute(void* pOut, const void* pKey, const void* pSrc)
{
    uint64_t value;
    ConvertValue(pSrc, &value);
    return CSchemaAttributeType_Helper(pOut, pKey, &value);
}
