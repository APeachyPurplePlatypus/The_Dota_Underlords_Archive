// src: str "iv_yaw" (0x10be5a0), "iv_pitch" (0x10be600), "iv_forwardback" (0x10be660),
//      "iv_rightleft" (0x10be6c0); g_pInputService @ 0x111bf38 (slots +0x158/+0x160),
//      imp:tier0.dll!g_pMemAlloc; dynamic initializers client.dll:0x04f670, 0x04f740,
//      0x04f810, 0x04f8e0 (4 x 199 B).
// Reconstructed analog CInputAction static registration dynamic initializers (axis input actions).

#include <float.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier0_memalloc.h"

class CInputActionBase;

class IInputServiceRegistration {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42();
    virtual void RegisterInputAction(CInputActionBase* pAction);   // slot 43 (+0x158)
    virtual void UnregisterInputAction(CInputActionBase* pAction); // slot 44 (+0x160)
};

extern IInputServiceRegistration* g_pInputService; // src: client.dll:0x111bf38
extern bool g_bInputServiceConnected;              // src: client.dll:0x118f5dc

struct PendingInputActionBlock_t {
    enum { MAX_ACTIONS_PER_BLOCK = 100 };
    int32_t m_nCount;                                      // +0x000
    CInputActionBase* m_pActions[MAX_ACTIONS_PER_BLOCK];   // +0x008
    PendingInputActionBlock_t* m_pNext;                    // +0x328
};
static_assert(sizeof(PendingInputActionBlock_t) == 0x330, "PendingInputActionBlock_t size");
static_assert(offsetof(PendingInputActionBlock_t, m_pNext) == 0x328, "PendingInputActionBlock_t::m_pNext");

static PendingInputActionBlock_t* g_pPendingInputActions; // src: client.dll:0x1163248

class CInputActionBase {
public:
    CInputActionBase(const char* pszName, uint32_t nType)
        : m_pszName(pszName), m_nType(nType) {
        if (g_bInputServiceConnected) {
            g_pInputService->RegisterInputAction(this);
        } else {
            if (!g_pPendingInputActions ||
                g_pPendingInputActions->m_nCount == PendingInputActionBlock_t::MAX_ACTIONS_PER_BLOCK) {
                PendingInputActionBlock_t* pNewBlock =
                    static_cast<PendingInputActionBlock_t*>(g_pMemAlloc->Alloc(sizeof(PendingInputActionBlock_t)));
                PendingInputActionBlock_t* pOld = g_pPendingInputActions;
                g_pPendingInputActions = pNewBlock;
                pNewBlock->m_pNext = pOld;
                pNewBlock->m_nCount = 0;
            }
            PendingInputActionBlock_t* pBlock = g_pPendingInputActions;
            pBlock->m_pActions[pBlock->m_nCount++] = this;
        }
    }

    ~CInputActionBase() {
        if (g_pInputService) {
            g_pInputService->UnregisterInputAction(this);
        }
    }

    const char* m_pszName; // +0x00
    uint32_t m_nType;      // +0x08
};
static_assert(sizeof(CInputActionBase) == 0x10, "CInputActionBase size");

struct AnalogInputSlotState_t {
    float m_flValue;       // +0x00
    float m_flPrevValue;   // +0x04
    float m_flDelta;       // +0x08
    uint32_t m_nTimestamp; // +0x0c
};
static_assert(sizeof(AnalogInputSlotState_t) == 0x10, "AnalogInputSlotState_t size");

class CInputActionAnalog : public CInputActionBase {
public:
    explicit CInputActionAnalog(const char* pszName)
        : CInputActionBase(pszName, 1) {
        m_flMinValue = -FLT_MAX;
        m_flMaxValue = FLT_MAX;
        memset(m_SlotState, 0, sizeof(m_SlotState));
    }

    float m_flMinValue;                     // +0x10
    float m_flMaxValue;                     // +0x14
    AnalogInputSlotState_t m_SlotState[4];  // +0x18..+0x58
};
static_assert(offsetof(CInputActionAnalog, m_flMinValue) == 0x10, "CInputActionAnalog::m_flMinValue");
static_assert(offsetof(CInputActionAnalog, m_flMaxValue) == 0x14, "CInputActionAnalog::m_flMaxValue");
static_assert(offsetof(CInputActionAnalog, m_SlotState) == 0x18, "CInputActionAnalog::m_SlotState");
static_assert(sizeof(CInputActionAnalog) == 0x58, "CInputActionAnalog size");

CInputActionAnalog g_InputAction_Yaw("iv_yaw");
CInputActionAnalog g_InputAction_Pitch("iv_pitch");
CInputActionAnalog g_InputAction_ForwardBack("iv_forwardback");
CInputActionAnalog g_InputAction_RightLeft("iv_rightleft");
