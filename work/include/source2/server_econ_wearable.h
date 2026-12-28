#pragma once
// src: RTTI (.?AVCEconWearable@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEconWearable 0x990 [0 fields], base CBaseModelEntity 0x638);
//      reads server_abilities.h & server_entities.h read-only.
// Standalone Source 2 server CEconWearable header.

#include <stddef.h>
#include <stdint.h>

#include "server_abilities.h"

struct CWearableModelArg {
    uint64_t m_nHandle;
    CWearableModelArg() : m_nHandle(0) {}
    CWearableModelArg(const CWearableModelArg& other) : m_nHandle(other.m_nHandle) {}
};
static_assert(sizeof(CWearableModelArg) == 8, "CWearableModelArg size");

// guess: name; +0x838 is the IHasAttributes subobject of CEconEntity (server_econ_entity.h)
namespace server {
class CAttributeManager;
}
class IWearableAttrManager {
public:
    virtual void Am0(); virtual void Am1();
    virtual server::CAttributeManager* GetAttributeContainer(); // slot 2 (+0x10): server.dll:0x9dc3f0
    virtual void Am3(); virtual void Am4();
    virtual void ClearCache(); // slot 5 (+0x28)
};

class IWearableEntityOps {
public:
    virtual void We00(); virtual void We01(); virtual void We02(); virtual void We03(); virtual void We04();
    virtual void We05(); virtual void We06(); virtual void We07(); virtual void We08(); virtual void We09();
    virtual void We10(); virtual void We11(); virtual void We12(); virtual void We13(); virtual void We14();
    virtual void We15(); virtual void We16(); virtual void We17(); virtual void We18(); virtual void We19();
    virtual void We20(); virtual void We21(); virtual void We22(); virtual void We23(); virtual void We24();
    virtual void We25(); virtual void We26(); virtual void We27(); virtual void We28(); virtual void We29();
    virtual void We30(); virtual void We31(); virtual void We32(); virtual void We33(); virtual void We34();
    virtual void We35(); virtual void We36(); virtual void We37(); virtual void We38();
    virtual void SetOwnerEntity(CBaseEntity* pOwner); // slot 39 (+0x138)
    virtual void We40(); virtual void We41(); virtual void We42(); virtual void We43(); virtual void We44();
    virtual void We45(); virtual void We46(); virtual void We47(); virtual void We48(); virtual void We49();
    virtual void We50(); virtual void We51(); virtual void We52(); virtual void We53(); virtual void We54();
    virtual void We55(); virtual void We56(); virtual void We57(); virtual void We58(); virtual void We59();
    virtual void We60(); virtual void We61(); virtual void We62(); virtual void We63(); virtual void We64();
    virtual void We65(); virtual void We66(); virtual void We67(); virtual void We68(); virtual void We69();
    virtual void We70(); virtual void We71(); virtual void We72();
    virtual void ChangeTeam(int32_t iTeamNum); // slot 73 (+0x248)
};

extern Vector g_WearableVecOrigin; // src: server.dll:0x12557a0

void Server_WearableGlowDestroy(void* pGlow, bool bImmediate);                                       // src: server.dll:0x865140
void Server_WearableBaseSetModel(CBaseModelEntity* pSelf, CWearableModelArg a, CWearableModelArg b); // src: server.dll:0x7e71f0
void Server_WearableUpdateCollisionBounds(CCollisionProperty* pProp);                                // src: server.dll:0x806810
bool Server_WearableDisableCollision(CCollisionProperty* pProp); // src: server.dll:0x804e80; clears bit 5 of the function mask, true when it was set
void Server_WearableFollowEntity(CBaseEntity* pSelf, CBaseEntity* pOther, bool bBoneMerge);          // src: server.dll:0x3ac830
void Server_WearableStopFollowing(CBaseEntity* pSelf);                                               // src: server.dll:0x3ac6c0
bool Server_WearableIsEntityActive(CBaseEntity* pSelf);                                              // src: server.dll:0xb19590

// src: guess - server.dll:0x717d70 reads the byte at +0x18.
uint8_t Server_WearableReadContextByte(const void* pContext);

// ---- CEconWearable (schema server.dll.json: sizeof 0x990, base CBaseModelEntity 0x638) ----
class AI_Response;
class IRecipientFilter;

