#pragma once
// src: RTTI (.?AVCBaseTrigger@@, .?AVCBaseToggle@@ in server.dll);
//      str (`"State: Enabled"`, `"State: Disabled"`);
//      imp:tier0.dll!g_pMemAlloc, imp:tier0.dll!_V_strncpy;
//      schema (work/schemas/server.dll.json: CBaseModelEntity 0x638, CBaseToggle 0x6b8 [16 fields],
//              CBaseTrigger 0x7e0 [11 fields])
// Standalone Source 2 server CBaseToggle / CBaseTrigger header (reads server_entities.h read-only).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "server_entities.h"
#include "entity_io_output.h"
#include "tier1/utlvector.h"
#include "vscript/hscript.h"

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
}

struct CTriggerEntityTextOverlay {
    void AddEntityText(
        CBaseEntity* pEntity,
        int32_t nLineOffset,
        const char* pszText,
        double flDuration,
        int32_t r,
        int32_t g,
        int32_t b,
        int32_t a); // src: server.dll:0x711620
};

class ITriggerModelBounds {
public:
    virtual void TmSlot0(); virtual void TmSlot1(); virtual void TmSlot2(); virtual void TmSlot3();
    virtual void TmSlot4(); virtual void TmSlot5(); virtual void TmSlot6(); virtual void TmSlot7();
    virtual void TmSlot8(); virtual void TmSlot9(); virtual void TmSlot10(); virtual void TmSlot11();
    virtual void TmSlot12(); virtual void TmSlot13(); virtual void TmSlot14(); virtual void TmSlot15();
    virtual void TmSlot16(); virtual void TmSlot17(); virtual void TmSlot18(); virtual void TmSlot19();
    virtual void TmSlot20(); virtual void TmSlot21(); virtual void TmSlot22(); virtual void TmSlot23();
    virtual void TmSlot24(); virtual void TmSlot25(); virtual void TmSlot26(); virtual void TmSlot27();
    virtual void TmSlot28(); virtual void TmSlot29(); virtual void TmSlot30(); virtual void TmSlot31();
    virtual void TmSlot32(); virtual void TmSlot33(); virtual void TmSlot34(); virtual void TmSlot35();
    virtual void TmSlot36(); virtual void TmSlot37(); virtual void TmSlot38(); virtual void TmSlot39();
    virtual void TmSlot40(); virtual void TmSlot41(); virtual void TmSlot42(); virtual void TmSlot43();
    virtual void TmSlot44(); virtual void TmSlot45(); virtual void TmSlot46();
    virtual void GetModelBounds(Vector* pOutMinsMaxs); // slot 47 (+0x178)
};

class IDebugOverlayTrigger {
public:
    virtual void DoSlot0(); virtual void DoSlot1(); virtual void DoSlot2(); virtual void DoSlot3();
    virtual void DoSlot4(); virtual void DoSlot5(); virtual void DoSlot6(); virtual void DoSlot7();
    virtual void DoSlot8(); virtual void DoSlot9(); virtual void DoSlot10(); virtual void DoSlot11();
    virtual void DoSlot12(); virtual void DoSlot13(); virtual void DoSlot14(); virtual void DoSlot15();
    virtual void DoSlot16(); virtual void DoSlot17(); virtual void DoSlot18(); virtual void DoSlot19();
    virtual void DoSlot20(); virtual void DoSlot21(); virtual void DoSlot22(); virtual void DoSlot23();
    virtual void DoSlot24(); virtual void DoSlot25(); virtual void DoSlot26(); virtual void DoSlot27();
    virtual void DoSlot28(); virtual void DoSlot29(); virtual void DoSlot30(); virtual void DoSlot31();
    virtual void DoSlot32(); virtual void DoSlot33(); virtual void DoSlot34(); virtual void DoSlot35();
    virtual void DoSlot36(); virtual void DoSlot37(); virtual void DoSlot38(); virtual void DoSlot39();
    virtual void DoSlot40(); virtual void DoSlot41(); virtual void DoSlot42(); virtual void DoSlot43();
    virtual void DoSlot44(); virtual void DoSlot45(); virtual void DoSlot46(); virtual void DoSlot47();
    virtual void AddBoxOverlayRGBA(
        const Vector& origin,
        const Vector& mins,
        const Vector& maxs,
        const QAngle& orientation,
        int32_t r,
        int32_t g,
        int32_t b,
        int32_t a,
        double flDuration); // slot 48 (+0x180)
};

