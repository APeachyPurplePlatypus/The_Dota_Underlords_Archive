#pragma once
// src: RTTI (.?AVCGameParticleManager@@ vtable server.dll:0xef9978, 10 slots;
//            .?AVCDAC_ParticleManager@@ : CGameParticleManager vtable server.dll:0xdb8780, 10 slots);
//      schema ParticleIndex_t (work/schemas/server.dll.json, size 4, m_Data);
//      str "CGameParticleManager::SetParticleControlEnt: Unable to lookup attachment %s on model %s";
//      protobuf CUserMsg_ParticleManager.CreateParticle / .DestroyParticle (work/protos/usermessages.proto).
// The one DAC particle-manager declaration (replaces the two stand-ins IDACParticleManager / CParticleCreateDesc in
// server_dac_modifier_batrider_napalm.h and PmSlot0..5 here; those names remain as legacy aliases there).
// Slot table and evidence: work/notes/dac-vtable-and-type-map.md section 1.5. Owner: i4 (work/notes/shared-header-changes.md).

#include <stddef.h>
#include <stdint.h>

#include "particle_index.h"
#include "tier1_containers.h"

class CBaseEntity;
class IRecipientFilter;
class CUserMsg_ParticleManager;
class Vector;

struct CDACParticleHandle {
    void* m_pHandle; // +0x00
};
static_assert(sizeof(CDACParticleHandle) == 0x08, "CDACParticleHandle size");

// Create description passed to CGameParticleManager::CreateParticle (slot 5); slot 5 copies exactly 0x30 bytes.
// 229 open call sites build it on the stack: name, attach type (1/2/7/8), entity, then zero/optional members.
// Member roles follow the fields of CUserMsg_ParticleManager.CreateParticle that the base create (0x722b20) fills.
// Constructor (i4c): slot 0 (0x7227a0) default-constructs a local as { null, 2, null, null, null, 0, false }, and the
// one-shot create sites (0x24e570, 0x243aa0, 0x2439a0, 0x29c9a0) reproduce the shipped store schedule only when name,
// attach type and entity are constructor arguments of a temporary (aggregate / assign-after-construct forms differ).
// guess: one constructor with every argument defaulted (the binary cannot tell it from a default constructor plus
// overloads); the trailing four arguments are assumed from the sites that pass a filter / modifier entity / team.
struct CDACParticleCreateInfo {
    CDACParticleCreateInfo(const char* pszParticleName = nullptr, int32_t nAttachType = 2, CBaseEntity* pEntity = nullptr,
                           IRecipientFilter* pFilter = nullptr, CBaseEntity* pEntityForModifiers = nullptr,
                           int32_t nTeamBehavior = 0, bool bApplyVoiceBanRules = false)
        : m_pszParticleName(pszParticleName),
          m_nAttachType(nAttachType),
          m_pEntity(pEntity),
          m_pFilter(pFilter),
          m_pEntityForModifiers(pEntityForModifiers),
          m_nTeamBehavior(nTeamBehavior),
          m_bApplyVoiceBanRules(bApplyVoiceBanRules) {}

    const char* m_pszParticleName;    // +0x00 src: resolved as a "vpcf" resource in slot 5 (0x2ccd20)
    int32_t m_nAttachType;            // +0x08 ParticleAttachment_t; written to CreateParticle.attach_type (0x722dc6)
    CBaseEntity* m_pEntity;           // +0x10 written to CreateParticle.entity_handle through slot 8 (0x722e35)
    IRecipientFilter* m_pFilter;      // +0x18 guess: name; 0x722b20 sends to it when set, else to a local
                                      //       CReliableBroadcastRecipientFilter (vtable 0xe369b8)
    CBaseEntity* m_pEntityForModifiers; // +0x20 guess: name from CreateParticle.entity_handle_for_modifiers;
                                        //       slot 0 (0x7227a0) defaults it to m_pEntity
    int32_t m_nTeamBehavior;          // +0x28 guess: name from CreateParticle.team_behavior (int, 0 at most sites)
    bool m_bApplyVoiceBanRules;       // +0x2c guess: name from CreateParticle.apply_voice_ban_rules (bool)
};
static_assert(offsetof(CDACParticleCreateInfo, m_nAttachType) == 0x08, "CDACParticleCreateInfo::m_nAttachType");
static_assert(offsetof(CDACParticleCreateInfo, m_pEntity) == 0x10, "CDACParticleCreateInfo::m_pEntity");
static_assert(offsetof(CDACParticleCreateInfo, m_pFilter) == 0x18, "CDACParticleCreateInfo::m_pFilter");
static_assert(offsetof(CDACParticleCreateInfo, m_pEntityForModifiers) == 0x20, "CDACParticleCreateInfo::m_pEntityForModifiers");
static_assert(offsetof(CDACParticleCreateInfo, m_nTeamBehavior) == 0x28, "CDACParticleCreateInfo::m_nTeamBehavior");
static_assert(offsetof(CDACParticleCreateInfo, m_bApplyVoiceBanRules) == 0x2c, "CDACParticleCreateInfo::m_bApplyVoiceBanRules");
static_assert(sizeof(CDACParticleCreateInfo) == 0x30, "CDACParticleCreateInfo size");

