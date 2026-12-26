// src: schema (IsPlayer vtable +0x498, SetInt vtable +0x248, inputdata_t float/double/int), server.dll:0x7da310 (85 B)
#include <cstdint>

struct CInputData_7da310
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

class CBaseEntityIntInput_7da310
{
public:
    void** m_pVTable;

    bool IsPlayer()
    {
        typedef bool (*Fn)(CBaseEntityIntInput_7da310*);
        return reinterpret_cast<Fn>(m_pVTable[0x498 / 8])(this);
    }

    void ApplyIntInput(int32_t nVal)
    {
        typedef void (*Fn)(CBaseEntityIntInput_7da310*, int32_t);
        reinterpret_cast<Fn>(m_pVTable[0x248 / 8])(this, nVal);
    }

    void InputSetIntNonPlayer(CInputData_7da310& inputdata);
};

void CBaseEntityIntInput_7da310::InputSetIntNonPlayer(CInputData_7da310& inputdata)
{
    if (!IsPlayer())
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
        ApplyIntInput(nVal);
    }
}
