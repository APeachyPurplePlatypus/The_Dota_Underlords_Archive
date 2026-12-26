// Compiler: MSVC 14.16
// src: RTTI CSchemaAttributeType_Uint32 / _Uint64 / _Float (ConvertStringToValue-style virtual: parse string into out value, return true)
#include <stdint.h>
extern "C" __declspec(dllimport) int V_atoi(const char*);
__declspec(dllimport) uint64_t V_atoui64(const char*);
__declspec(dllimport) float V_atofloat32(const char*);
class CEconItemAttributeDefinition;
class CSchemaAttributeType_Uint32 { public: virtual bool StringToValue(const CEconItemAttributeDefinition*, const char* pszValue, uint32_t* pOut); };
class CSchemaAttributeType_Uint64 { public: virtual bool StringToValue(const CEconItemAttributeDefinition*, const char* pszValue, uint64_t* pOut); };
class CSchemaAttributeType_Float  { public: virtual bool StringToValue(const CEconItemAttributeDefinition*, const char* pszValue, float* pOut); };
bool CSchemaAttributeType_Uint32::StringToValue(const CEconItemAttributeDefinition*, const char* p, uint32_t* o) { *o = V_atoi(p); return true; }
bool CSchemaAttributeType_Uint64::StringToValue(const CEconItemAttributeDefinition*, const char* p, uint64_t* o) { *o = V_atoui64(p); return true; }
bool CSchemaAttributeType_Float::StringToValue(const CEconItemAttributeDefinition*, const char* p, float* o) { *o = V_atofloat32(p); return true; }
