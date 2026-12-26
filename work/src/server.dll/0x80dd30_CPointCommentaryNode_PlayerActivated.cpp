// src: RTTI (.?AVCPointCommentaryNode@@ in server.dll);
//      schema (work/schemas/server.dll.json: CPointCommentaryNode 0x880, base CBaseAnimating 0x7a0;
//              CCommentarySystem 0x80 via work/include/source2/server_commentary_system.h);
//      SDK (public Source SDK commentarysystem.cpp: CPointCommentaryNode::PlayerActivated).
// Reconstructed Source 2 server CPointCommentaryNode::PlayerActivated (server.dll:0x80dd30, 195 B).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/entity_handle_parts.h"
#include "../../include/source2/server_commentary_system.h"
#include "../../include/source2/server_gamestats.h"

class CPointCommentaryNode : public CBaseAnimating {
public:
    void PlayerActivated();              // server.dll:0x80dd30 (195 B)
    void StartCommentary();              // src: server.dll:0x80e1b0
    void StopCommentary(bool bAbort);    // src: server.dll:0x80f900

    const char* m_iszPreCommands;        // +0x7a0
    const char* m_iszPostCommands;       // +0x7a8
    const char* m_iszCommentaryFile;     // +0x7b0
    const char* m_iszViewTarget;         // +0x7b8
    CBaseHandle m_hViewTarget;           // +0x7c0
    CBaseHandle m_hViewTargetAngles;     // +0x7c4
    const char* m_iszViewPosition;       // +0x7c8
    CBaseHandle m_hViewPosition;         // +0x7d0
    CBaseHandle m_hViewPositionMover;    // +0x7d4
    bool m_bPreventMovement;             // +0x7d8
    bool m_bUnderCrosshair;              // +0x7d9
    bool m_bUnstoppable;                 // +0x7da
    float m_flFinishedTime;              // +0x7dc
    Vector m_vecFinishOrigin;            // +0x7e0
    QAngle m_vecOriginalAngles;          // +0x7ec
    QAngle m_vecFinishAngles;            // +0x7f8
    bool m_bPreventChangesWhileMoving;   // +0x804
    bool m_bDisabled;                    // +0x805
    Vector m_vecTeleportOrigin;          // +0x808
    CEntityIOOutput m_pOnCommentaryStarted; // +0x818
    CEntityIOOutput m_pOnCommentaryStopped; // +0x840
    bool m_bActive;                      // +0x868
    float m_flStartTime;                 // +0x86c
    const char* m_iszSpeakers;           // +0x870
    int32_t m_iNodeNumber;               // +0x878
    int32_t m_iNodeNumberMax;            // +0x87c
};
static_assert(offsetof(CPointCommentaryNode, m_bActive) == 0x868, "CPointCommentaryNode::m_bActive");
static_assert(sizeof(CPointCommentaryNode) == 0x880, "CPointCommentaryNode size");

void CPointCommentaryNode::PlayerActivated() {
    gamestats->Event_Commentary();
    if (m_bActive) {
        StopCommentary(true);
        return;
    }
    StartCommentary();
    CCommentarySystem* pCommentarySystem = g_pCommentarySystem;
    SetHandlePartsFromEntity(pCommentarySystem->m_hActiveCommentaryNode, this);
    SetHandlePartsFromEntity(pCommentarySystem->m_hLastCommentaryNode, this);
}
