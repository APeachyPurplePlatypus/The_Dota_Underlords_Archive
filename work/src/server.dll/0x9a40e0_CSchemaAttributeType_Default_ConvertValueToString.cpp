// Compiler: MSVC 14.16 (--toolset 14.16)
// src: RTTI CSchemaAttributeType_Default ConvertValueToString (server.dll:0x9a40e0; client.dll twin)
#include <stddef.h>
#include <stdint.h>
#include <string.h>
class CStdString {
public:
    CStdString& assign(const char* p, size_t n);
    CStdString& operator=(const char* s) { return assign(s, strlen(s)); }
};
class CFmtStr {
public:
    CFmtStr(const char* pszFormat, ...);
    const char* Get() const { return unk9; }
private:
    void* m_vptr;
    char m_bFlag;
    char unk9[0x100];
    int m_nLen;
};

struct CEconItemAttributeDefinition {
    char unk0[0x1a];
    bool m_bStoredAsInteger;
};
static_assert(__builtin_offsetof(CEconItemAttributeDefinition, m_bStoredAsInteger) == 0x1a, "layout");
class CSchemaAttributeType_Default {
public:
    virtual void v00();
    void ConvertValueToString(const CEconItemAttributeDefinition* pAttrDef, const void* pValue, CStdString* pOut);
};
void CSchemaAttributeType_Default::ConvertValueToString(const CEconItemAttributeDefinition* pAttrDef, const void* pValue, CStdString* pOut)
{
    if (!pAttrDef->m_bStoredAsInteger)
        *pOut = CFmtStr("%f", (double)*(const float*)pValue).Get();
    else
        *pOut = CFmtStr("%u", *(const uint32_t*)pValue).Get();
}
