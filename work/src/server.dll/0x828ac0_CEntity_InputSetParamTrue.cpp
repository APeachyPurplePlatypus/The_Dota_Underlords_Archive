// src: disasm (server.dll:0x828ac0, 124 B)
#define GAME_DLL
#include "source2/networkvar.h"

struct CInputData_828ac0 {
    uint64_t m_aPrefix[2];
    union {
        float m_flVal;
        double m_dVal;
    };
    uint16_t m_nType;
};
static_assert(offsetof(CInputData_828ac0, m_flVal) == 0x10, "val");
static_assert(offsetof(CInputData_828ac0, m_nType) == 0x18, "type");

class CEntity_828ac0;

struct CStateUpdate_828ac0 {
    CStateUpdate_828ac0(CEntity_828ac0* pEnt);
    void Apply();
    void* m_pEnt;
    uint64_t m_uCtx1;
    uint64_t m_uCtx2;
    uint32_t m_nFlags;
    uint32_t m_nParamA;
    uint32_t m_nParamB;
    uint32_t m_nParamC;
    bool m_bMode;
    uint8_t m_bFlag1;
    uint16_t m_uFlag2;
    uint32_t m_nVal1;
    uint64_t m_uVal2;
    uint64_t m_uVal3;
};
static_assert(offsetof(CStateUpdate_828ac0, m_nFlags) == 0x18, "flags");
static_assert(offsetof(CStateUpdate_828ac0, m_bMode) == 0x28, "mode");

class CEntity_828ac0 {
public:
    using ThisClass = CEntity_828ac0;
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx);

    void InputSetParamTrue(const CInputData_828ac0* pInput);

    uint64_t m_aEntityState[(0x440 - 8) / 8];
    CNetworkVar(float, m_flParam);
};
static_assert(offsetof(CEntity_828ac0, m_flParam) == 0x440, "param");

void CEntity_828ac0::InputSetParamTrue(const CInputData_828ac0* pInput) {
    float flVal = (pInput->m_nType == 0x22) ? static_cast<float>(pInput->m_dVal) : pInput->m_flVal;
    m_flParam = flVal;
    CStateUpdate_828ac0 upd(this);
    upd.m_nFlags |= 2u;
    upd.m_bMode = true;
    upd.Apply();
}