class CEconWearable : public CBaseModelEntity {
public:
    // slots 210..214 are CBaseModelEntity's (server_entities.h)
    virtual void Ew215(); virtual void Ew216();
    virtual void Ew217(); virtual void Ew218(); virtual void Ew219(); virtual void Ew220(); virtual void Ew221();
    virtual void Ew222(); virtual void Ew223(); virtual void Ew224(); virtual void Ew225(); virtual void Ew226();
    virtual void Ew227(); virtual void Ew228(); virtual void Ew229(); virtual void Ew230(); virtual void Ew231();
    virtual void Ew232(); virtual void Ew233(); virtual void Ew234(); virtual void Ew235(); virtual void Ew236();
    virtual void Ew237(); virtual void Ew238(); virtual void Ew239(); virtual void Ew240(); virtual void Ew241();
    virtual void Ew242(); virtual void Ew243(); virtual void Ew244(); virtual void Ew245(); virtual void Ew246();
    virtual void Ew247(); virtual void Ew248(); virtual void Ew249(); virtual void Ew250(); virtual void Ew251();
    virtual void Ew252(); virtual void Ew253(); virtual void Ew254(); virtual void Ew255(); virtual void Ew256();
    virtual void Ew257(); virtual void Ew258(); virtual void Ew259(); virtual void Ew260(); virtual void Ew261();
    virtual void Ew262(); virtual void Ew263(); virtual void Ew264(); virtual void Ew265();
    // src: guess - slot 266 (+0x850), first three argument types unknown.
    virtual bool CheckContextAndAccept(uintptr_t, uintptr_t, uintptr_t, const void* pContext);
    // src: guess - slot 267 (+0x858), inherited from CBaseFlex.
    virtual float PlayScene(const char* scene, float delay, AI_Response* response, IRecipientFilter* filter);
    virtual void Ew268(); virtual void Ew269(); virtual void Ew270(); virtual void Ew271();
    virtual void Ew272(); virtual void Ew273(); virtual void Ew274(); virtual void Ew275();
    virtual void UpdateBodygroups(CBaseEntity* pOwner, int32_t iState);      // slot 276 (+0x8a0) public SDK name; client slot 289
    virtual void Ew277(); virtual void Ew278(); virtual void Ew279(); virtual void Ew280();
    virtual void RemoveFrom(CBaseEntity* pOwner, bool bForce);              // slot 281 (+0x8c8) public SDK order; client slot 294
    virtual bool CanEquip(CBaseEntity* pOwner);                             // slot 282 (+0x8d0) public SDK name; client slot 295

    int GetLoadoutSlot();                                                   // server.dll:0x9dc3e0 (172 B) guess: name
    void UpdateOnRemove();                                                  // server.dll:0x995770 (76 B)
    void SetWearableModel(CWearableModelArg a, CWearableModelArg b);        // server.dll:0x9dbd10 (98 B)
    void Equip(CBaseEntity* pOwner);                                        // server.dll:0x9dbe50 (201 B)
    void UnEquip(CBaseEntity* pOwner);                                      // server.dll:0x9dbf20 (62 B)

    uint8_t m_OpaqueAnim638[0x40];           // +0x638..+0x678 // RULE-EXCEPTION: filler-member, opaque CBaseAnimating prefix before m_bHasAnimGraphCache (+0x678)
    bool m_bHasAnimGraphCache;               // +0x678
    uint8_t m_OpaqueAnim679[0x1bf];          // +0x679..+0x838 // RULE-EXCEPTION: filler-member, opaque CBaseAnimating / CEconEntity fields before m_AttributeManager (+0x838)
    IWearableAttrManager m_AttributeManager; // +0x838
    uint8_t m_OpaqueAttrTail[0x150];         // +0x840..+0x990 // RULE-EXCEPTION: filler-member, opaque CEconWearable tail after m_AttributeManager vptr (+0x840)
};
static_assert(offsetof(CEconWearable, m_bHasAnimGraphCache) == 0x678, "CEconWearable::m_bHasAnimGraphCache");
static_assert(offsetof(CEconWearable, m_AttributeManager) == 0x838, "CEconWearable::m_AttributeManager");
static_assert(sizeof(CEconWearable) == 0x990, "CEconWearable size");
