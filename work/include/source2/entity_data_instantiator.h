#pragma once

#include "tier1/utlhashtable.h"

class CBaseEntity;
struct vphysicsupdateai_t; // src: RTTI

// src: RTTI - server.dll:0x76a600, slot 3
template <class T>
class CEntityDataInstantiator {
public:
    virtual ~CEntityDataInstantiator(); // server.dll:0x76b370
    virtual T* FindData(CBaseEntity* entity); // src: guess - 0x76a740
    virtual T* GetOrCreateData(CBaseEntity* entity); // src: guess - 0x76a670
    virtual void DestroyData(CBaseEntity* entity);
    CUtlHashtable<CBaseEntity*, T*> m_Data;
};

static_assert(sizeof(UtlHashtableEntry_t<CBaseEntity*, vphysicsupdateai_t*>) == 20, "entity data entry");
