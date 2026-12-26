// Compiler: MSVC 14.16 (--toolset 14.16)
// src: RTTI CSchemaAttributeType_Uint32/Uint64/Float ConvertValueToString (server.dll:0x9a3d60, 0x9a3ec0, 0x9a4020; client.dll twins)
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

class CSchemaAttributeType_Uint64 {
public:
    virtual void v00();
    void ConvertValueToString(const void* pAttrDef, const uint64_t* pValue, CStdString* pOut);
};
void CSchemaAttributeType_Uint64::ConvertValueToString(const void*, const uint64_t* pValue, CStdString* pOut)
{
    *pOut = CFmtStr("%llu", *pValue).Get();
}

