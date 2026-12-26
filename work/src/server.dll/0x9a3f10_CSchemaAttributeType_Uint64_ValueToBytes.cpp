// src: RTTI CSchemaAttributeType_Uint64 (raw value bytes into a std::string; toolset 14.29.30037)
#include <string>

class CSchemaAttributeType_Uint64 {
public:
    virtual void v0();
    void ValueToBytes(const unsigned long long* pValue, std::string* pOut);
};
void CSchemaAttributeType_Uint64::ValueToBytes(const unsigned long long* pValue, std::string* pOut)
{
    pOut->resize(sizeof(unsigned long long));
    *(unsigned long long*)&(*pOut)[0] = *pValue;
}
void CSchemaAttributeType_Uint64::v0() {}
