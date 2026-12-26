// Compiler: MSVC 14.16 (--toolset 14.16)
// src: RTTI CSchemaAttributeType_Vector ConvertStringToValue, str "%f %f %f" (server.dll:0x9a43f0; client.dll twin)
#include <stddef.h>
#include <stdint.h>
int V_sscanf(const char* pString, const char* pFormat, ...);
class Vector { public: float x, y, z; };
class CSchemaAttributeType_Vector {
public:
    virtual void v00();
    bool ConvertStringToValue(const void* pAttrDef, const char* pszValue, Vector** ppValue);
};
bool CSchemaAttributeType_Vector::ConvertStringToValue(const void*, const char* pszValue, Vector** ppValue)
{
    Vector v;
    V_sscanf(pszValue, "%f %f %f", &v.x, &v.y, &v.z);
    Vector* pOut = *ppValue;
    pOut->x = v.x;
    pOut->y = v.y;
    pOut->z = v.z;
    return true;
}