int32_t TriggerBase_DrawDebugTextOverlays(CBaseEntity* pSelf, uint64_t nOverlayBits, uint32_t nFlags); // src: server.dll:0x3a6f00

extern CTriggerEntityTextOverlay* g_pTriggerEntityTextOverlay; // src: server.dll:0x12b36a0
extern IDebugOverlayTrigger* g_pTriggerDebugOverlay;           // src: server.dll:0x12b6380
extern Vector g_TriggerVec3Origin;                             // src: server.dll:0x12557a0
extern QAngle g_TriggerQAngleZero;                             // src: server.dll:0x12557b0

// ---- CBaseToggle (schema server.dll.json: sizeof 0x6b8, 16 fields, base CBaseModelEntity) ----
class CBaseToggle : public CBaseModelEntity {
public:
    void LinearMove(const Vector& vecDest, float flSpeed); // server.dll:0x969c50; public SDK subs.cpp
    void MoveDone(); // server.dll:0x969ed0 (202 B); public SDK bmodels.cpp
    bool IsLockedByMaster(); // server.dll:0x969fa0 (264 B, slot 163)
    uint32_t m_toggle_state;           // +0x638
    float m_flMoveDistance;            // +0x63c
    float m_flWait;                    // +0x640
    float m_flLip;                     // +0x644
    bool m_bAlwaysFireBlockedOutputs;  // +0x648
    Vector m_vecPosition1;             // +0x64c
    Vector m_vecPosition2;             // +0x658
    QAngle m_vecMoveAng;               // +0x664
    QAngle m_vecAngle1;                // +0x670
    QAngle m_vecAngle2;                // +0x67c
    float m_flHeight;                  // +0x688
    CBaseHandle m_hActivator;          // +0x68c
    Vector m_vecFinalDest;             // +0x690
    QAngle m_vecFinalAngle;            // +0x69c
    int32_t m_movementType;            // +0x6a8
    CUtlSymbolLarge m_sMaster;         // +0x6b0
};
static_assert(offsetof(CBaseToggle, m_toggle_state) == 0x638, "CBaseToggle::m_toggle_state");
static_assert(offsetof(CBaseToggle, m_vecPosition1) == 0x64c, "CBaseToggle::m_vecPosition1");
static_assert(offsetof(CBaseToggle, m_sMaster) == 0x6b0, "CBaseToggle::m_sMaster");
static_assert(sizeof(CBaseToggle) == 0x6b8, "CBaseToggle size");

