// Compiler: MSVC 14.16 (--toolset 14.16)
// src: RTTI CSchemaAttributeType_Vector ConvertValueToString, str "%f %f %f" (server.dll:0x9a4450; client.dll twin)
#include <stddef.h>
#include <stdint.h>
#include <string.h>
class CStdString {
public:
    CStdString& assign(const char* p, size_t n);
    CStdString& operator=(const char* s) { return assign(s, strlen(s)); }
};
class Vector { public: float x, y, z; };
int V_sprintf_safe(char (&buf)[256], const char* pFormat, ...);
class CSchemaAttributeType_Vector {
public:
    virtual void v00();
    void ConvertValueToString(const void* pAttrDef, const Vector* const* ppValue, CStdString* pOut);
};
void CSchemaAttributeType_Vector::ConvertValueToString(const void*, const Vector* const* ppValue, CStdString* pOut)
{
    char szBuf[256];
    const Vector* pVec = *ppValue;
    V_sprintf_safe(szBuf, "%f %f %f", pVec->x, pVec->y, pVec->z);
    *pOut = szBuf;
}
