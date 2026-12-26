// Compiler: MSVC 14.16
// src: RTTI CSchemaAttributeType_Uint32 / _Float (value-to-string virtual: format into a CFmtStr and assign to a CUtlString)
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <string.h>
class IMemAlloc { public: virtual void* Alloc_Debug(size_t, const char*, int) = 0; virtual void* Alloc(size_t nSize) = 0; };
class CBaseFmtStr { public: virtual ~CBaseFmtStr(); };
class CFmtStr
{
public:
    CFmtStr(const char* pszFormat, ...);
    virtual void Reserved();
    operator const char*() const { return m_szBuf; }
private:
    bool m_bQuiet;
    char m_szBuf[256];
    int m_nLen;
};
class CUtlString { public: void Set(const char* pValue, int nLen); void Set(const char* p) { Set(p, (int)strlen(p)); } private: char* m_pString; };
class CVecValueBase { public: virtual ~CVecValueBase(); };
extern volatile long g_nSocketValues;
class CEconItemAttributeDefinition;
class CSchemaAttributeType_Uint32 { public: virtual void ValueToString(const CEconItemAttributeDefinition*, const uint32_t* pValue, CUtlString* pOut); };
class CSchemaAttributeType_Float  { public: virtual void ValueToString(const CEconItemAttributeDefinition*, const float* pValue, CUtlString* pOut); };
class CSchemaAttributeType_Socket { public: virtual void FreeValue(CVecValueBase** ppValue); };
void CSchemaAttributeType_Uint32::ValueToString(const CEconItemAttributeDefinition*, const uint32_t* pValue, CUtlString* pOut)
{
    pOut->Set(CFmtStr("%u", *pValue));
}
void CSchemaAttributeType_Float::ValueToString(const CEconItemAttributeDefinition*, const float* pValue, CUtlString* pOut)
{
    pOut->Set(CFmtStr("%f", *pValue));
}
void CSchemaAttributeType_Socket::FreeValue(CVecValueBase** ppValue)
{
    delete *ppValue;
    *ppValue = NULL;
    _InterlockedDecrement(&g_nSocketValues);
}