struct datamap_t;
struct inputdata_t;
// ---- CBaseTrigger (schema server.dll.json: sizeof 0x7e0, 11 fields, base CBaseToggle) ----
class CBaseTrigger : public CBaseToggle {
public:
    static datamap_t m_DataMap; // src: server.dll:0x11e1430 (the map the recorded data description of CBaseTrigger fills; named by its entity class info)
    CBaseTrigger(); // server.dll:0x96f050 (schema class ops 0x9883e0, 0x449a00, 0x3cc1a0)
    void Spawn(const CEntityKeyValues* pKeyValues) override; // server.dll:0x96f220 (slot 7)
    void Activate(int nActivateType);                                         // server.dll:0x96f490 (238 B, slot 9)
    void StartTouch(CBaseEntity* pOther) override;                            // server.dll:0x9700d0 (654 B, slot 117)
    void EndTouch(CBaseEntity* pOther) override;                              // server.dll:0x970360 (481 B, slot 119)
    bool IsTouching(const CBaseEntity* pOther) const;                         // server.dll:0x970550 (304 B)
    void FireToggleOutput();                                                  // server.dll:0x96f1b0 (106 B)
    int32_t DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags);    // server.dll:0x96f670 (334 B)

    // src: script binding names in the class description builder server.dll:0x449460 (#func strings
    //      "Script_IsTouching" / "ScriptEnable" / "ScriptDisable")
    bool Script_IsTouching(HSCRIPT hEnt); // server.dll:0x970680
    void ScriptEnable();                  // server.dll:0x8937c0
    void ScriptDisable();                 // server.dll:0x8937d0

    // src: public Source SDK triggers.h names and order. Slots 217..222 are proven by the data description (0x96e750), whose
    //      input entries call them; slot 216 is CTriggerImpact's think function "Disable" (0x980ed0); slot 215 is its
    //      counterpart (clears m_bDisabled) and the target of ScriptEnable; slot 223 tests m_hFilter.
    virtual void Enable();                                // slot 215 (+0x6b8): server.dll:0x96f3a0
    virtual void Disable();                               // slot 216 (+0x6c0): server.dll:0x96f580
    virtual void InputEnable(inputdata_t& inputdata);     // slot 217 (+0x6c8): server.dll:0x8937c0
    virtual void InputDisable(inputdata_t& inputdata);    // slot 218 (+0x6d0): server.dll:0x8937d0
    virtual void InputToggle(inputdata_t& inputdata);     // slot 219 (+0x6d8): server.dll:0x9706f0
    virtual void InputTouchTest(inputdata_t& inputdata);  // slot 220 (+0x6e0): server.dll:0x96f1b0
    virtual void InputStartTouch(inputdata_t& inputdata); // slot 221 (+0x6e8): server.dll:0x970010
    virtual void InputEndTouch(inputdata_t& inputdata);   // slot 222 (+0x6f0): server.dll:0x970020
    virtual bool UsesFilter();                            // slot 223 (+0x6f8): server.dll:0x3a3690
    virtual bool PassesTriggerFilters(CBaseEntity* pOther); // slot 224 (+0x700): server.dll:0x96fd50
    virtual void TriggerSlot225(CBaseEntity* pOther);     // slot 225 (+0x708): server.dll:0x970030, fires m_OnStartTouchAll; guess: placeholder name
    virtual void TriggerSlot226(CBaseEntity* pOther);     // slot 226 (+0x710): server.dll:0x970080, fires m_OnEndTouchAll; guess: placeholder name

    bool m_bDisabled;                         // +0x6b8
    int64_t m_iFilterName;                    // +0x6c0
    CBaseHandle m_hFilter;                    // +0x6c8
    CEntityIOOutput m_OnStartTouch;           // +0x6d0..+0x6f8
    CEntityIOOutput m_OnStartTouchAll;        // +0x6f8..+0x720
    CEntityIOOutput m_OnEndTouch;             // +0x720..+0x748
    CEntityIOOutput m_OnEndTouchAll;          // +0x748..+0x770
    CEntityIOOutput m_OnTouching;             // +0x770..+0x798
    CEntityIOOutput m_OnNotTouching;          // +0x798..+0x7c0
    // src: the data description (0x96e750) saves it as a vector of entity handles; the schema has only its 24 bytes
    CUtlVector<CHandle<CBaseEntity>> m_hTouchingEntities; // +0x7c0..+0x7d8
    bool m_bClientSidePredicted;              // +0x7d8
};
static_assert(offsetof(CBaseTrigger, m_bDisabled) == 0x6b8, "CBaseTrigger::m_bDisabled");
static_assert(offsetof(CBaseTrigger, m_iFilterName) == 0x6c0, "CBaseTrigger::m_iFilterName");
static_assert(offsetof(CBaseTrigger, m_OnTouching) == 0x770, "CBaseTrigger::m_OnTouching");
static_assert(offsetof(CBaseTrigger, m_OnNotTouching) == 0x798, "CBaseTrigger::m_OnNotTouching");
static_assert(offsetof(CBaseTrigger, m_hTouchingEntities) == 0x7c0, "CBaseTrigger::m_hTouchingEntities");
static_assert(offsetof(CBaseTrigger, m_bClientSidePredicted) == 0x7d8, "CBaseTrigger::m_bClientSidePredicted");
static_assert(sizeof(CBaseTrigger) == 0x7e0, "CBaseTrigger size");
