// src: str "iv_turnup" (0x10be7e0), "iv_turndown" (0x10be840), "iv_sprint" (0x10be8a0),
//      "iv_walk" (0x10be900), "iv_forward" (0x10be960), "iv_back" (0x10be9c0),
//      "iv_left" (0x10bea20), "iv_right" (0x10bea80), "iv_moveup" (0x10beae0),
//      "iv_movedown" (0x10beb40); g_pInputService @ 0x111bf38 (slots +0x158/+0x160),
//      imp:tier0.dll!g_pMemAlloc; dynamic initializers client.dll:0x04fb30, 0x04fbf0,
//      0x04fcb0, 0x04fd70, 0x04fe30, 0x04fef0, 0x04ffb0, 0x050070, 0x050130, 0x0501f0 (10 x 181 B).
// Reconstructed CInputAction static registration dynamic initializers (movement input actions).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier0_memalloc.h"

class CInputAction;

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
    virtual void RegisterInputAction(CInputAction* pAction);   // slot 43 (+0x158)
    virtual void UnregisterInputAction(CInputAction* pAction); // slot 44 (+0x160)
};

extern IInputServiceRegistration* g_pInputService; // src: client.dll:0x111bf38
extern bool g_bInputServiceConnected;              // src: client.dll:0x118f5dc

struct PendingInputActionBlock_t {
    enum { MAX_ACTIONS_PER_BLOCK = 100 };
    int32_t m_nCount;                                    // +0x000
    CInputAction* m_pActions[MAX_ACTIONS_PER_BLOCK];     // +0x008
    PendingInputActionBlock_t* m_pNext;                  // +0x328
};
static_assert(sizeof(PendingInputActionBlock_t) == 0x330, "PendingInputActionBlock_t size");
static_assert(offsetof(PendingInputActionBlock_t, m_pNext) == 0x328, "PendingInputActionBlock_t::m_pNext");

static PendingInputActionBlock_t* g_pPendingInputActions; // src: client.dll:0x1163248

struct InputActionSlotState_t {
    uint32_t m_nFlagsAndFrame; // +0x00
    bool m_bPressed;           // +0x04
    bool m_bReleased;          // +0x05
    bool m_bDown;              // +0x06
    bool m_bRepeat;            // +0x07
    float m_flValue;           // +0x08
    float m_flPrevValue;       // +0x0c
    uint32_t m_nTimestamp;     // +0x10
};
static_assert(sizeof(InputActionSlotState_t) == 0x14, "InputActionSlotState_t size");

class CInputAction {
public:
    CInputAction(const char* pszName, uint32_t nFlags)
        : m_pszName(pszName), m_nFlags(nFlags) {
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
        m_bRegistered = false;
        memset(m_SlotState, 0, sizeof(m_SlotState));
    }

    ~CInputAction() {
        if (g_pInputService) {
            g_pInputService->UnregisterInputAction(this);
        }
    }

    const char* m_pszName;                 // +0x00
    uint32_t m_nFlags;                     // +0x08
    bool m_bRegistered;                    // +0x0c
    InputActionSlotState_t m_SlotState[4]; // +0x10..+0x60
};
static_assert(offsetof(CInputAction, m_bRegistered) == 0x0c, "CInputAction::m_bRegistered");
static_assert(offsetof(CInputAction, m_SlotState) == 0x10, "CInputAction::m_SlotState");
static_assert(sizeof(CInputAction) == 0x60, "CInputAction size");

CInputAction g_InputAction_TurnUp("iv_turnup", 0);
CInputAction g_InputAction_TurnDown("iv_turndown", 0);
CInputAction g_InputAction_Sprint("iv_sprint", 0);
CInputAction g_InputAction_Walk("iv_walk", 0);
CInputAction g_InputAction_Forward("iv_forward", 0);
CInputAction g_InputAction_Back("iv_back", 0);
CInputAction g_InputAction_Left("iv_left", 0);
CInputAction g_InputAction_Right("iv_right", 0);
CInputAction g_InputAction_MoveUp("iv_moveup", 0);
CInputAction g_InputAction_MoveDown("iv_movedown", 0);
