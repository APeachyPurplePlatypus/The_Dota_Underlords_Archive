// src: RTTI .?AVCHudCloseCaption@@ (client.dll:0x8b27a0 dtor, 0x8b29d0 scheme init, 0x8b5780 sibling),
//      public Source SDK hud_closecaption.cpp (CHudCloseCaption::MsgFunc_CloseCaptionDirect),
//      usermessages.pb.h (CUserMessageCloseCaptionDirect: hash +0x18, duration +0x1c, from_player +0x20, ent_index +0x24).

#include <stddef.h>
#include <stdint.h>

#include "source2/client_hud_element.h"
#include "source2/tier1/utlvector.h"
#include "usermessages.pb.h"

struct CHudCaptionAsyncList {
    void* m_pMemory;        // +0x00
    int32_t m_nAllocCount;  // +0x08
    int32_t m_nGrowSize;    // +0x0c
    uint16_t m_Head;        // +0x10
    uint16_t m_Tail;        // +0x12
    uint16_t m_FirstFree;   // +0x14
    uint16_t m_ElementCount;// +0x16
    uint16_t m_NumAlloced;  // +0x18
    uint16_t m_LastAlloc;   // +0x1a
    void* m_pElements;      // +0x20
};
static_assert(sizeof(CHudCaptionAsyncList) == 0x28, "CHudCaptionAsyncList size");

struct CHudCaptionRepeatTree {
    void* m_LessFunc;       // +0x00
    void* m_pMemory;        // +0x08
    int32_t m_nAllocCount;  // +0x10
    int32_t m_nGrowSize;    // +0x14
    int32_t m_Root;         // +0x18
    int32_t m_NumElements;  // +0x1c
    int32_t m_FirstFree;    // +0x20
    int32_t m_MaxElement;   // +0x24
    void* m_pElements;      // +0x28
};
static_assert(sizeof(CHudCaptionRepeatTree) == 0x30, "CHudCaptionRepeatTree size");

class CHudCloseCaption : public CHudElement {
public:
    void ProcessCaptionDirect(uint32_t hash, float flDuration, int32_t nEntIndex, bool bFromPlayer, bool bDirect); // src: client.dll:0x8b5030
    void MsgFunc_CloseCaptionDirect(const CUserMessageCloseCaptionDirect& msg); // src: client.dll:0x8b5750

    CHudCaptionAsyncList m_AsyncCaptions;        // +0x50..+0x78
    CHudCaptionRepeatTree m_CloseCaptionRepeats; // +0x78..+0xa8
    CUtlVector<void*> m_Items;                   // +0xa8..+0xc0
    int32_t m_hFonts[6];                         // +0xc0..+0xd8
    float m_flGoalHeight;                        // +0xd8
    float m_flCurrentHeight;                     // +0xdc
    float m_flGoalAlpha;                         // +0xe0
    float m_flCurrentAlpha;                      // +0xe4
    int32_t m_nGoalHeight;                       // +0xe8
    int32_t m_nTotalHeight;                      // +0xec
    float m_flNextThinkTime;                     // +0xf0
    int32_t m_nLastCaptionCount;                 // +0xf4
    CUtlVector<void*> m_AsyncWork;               // +0xf8..+0x110
    bool m_bLocked;                              // +0x110
    bool m_bVisibleDueToDirect;                  // +0x111
};
static_assert(offsetof(CHudCloseCaption, m_bVisibleDueToDirect) == 0x111, "CHudCloseCaption::m_bVisibleDueToDirect");
static_assert(sizeof(CHudCloseCaption) == 0x118, "CHudCloseCaption size");

// client.dll:0x8b5750 (46 B)
void CHudCloseCaption::MsgFunc_CloseCaptionDirect(const CUserMessageCloseCaptionDirect& msg) {
    m_bVisibleDueToDirect = true;
    ProcessCaptionDirect(msg.hash(), msg.duration(), msg.ent_index(), msg.from_player(), true);
}
