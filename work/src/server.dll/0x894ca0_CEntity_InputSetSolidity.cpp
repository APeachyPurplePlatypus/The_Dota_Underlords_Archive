// src: RTTI (server.dll:0x894ca0, InputSetSolidity / InputSetMode)
#define GAME_DLL
#include "source2/networkvar.h"

struct CInputVariantValue {
    uint8_t m_aPrefix[0x10];
    union {
        int32_t m_iVal;
        float m_flVal;
        double m_dVal;
    };                       // +0x10
    uint16_t m_fieldType;    // +0x18

    int32_t Int() const {
        if (m_fieldType == 1)
            return static_cast<int32_t>(m_flVal);
        if (m_fieldType == 0x22)
            return static_cast<int32_t>(m_dVal);
        return m_iVal;
    }
};

struct CPhysFilterSpec {
    uint64_t m_nMask;        // +0x00
    uint64_t m_nExclude;     // +0x08
    uint64_t m_nAs;          // +0x10
    uint32_t m_nReserved;    // +0x18
    uint32_t m_nFilterFlags; // +0x1c
};

class CPhysFilterReceiver {
public:
    void** m_pVTable;

    void ApplyFilter(const CPhysFilterSpec* pSpec) {
        typedef void (*FnVE8)(CPhysFilterReceiver*, const CPhysFilterSpec*);
        reinterpret_cast<FnVE8>(m_pVTable[0xe8 / 8])(this, pSpec);
    }
};

class CEntitySolidityMode {
public:
    typedef CEntitySolidityMode ThisClass;

    void** m_pVTable;                     // +0x00
    uint8_t m_aPreFlags[0x318];           // +0x08..+0x320
    uint32_t m_nEntityFlags;              // +0x320
    uint8_t m_aMidFields[0x334];          // +0x324..+0x658
    CPhysFilterReceiver* m_pPhysReceiver; // +0x658
    uint8_t m_aPostPhys[0x10];            // +0x660..+0x670
    CNetworkVar(int32_t, m_nSolidityMode);// +0x670

    void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t pathIndex) {
        typedef void (*FnVA0)(CEntitySolidityMode*, uint32_t, int32_t, ChangeAccessorFieldPathIndex_t);
        reinterpret_cast<FnVA0>(m_pVTable[0xa0 / 8])(this, nOffset, nArrayIndex, pathIndex);
    }

    void InputSetSolidity(const CInputVariantValue* pInput);
};
static_assert(offsetof(CEntitySolidityMode, m_nEntityFlags) == 0x320, "m_nEntityFlags");
static_assert(offsetof(CEntitySolidityMode, m_pPhysReceiver) == 0x658, "m_pPhysReceiver");
static_assert(offsetof(CEntitySolidityMode, m_nSolidityMode) == 0x670, "m_nSolidityMode");

void CEntitySolidityMode::InputSetSolidity(const CInputVariantValue* pInput) {
    m_nSolidityMode = pInput->Int();

    if (m_pPhysReceiver) {
        CPhysFilterSpec spec;
        spec.m_nMask = 0;
        spec.m_nExclude = 0;
        spec.m_nAs = 0;
        spec.m_nReserved = 0;
        spec.m_nFilterFlags = 0x07030000u;

        if (!(bool)((m_nEntityFlags >> 5) & 1u)) {
            if (m_nSolidityMode.Get() == 0) {
                spec.m_nMask = 0x10ULL;
            } else if (m_nSolidityMode.Get() == 1) {
                spec.m_nMask = 0x20ULL;
            }
        }
        m_pPhysReceiver->ApplyFilter(&spec);
    }
}
