#pragma once
// src: RTTI (.?AVCPointValueRemapper@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPointValueRemapper 0x640 [46 fields], base CBaseEntity);
//      str ("    interp: %f");
//      imp (tier0.dll!V_snprintf);
//      reads server_trigger.h and server_entities.h read-only.
// Standalone Source 2 server CPointValueRemapper header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"
#include "variant.h"

class CEntityInstance;
struct datamap_t;

extern "C" {
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);
}

void Server_ValueRemapperBaseSpawn(CBaseEntity* pSelf, CEntityKeyValues* pKV); // src: server.dll:0x7d94a0
void Server_ValueRemapperThink();                                              // src: server.dll:0x90d690

// ---- CPointValueRemapper (schema server.dll.json: sizeof 0x640, 46 fields, base CBaseEntity) ----
class CPointValueRemapper : public CBaseEntity {
public:
    static datamap_t m_DataMap; // src: server.dll:0x11d6018 (CPointValueRemapper data description map)

    CPointValueRemapper();                                                  // server.dll:0x90cab0
    CSchemaClassBinding* Schema_DynamicBinding() override;                  // slot 0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope);  // inlined into the class ops 0x910d60 (op 0)

    typedef CBaseEntity BaseClass;
    void Activate(int nActivateType) override;                              // slot 9, server.dll:0x90d0c0 (638 B)
    void SetEnabled(bool bEnabled, bool bForce);                            // server.dll:0x90d550 (313 B) guess: name
    void AddOutputEntities(const CUtlSymbolLarge& iszName);                 // server.dll:0x90ff30 (598 B) guess: name
    void Spawn(CEntityKeyValues* pKV);                                      // server.dll:0x90d030 (130 B)
    // The entity it listens to was teleported: the previous test point moves along.
    void NotifySystemEvent(CBaseEntity* pNotify, notify_system_event_t eventType, const notify_system_event_params_t& params) override; // slot 133, server.dll:0x90f730 (219 B)
    void UpdateFromTestPoint(const Vector& vecTestPoint, const float& flPreviousValue);              // server.dll:0x90db70 guess: name
    int32_t DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags);  // server.dll:0x90d340 (181 B)
    void UpdateThink();                                                     // server.dll:0x90d690; name: data description (0x90b540)
    bool UpdateInput(float flDeltaTime);                                    // server.dll:0x90e590 guess: name; whether a hand is engaged
    void Engage();                                                          // server.dll:0x90f810 guess: name; fires m_OnEngage
    void Disengage();                                                       // server.dll:0x90fb90 guess: name; fires m_OnDisengage
    void UpdateMomentum(float flDeltaTime);                                 // server.dll:0x90ebf0 guess: name

    // src: input table in server.dll:0x90b110 ("Enable", "Disable", "SetMomentumType", "SetMomentumModifier",
    //      "SetSnapValue", "SetEngageDistance", "SetDisengageistance" [sic]), all bound through adapter 0x3c67e0.
    // guess: method names (Input + input table name; SetDisengageDistance matches 0x910a10_CPointValueRemapper_StringInputs.cpp).
    void InputEnable(CEntityInstance* pCaller, void* pContext, CEntityInstance* pActivator, const CVariant& value);                // server.dll:0x90d400
    void InputDisable(CEntityInstance* pCaller, void* pContext, CEntityInstance* pActivator, const CVariant& value);               // server.dll:0x90d4f0
    void InputSetMomentumType(CEntityInstance* pCaller, void* pContext, CEntityInstance* pActivator, const CVariant& value);       // server.dll:0x910a10
    void InputSetMomentumModifier(CEntityInstance* pCaller, void* pContext, CEntityInstance* pActivator, const CVariant& value);   // server.dll:0x910aa0
    void InputSetSnapValue(CEntityInstance* pCaller, void* pContext, CEntityInstance* pActivator, const CVariant& value);          // server.dll:0x910b50
    void InputSetEngageDistance(CEntityInstance* pCaller, void* pContext, CEntityInstance* pActivator, const CVariant& value);     // server.dll:0x910c00
    void InputSetDisengageDistance(CEntityInstance* pCaller, void* pContext, CEntityInstance* pActivator, const CVariant& value);  // server.dll:0x910cb0

    bool m_bDisabled;                         // +0x440
    bool m_bUpdateOnClient;                   // +0x441
    alignas(4) int32_t m_nInputType;          // +0x444
    CUtlSymbolLarge m_iszRemapLineStartName = { nullptr }; // +0x448
    CUtlSymbolLarge m_iszRemapLineEndName = { nullptr }; // +0x450
    CBaseHandle m_hRemapLineStart;            // +0x458
    CBaseHandle m_hRemapLineEnd;              // +0x45c
    float m_flMaximumChangePerSecond;         // +0x460
    float m_flDisengageDistance;              // +0x464
    float m_flEngageDistance;                 // +0x468
    uint32_t m_bRequiresUseKey;               // +0x46c
    int64_t m_nOutputType;                    // +0x470
    CUtlSymbolLarge m_iszOutputEntityName = { nullptr }; // +0x478
    CUtlSymbolLarge m_iszOutputEntity2Name = { nullptr }; // +0x480
    CUtlSymbolLarge m_iszOutputEntity3Name = { nullptr }; // +0x488
    CUtlSymbolLarge m_iszOutputEntity4Name = { nullptr }; // +0x490
    CUtlVectorRaw m_hOutputEntities;          // +0x498..+0x4b0
    int32_t m_nHapticsType;                   // +0x4b0
    int32_t m_nMomentumType;                  // +0x4b4
    float m_flMomentumModifier;               // +0x4b8
    float m_flSnapValue;                      // +0x4bc
    float m_flCurrentMomentum;                // +0x4c0
    int32_t m_nRatchetType;                   // +0x4c4
    float m_flRatchetOffset;                  // +0x4c8
    float m_flInputOffset;                    // +0x4cc
    int32_t m_nLiteralHand;                   // +0x4d0
    bool m_bEngaged;                          // +0x4d4
    bool m_bFirstUpdate;                      // +0x4d5
    alignas(4) float m_flPreviousValue;       // +0x4d8
    float m_flPreviousUpdateTickTime;         // +0x4dc
    Vector m_vecPreviousTestPoint;            // +0x4e0..+0x4ec
    CBaseHandle m_hUsingPlayer;               // +0x4ec
    float m_flCustomOutputValue;              // +0x4f0
    uint32_t m_nAlign4f4;                     // +0x4f4
    int64_t m_iszSoundEngage;                 // +0x4f8
    int64_t m_iszSoundDisengage;              // +0x500
    int64_t m_iszSoundReachedValueZero;       // +0x508
    int64_t m_iszSoundReachedValueOne;        // +0x510
    int64_t m_iszSoundMovingLoop;             // +0x518
    uint64_t m_sndMovingLoop;                 // +0x520
    CEntityOutput m_Position;                 // +0x528..+0x550
    CEntityOutput m_PositionDelta;            // +0x550..+0x578
    CEntityOutput m_OnReachedValueZero;       // +0x578..+0x5a0
    CEntityOutput m_OnReachedValueOne;        // +0x5a0..+0x5c8
    CEntityOutput m_OnReachedValueCustom;     // +0x5c8..+0x5f0
    CEntityOutput m_OnEngage;                 // +0x5f0..+0x618
    CEntityOutput m_OnDisengage;              // +0x618..+0x640
};
static_assert(offsetof(CPointValueRemapper, m_bDisabled) == 0x440, "CPointValueRemapper::m_bDisabled");
static_assert(offsetof(CPointValueRemapper, m_hOutputEntities) == 0x498, "CPointValueRemapper::m_hOutputEntities");
static_assert(offsetof(CPointValueRemapper, m_flPreviousValue) == 0x4d8, "CPointValueRemapper::m_flPreviousValue");
static_assert(offsetof(CPointValueRemapper, m_Position) == 0x528, "CPointValueRemapper::m_Position");
static_assert(offsetof(CPointValueRemapper, m_OnDisengage) == 0x618, "CPointValueRemapper::m_OnDisengage");
static_assert(sizeof(CPointValueRemapper) == 0x640, "CPointValueRemapper size");
