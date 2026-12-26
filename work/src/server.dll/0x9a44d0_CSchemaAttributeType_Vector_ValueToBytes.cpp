// src: RTTI CSchemaAttributeType_Vector (raw value bytes into a std::string; toolset 14.29.30037)
#include <string>
class Vector { public: float x, y, z; };
class CSchemaAttributeType_Vector {
public:
    virtual void v0();
    void ValueToBytes(const Vector* pValue, std::string* pOut);
};
void CSchemaAttributeType_Vector::ValueToBytes(const Vector* pValue, std::string* pOut)
{
    pOut->resize(sizeof(Vector));
    Vector* pDst = (Vector*)&(*pOut)[0];
    pDst->x = pValue->x;
    pDst->y = pValue->y;
    pDst->z = pValue->z;
}
void CSchemaAttributeType_Vector::v0() {}
