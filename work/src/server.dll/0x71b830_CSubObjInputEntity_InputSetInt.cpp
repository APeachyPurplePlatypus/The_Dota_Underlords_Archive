// src: schema (embedded networked subobject at +0x550, int32_t field at +0x34/+0x584, variant_t float/double/int), server.dll:0x71b830 (99 B)
#include <cstdint>

#define GAME_DLL
#include "source2/networkvar.h"

struct CInputData_71b830
{
    uint8_t m_aHeader[0x10];
    union
    {
        int32_t m_nInt;
        float m_flFloat;
        double m_dDouble;
    };                // +0x10
    uint16_t m_nType; // +0x18
};

class CNetworkedSubObj_71b830
{
public:
    typedef CNetworkedSubObj_71b830 ThisClass;

    virtual void Slot00();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t pathIndex); // +0x08

    uint8_t m_aFields[0x34 - 0x08];
    CNetworkVar(int32_t, m_nValue); // +0x34
};

class CSubObjInputEntity_71b830
{
public:
    uint8_t m_aHead[0x550];
    CNetworkedSubObj_71b830 m_SubObj; // +0x550

    void InputSetInt(CInputData_71b830& inputdata);
};

void CSubObjInputEntity_71b830::InputSetInt(CInputData_71b830& inputdata)
{
    int32_t nVal;
    if (inputdata.m_nType == 1u)
    {
        nVal = static_cast<int32_t>(inputdata.m_flFloat);
    }
    else if (inputdata.m_nType == 0x22u)
    {
        nVal = static_cast<int32_t>(inputdata.m_dDouble);
    }
    else
    {
        nVal = inputdata.m_nInt;
    }

    m_SubObj.m_nValue = nVal;
}
