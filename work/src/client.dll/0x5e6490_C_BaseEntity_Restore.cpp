// src: RTTI (.?AVC_DOTA_LightInfo@@ / .?AVC_BaseEntity@@ in client.dll:0x5e6490, 310 B);
//      schema C_BaseEntity::m_hGroundEntity (+0x3b4); public SDK C_BaseEntity::Restore(IRestore&).

#include <stddef.h>
#include <stdint.h>

#include "include/w193_entity_lookup.h"

class IRestoreClient {
public:
    virtual void R00(); virtual void R01(); virtual void R02(); virtual void R03();
    virtual int32_t ReadAll(void* pLeafObject, datamap_t* pLeafMap); // slot 4 (+0x20)
    virtual void R05(); virtual void R06(); virtual void R07(); virtual void R08(); virtual void R09();
    virtual void R10(); virtual void R11(); virtual void R12(); virtual void R13(); virtual void R14();
    virtual void R15(); virtual void R16(); virtual void R17(); virtual void R18(); virtual void R19();
    virtual void R20(); virtual void R21(); virtual void R22(); virtual void R23(); virtual void R24();
    virtual void R25(); virtual void R26(); virtual void R27(); virtual void R28(); virtual void R29();
    virtual void R30(); virtual void R31(); virtual void R32(); virtual void R33(); virtual void R34();
    virtual void R35(); virtual void R36(); virtual void R37(); virtual void R38(); virtual void R39();
    virtual void R40(); virtual void R41(); virtual void R42(); virtual void R43(); virtual void R44();
    virtual void R45(); virtual void R46(); virtual void R47(); virtual void R48(); virtual void R49();
    virtual void R50(); virtual void R51(); virtual void R52(); virtual void R53(); virtual void R54();
    virtual void R55(); virtual void R56(); virtual void R57(); virtual void R58(); virtual void R59();
    virtual void R60(); virtual void R61(); virtual void R62(); virtual void R63(); virtual void R64();
    virtual void SetNetworkedEntity(bool bNetworked); // slot 65 (+0x208)
};

extern void GroundEntity_RegisterFollower(C_BaseEntity* pGround, C_BaseEntity* pEnt); // src: client.dll:0x8706a0 guess: name

static inline int GetEntityEntryIndex(const C_BaseEntity* pEnt) {
    if (!pEnt->m_pEntity) {
        return CBaseHandle::ENT_ENTRY_MASK;
    }
    uint32_t nHandle = pEnt->m_pEntity->m_EHandle;
    return (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
        ? CBaseHandle::ENT_ENTRY_MASK
        : static_cast<int>(nHandle & CBaseHandle::ENT_ENTRY_MASK);
}

static inline bool IsEntityNetworked(const C_BaseEntity* pEnt) {
    if (pEnt->m_pEntity->m_flags & 0x800u) {
        return static_cast<bool>((pEnt->m_pEntity->m_flags >> 6) & 1u);
    }
    return static_cast<uint32_t>(GetEntityEntryIndex(pEnt)) < 0x4000u;
}

int32_t C_BaseEntity_Restore(C_BaseEntity* pEnt, IRestoreClient& restore) {
    restore.SetNetworkedEntity(IsEntityNetworked(pEnt));
    datamap_t* pMap = pEnt->GetDataDescMap();
    int32_t status = restore.ReadAll(pEnt, pMap);
    if (EntityFromHandle(pEnt->m_hGroundEntity)) {
        GroundEntity_RegisterFollower(GameEntityFromHandle(pEnt->m_hGroundEntity), pEnt);
    }
    restore.SetNetworkedEntity(false);
    return status;
}