class CGameParticleManager;
class CDAC_ParticleManager;

void Server_BaseParticleCreateWithHandle(
    CDAC_ParticleManager* pSelf,
    int32_t nIndex,
    const CDACParticleHandle& hHandle,
    const CDACParticleCreateInfo& info); // src: server.dll:0x722b20 (= CGameParticleManager slot 6 body)

// ---- CGameParticleManager (RTTI, vtable server.dll:0xef9978) ----
class CGameParticleManager {
public:
    // src: inlined in CGameParticleManagerSystem::GameInit (server.dll:0x726b00): sets base vtable, constructs
    //      m_ParticleIndices, calls PurgeAndDeleteElements(), and zeroes m_nNextIndex.
    CGameParticleManager() {
        m_ParticleIndices.PurgeAndDeleteElements();
        m_nNextIndex = 0;
    }

    // non-virtual, out of line (the 10-slot vtable has no destructor slot); CGameParticleManagerSystem::GameShutdown
    // server.dll:0x726bf0 = `call 0x722490; operator delete(p, 0x28)` (lt4 REQUEST 2026-11-29)
    ~CGameParticleManager(); // src: server.dll:0x722490

    // slot 0 (0x7227a0, body in work/src/server.dll/0x7227a0_CGameParticleManager_CreateParticleForEntity.cpp): returns
    // an invalid index when the bool is set or info.m_pEntity is null; otherwise takes m_nNextIndex++, defaults
    // m_pEntityForModifiers to m_pEntity and calls CreateParticle (slot 5). Nobody calls or overrides it in open code.
    // guess: name (from the required entity) and the meaning of the bool.
    virtual ParticleIndex_t CreateParticleForEntity(bool bSuppress, const CDACParticleCreateInfo& info);
    // slot 1: the index is the 4-byte class by value (server.dll:0xf7f70 compares m_nFXIndex in memory and re-reads it
    // for the argument; ab1 REQUEST 2026-11-29, r4 lever C2)
    virtual void ReleaseParticleIndex(ParticleIndex_t nIndex);                                  // slot 1 (+0x08) 0x722ab0
    virtual void Unk_2();                                                                       // slot 2 (+0x10) 0x723250, 676 B, not called/overridden
    virtual const char* GetParticleReplacement(const char* pszName, CBaseEntity* pEntity);      // slot 3 (+0x18) base 0x380840, DAC 0x2cce10
    virtual void Unk_4();                                                                       // slot 4 (+0x20) shared `return 0` stub 0x95270
    virtual void CreateParticle(int32_t nIndex, const CDACParticleCreateInfo& info);            // slot 5 (+0x28) 0x2ccd20
    virtual void CreateParticleWithHandle(int32_t nIndex, const CDACParticleHandle& hHandle, const CDACParticleCreateInfo& info); // slot 6 (+0x30) base 0x722b20, DAC 0x2cccd0
    // slot 7 (+0x38): server.dll:0x722580, guess: name. The result is the attachment index: `xor al, al` without a model (0x722632, 0x72265e),
    // otherwise the byte that the model lookup 0xb9d880 returns (0x722644). DAC 0x2ccb10 forwards DAC NPCs to 0x2bcc80.
    virtual uint8_t LookupAttachment(CBaseEntity* pEntity, const char* pszAttachment);
    virtual int32_t GetEntityHandleForParticle(CBaseEntity* pEntity);                          // slot 8 (+0x40) guess: name; result goes to CreateParticle.entity_handle (0x722e39); DAC 0x2ccb30 returns CDAC_NPC::m_nEntIndex
    virtual void SendParticleManagerMessage(IRecipientFilter* pFilter, CUserMsg_ParticleManager* pMsg); // slot 9 (+0x48) guess: name; base 0x722720 posts the CUserMsg_ParticleManager event, DAC 0x2ccb50 also records it

    // Inline index-allocating create used by the 229 open create sites (`mov ebx,[mgr+0x20]; lea eax,[rbx+1];
    // mov [mgr+0x20],eax; call [vtbl+0x28]`): proven on 0x24e570 (one-shot `ReleaseParticleIndex(CreateParticle(
    // CDACParticleCreateInfo(...)))`). guess: name (non-virtual overload). The index object is built before the virtual call and returned: only this
    // gives the shipped registers in the callers of 0x725f60 (0x2526b0; six invented variants, work/notes/particle-index-order-ab2.md).
    ParticleIndex_t CreateParticle(const CDACParticleCreateInfo& info) {
        ParticleIndex_t nIndex(m_nNextIndex++);
        CreateParticle(static_cast<int32_t>(nIndex.m_Data), info);
        return nIndex;
    }

