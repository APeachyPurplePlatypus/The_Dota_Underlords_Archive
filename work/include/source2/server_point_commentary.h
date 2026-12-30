#pragma once
// src: RTTI (.?AVCPointCommentaryNode@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPointCommentaryNode 0x880 [26 fields], base CBaseAnimating 0x7a0);
//      str ("models/extras/info_speech.vmdl", "%s: %s has no commentary file.\n",
//           "Attempted to find unknown particle system \"%s\"\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_entities.h read-only.
// Standalone Source 2 server CPointCommentaryNode header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern "C" __declspec(dllimport) const char* V_GetFileExtension(const char* pszPath);
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

class ICommentaryPrecacher {
public:
    virtual void Cp0();
    virtual void Cp1();
    virtual void AddParticleSystem(const char* pszName); // slot 2 (+0x10)
    virtual void Cp3();
    virtual void Cp4();
    virtual bool IsComplete(); // slot 5 (+0x28)
};

struct CCommentaryPrecacheContext {
    void* m_pKV;                       // +0x00
    void* m_pReserved08;               // +0x08
    ICommentaryPrecacher* m_pPrecacher;// +0x10
};

struct CCommentaryEntitySystem {
    uint8_t m_OpaquePrefix[0x08];      // +0x00..+0x08 // RULE-EXCEPTION: filler-member, opaque CEntitySystem header before m_pPrecacher (+0x08)
    ICommentaryPrecacher* m_pPrecacher;// +0x08
};
static_assert(offsetof(CCommentaryEntitySystem, m_pPrecacher) == 0x08, "CCommentaryEntitySystem::m_pPrecacher");

extern CCommentaryEntitySystem* g_pCommentaryEntitySystem; // src: server.dll:0x12538a0

void Server_CommentaryPrecacheModel(CBaseEntity* pSelf, CCommentaryPrecacheContext* pCtx, const char* pszModel, uint32_t nFlags); // src: server.dll:0x3abac0
const char* Server_CommentaryGetDebugName(CEntityIdentity* pId); // src: server.dll:0xb155d0
void Server_CommentaryBasePrecache(CBaseEntity* pSelf, CCommentaryPrecacheContext* pCtx); // src: server.dll:0xb19690

struct inputdata_t;

// ---- CPointCommentaryNode (schema server.dll.json: sizeof 0x880, 26 fields, base CBaseAnimating 0x7a0) ----
class CPointCommentaryNode : public CBaseAnimating {
public:
    // Names and roles: public Source SDK commentarysystem.cpp
    void StopPlaying();                     // expanded in CCommentarySystem::JumpToNextNode (server.dll:0x80ccc0)
    void AbortPlaying();                    // expanded in CCommentarySystem::ShutDownCommentary (server.dll:0x80c7ee)
    void FinishCommentary(bool bBlendOut);  // src: server.dll:0x80f900
    void StartCommentary();                 // server.dll:0x80e1b0
    void UpdateViewThink();                 // src: server.dll:0x80e690
    void UpdateViewPostThink();             // src: server.dll:0x80f400
    void CleanupPostCommentary();           // src: server.dll:0x80fc70
    void PlayerActivated();                 // server.dll:0x80dd30
    void SpinThink();                       // server.dll:0x80db70 (data description 0x809570)
    void InputStartCommentary(inputdata_t& inputdata); // server.dll:0x810110 (data description 0x809570)

    // slot 253 (+0x7e8) GetParticleEffectName is a CBaseAnimating slot (server_entities.h)

    void Precache(CCommentaryPrecacheContext* pCtx); // server.dll:0x80da70 (248 B)
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7, server.dll:0x80d430 (743 B); public Source SDK commentarysystem.cpp
    void Activate(int nActivateType) override;       // slot 9, server.dll:0x80d720 (845 B); public Source SDK commentarysystem.cpp

    CUtlSymbolLarge m_iszPreCommands;        // +0x7a0
    CUtlSymbolLarge m_iszPostCommands;       // +0x7a8
    CUtlSymbolLarge m_iszCommentaryFile;     // +0x7b0
    CUtlSymbolLarge m_iszViewTarget;         // +0x7b8
    CBaseHandle m_hViewTarget;               // +0x7c0
    CBaseHandle m_hViewTargetAngles;         // +0x7c4
    CUtlSymbolLarge m_iszViewPosition;       // +0x7c8
    CBaseHandle m_hViewPosition;             // +0x7d0
    CBaseHandle m_hViewPositionMover;        // +0x7d4
    bool m_bPreventMovement;                 // +0x7d8
    bool m_bUnderCrosshair;                  // +0x7d9
    bool m_bUnstoppable;                     // +0x7da
    float m_flFinishedTime;                  // +0x7dc
    Vector m_vecFinishOrigin;                // +0x7e0
    QAngle m_vecOriginalAngles;              // +0x7ec
    QAngle m_vecFinishAngles;                // +0x7f8
    bool m_bPreventChangesWhileMoving;       // +0x804
    bool m_bDisabled;                        // +0x805
    Vector m_vecTeleportOrigin;              // +0x808
    CEntityOutput m_pOnCommentaryStarted;    // +0x818
    CEntityOutput m_pOnCommentaryStopped;    // +0x840
    bool m_bActive;                          // +0x868
    float m_flStartTime;                     // +0x86c
    CUtlSymbolLarge m_iszSpeakers;           // +0x870
    int32_t m_iNodeNumber;                   // +0x878
    int32_t m_iNodeNumberMax;                // +0x87c
};
static_assert(offsetof(CPointCommentaryNode, m_iszCommentaryFile) == 0x7b0, "CPointCommentaryNode::m_iszCommentaryFile");
static_assert(offsetof(CPointCommentaryNode, m_hViewTarget) == 0x7c0, "CPointCommentaryNode::m_hViewTarget");
static_assert(offsetof(CPointCommentaryNode, m_hViewPosition) == 0x7d0, "CPointCommentaryNode::m_hViewPosition");
static_assert(offsetof(CPointCommentaryNode, m_pOnCommentaryStarted) == 0x818, "CPointCommentaryNode::m_pOnCommentaryStarted");
static_assert(offsetof(CPointCommentaryNode, m_iNodeNumberMax) == 0x87c, "CPointCommentaryNode::m_iNodeNumberMax");
static_assert(sizeof(CPointCommentaryNode) == 0x880, "CPointCommentaryNode size");
