// src: disasm (server.dll:0x7dff60, 178 B)
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/tier1/utlvector.h"

struct thinkfunc_t_7dff60 {
    uint64_t m_pFn;
    uint64_t m_pContext;
    uint32_t m_nContextHash;
    uint32_t m_nNextThinkTick;
    uint32_t m_nLastThinkTick;
    uint32_t m_nFlags;
};
static_assert(sizeof(thinkfunc_t_7dff60) == 0x20, "thinkfunc size");
static_assert(offsetof(thinkfunc_t_7dff60, m_nContextHash) == 0x10, "hash off");

class CBaseEntity_7dff60 {
public:
    using ThisClass = CBaseEntity_7dff60;
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx);

    void SetContextThink(void* pFn, float flNextTime, uint32_t nContextHash, void* pCtx);
    void ResetThinkToDefault();

    uint64_t m_aPrefix[(0x180 - 8) / 8];
    CUtlVector<thinkfunc_t_7dff60> m_aThinkFunctions;
    uint64_t m_aBetween[(0x328 - 0x198) / 8];
    CNetworkVar(float, m_flNextThink);
    uint32_t m_aAfterThink[(0x430 - 0x32c) / 4];
    float m_flDefaultThinkTime;
};
static_assert(offsetof(CBaseEntity_7dff60, m_aThinkFunctions) == 0x180, "thinks");
static_assert(offsetof(CBaseEntity_7dff60, m_flNextThink) == 0x328, "nextthink");
static_assert(offsetof(CBaseEntity_7dff60, m_flDefaultThinkTime) == 0x430, "defthink");

void CBaseEntity_7dff60::ResetThinkToDefault() {
    float flVal = m_flDefaultThinkTime;
    m_flNextThink = flVal;
    int32_t nIdx = -1;
    for (int32_t i = 0; i < m_aThinkFunctions.Count(); ++i) {
        if (m_aThinkFunctions[i].m_nContextHash == 0x75537f5u) {
            nIdx = i;
            break;
        }
    }
    if (nIdx != -1) {
        SetContextThink(nullptr, -1.0f, 0x75537f5u, nullptr);
    }
}