    // Inline (name, attach type, entity) form of the create above: 0x3095a0 loads the manager AFTER the entity
    // argument is evaluated and BEFORE the info stores, which only this nesting reproduces (a temporary
    // CDACParticleCreateInfo at the call site builds the info first). The gate 0x24e570 matches with either form.
    // guess: name (Dota ParticleManager:CreateParticle(name, attach, owner) shape).
    // The filter and the unit for modifiers belong to the same call: at 0x343858, 0x34599d, 0x3466c8, 0x346835 the entities are
    // evaluated first, then the manager is loaded, then the name is fetched (work/notes/particle-manager-order-ab2.md).
    ParticleIndex_t CreateParticle(const char* pszParticleName, int32_t nAttachType, CBaseEntity* pEntity, IRecipientFilter* pFilter = nullptr,
                           CBaseEntity* pEntityForModifiers = nullptr) {
        return CreateParticle(CDACParticleCreateInfo(pszParticleName, nAttachType, pEntity, pFilter, pEntityForModifiers));
    }

    // server.dll:0x725f60, name from its str "CGameParticleManager::SetParticleControlEnt: ...". The result is true on every path (0x72674e); guess: bool.
    // guess: meaning and defaults of the last two parameters. The callers reserve their stack slots (0x2526b0) but pass nothing, the body has constants.
    bool SetParticleControlEnt(ParticleIndex_t nIndex, int32_t nControlPoint, CBaseEntity* pEntity, int32_t nAttachType, const char* pszAttachment, Vector vecOffset,
                               bool bIncludeWearables = false, IRecipientFilter* pFilter = nullptr);
    bool SetParticleControl(int32_t nIndex, int32_t nControlPoint, const Vector& vecValue); // server.dll:0x723500 guess: name (Dota ParticleManager API; fills CUserMsg_ParticleManager.UpdateParticle control_point / position)
    // server.dll:0x723fc0 fills CUserMsg_ParticleManager.UpdateParticleOrient; 0x2ca5b0 passes the three results of AngleVectors.
    // guess: name (Dota ParticleManager:SetParticleControlOrientation)
    void SetParticleControlOrientation(int32_t nIndex, int32_t nControlPoint, const Vector& vecForward, const Vector& vecRight, const Vector& vecUp);
    // server.dll:0x725a10 fills CUserMsg_ParticleManager.UpdateParticleFowProperties; returns true. guess: name (Dota ParticleManager:SetParticleFoWProperties)
    bool SetParticleFoWProperties(int32_t nIndex, int32_t nControlPoint, int32_t nControlPoint2, float flRadius);
    void DestroyParticle(ParticleIndex_t nIndex, bool bDestroyImmediately);  // server.dll:0x722f50 guess: name from CUserMsg_ParticleManager.DestroyParticle(destroy_immediately)
    void SetParticleShouldDraw(int32_t nIndex, bool bShouldDraw);            // server.dll:0x726770 guess: name from CUserMsg_ParticleManager.UpdateParticleShouldDraw(should_draw)

    CUtlVector<ParticleIndex_t*> m_ParticleIndices; // +0x08 guess: name; 0x722b20 allocates a 4-byte index per created particle and appends it, slot 1 searches it
    int32_t m_nNextIndex;                           // +0x20 callers take m_nNextIndex++ before CreateParticle
};
static_assert(offsetof(CGameParticleManager, m_ParticleIndices) == 0x08, "CGameParticleManager::m_ParticleIndices");
static_assert(offsetof(CGameParticleManager, m_nNextIndex) == 0x20, "CGameParticleManager::m_nNextIndex");

// ---- CDAC_ParticleManager (RTTI, vtable server.dll:0xdb8780; overrides slots 3, 6, 7, 8, 9) ----
class CDAC_ParticleManager : public CGameParticleManager {
public:
    virtual const char* GetParticleReplacement(const char* pszName, CBaseEntity* pEntity) override; // 0x2cce10
    virtual void CreateParticleWithHandle(int32_t nIndex, const CDACParticleHandle& hHandle, const CDACParticleCreateInfo& info) override; // slot 6 (0x2cccd0, 70 B)
    virtual uint8_t LookupAttachment(CBaseEntity* pEntity, const char* pszAttachment) override; // 0x2ccb10
    virtual int32_t GetEntityHandleForParticle(CBaseEntity* pEntity) override;                      // 0x2ccb30
    virtual void SendParticleManagerMessage(IRecipientFilter* pFilter, CUserMsg_ParticleManager* pMsg) override; // 0x2ccb50
};

extern CDAC_ParticleManager* g_pDACParticleManager; // src: server.dll:0x11f6960
