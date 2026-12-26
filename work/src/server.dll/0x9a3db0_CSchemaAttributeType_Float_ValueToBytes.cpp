// src: RTTI CSchemaAttributeType_Float (raw value bytes into a std::string; toolset 14.29.30037)
#include <string>

class CSchemaAttributeType_Float {
public:
    virtual void v0();
    void ValueToBytes(const float* pValue, std::string* pOut);
};
void CSchemaAttributeType_Float::ValueToBytes(const float* pValue, std::string* pOut)
{
    pOut->resize(sizeof(float));
    *(float*)&(*pOut)[0] = *pValue;
}
void CSchemaAttributeType_Float::v0() {}
