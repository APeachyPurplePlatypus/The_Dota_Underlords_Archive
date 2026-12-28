#pragma once
// src: RTTI (.?AVCPhysSaveRestoreBlockHandler@@); public Source SDK physics_saverestore.cpp and isaverestore.h.
// Source 2 CPhysSaveRestoreBlockHandler shared header.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "mathlib/vector.h"
#include "tier1/utlmap.h"
#include "tier1/utlpriorityqueue.h"
#include "tier1/utlvector.h"
#include "tier1_containers.h"
#include "gameentitysystem.h"

class CGameSaveRestoreInfo;
struct typedescription_t;
struct datamap_t;

// The slots of ISave and IRestore that the handler uses. guess: slot names (public SDK isaverestore.h)
class IPhysSaveRestoreWriter {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual int WriteAll(const void* pStruct, const datamap_t* pMap);  // slot 5 (+0x28)
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void WriteShort(const int16_t* pValue, int nCount = 1);    // slot 11 (+0x58)
};

class IPhysSaveRestoreReader {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual int ReadAll(void* pStruct, const datamap_t* pMap); // slot 4 (+0x20)
    virtual void v05(); virtual void v06();
    virtual void StartBlock(); // slot 7 (+0x38): server.dll:0x8c9611
    virtual void v08(); virtual void v09();
    virtual void EndBlock(); // slot 10 (+0x50): server.dll:0x8c9671
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual int16_t ReadShort(); // slot 15 (+0x78)
};

extern int16_t g_nPhysSaveVersion;
extern datamap_t g_PhysSaveHeaderDataMap; // server.dll:0x11b47b0; guess: name
extern datamap_t g_PhysObjectHeaderDataMap; // server.dll:0x11b4a08; guess: name

#ifdef CLIENT_DLL
class C_BaseEntity;
typedef C_BaseEntity CSharedBaseEntity;
#else
class CBaseEntity;
typedef CBaseEntity CSharedBaseEntity;
#endif

// src: public SDK datamap.h. Only the members that QueueRestore reads.
struct typedescription_t {
    uint64_t m_nOpaque00;          // +0x00 field type and flags
    const char* fieldName;         // +0x08
    int32_t fieldOffset;           // +0x10
    unsigned short fieldSize;      // +0x14
};

// public SDK physics_saverestore.cpp
struct bbox_t {
    Vector mins, maxs;
};
struct sphere_t {
    float radius;
};

// src: public SDK physics_saverestore.cpp; type name CPhysSaveRestoreBlockHandler::CEntityRestoreSet in the NewNode instance
//      client.dll and server.dll
struct PhysObjectHeader_t {
    PhysObjectHeader_t() { memset(this, 0, sizeof(*this)); }

    int type;                    // +0x00 PhysInterfaceId_t
    CHandle<CSharedBaseEntity> hEntity; // +0x04
    CUtlSymbolLarge fieldName;   // +0x08
    int nObjects;                // +0x10
    CUtlSymbolLarge modelName;   // +0x18
    bbox_t bbox;                 // +0x20
    sphere_t sphere;             // +0x38
    int iCollide;                // +0x3c
};
static_assert(sizeof(PhysObjectHeader_t) == 0x40, "PhysObjectHeader_t size");

// public SDK physics_saverestore.cpp
class IPhysicsObjectBody;
struct PhysBlockHeader_t {
    int nSaved;
    IPhysicsObjectBody* pWorldObject;
};

// public SDK isaverestore.h; slot order as in client.dll:0xe921c8 and server.dll:0xf45ea0
class ISaveRestoreBlockHandler {
public:
    virtual const char* GetBlockName() = 0;
    virtual void PreSave(CGameSaveRestoreInfo* pSaveRestoreInfo) = 0;
    virtual void Save(IPhysSaveRestoreWriter* pSave) = 0;
    virtual void WriteSaveHeaders(IPhysSaveRestoreWriter* pSave) = 0;
    virtual void PostSave() = 0;
    virtual void PreRestore() = 0;
    virtual void ReadRestoreHeaders(IPhysSaveRestoreReader* pRestore) = 0;
    virtual void Restore(IPhysSaveRestoreReader* pRestore, int nSpawnGroup, bool createPlayers) = 0;
    virtual void PostRestore() = 0;
};

class CDefSaveRestoreBlockHandler : public ISaveRestoreBlockHandler {
};

// RTTI: the server class is an IEntityListener too (second table server.dll:0xf45ef0 at +0x08).
#ifdef CLIENT_DLL
class CPhysSaveRestoreBlockHandler : public CDefSaveRestoreBlockHandler {
#else
class CPhysSaveRestoreBlockHandler : public CDefSaveRestoreBlockHandler, public IEntityListener {
#endif
public:
    struct QueuedItem_t {
        PhysObjectHeader_t header; // +0x00
        void** ppPhysObj;          // +0x40
    };
    class CEntityRestoreSet : public CUtlVector<QueuedItem_t> {
    public:
        int Add(CSharedBaseEntity* pOwner, const typedescription_t* pTypedesc, void** ppPhysObj, int type); // public SDK, expanded in QueueRestore
    };

    void RestoreBlock(IPhysSaveRestoreReader* pRestore, const PhysObjectHeader_t& header); // public SDK; server.dll:0x8c96a0

    void QueueRestore(CSharedBaseEntity* pOwner, const typedescription_t* pTypedesc, void** ppPhysObj, int type); // server.dll:0x8ca030, client.dll:0x874a10

    void QueueSave(CSharedBaseEntity* pOwner, const typedescription_t* pTypedesc, void** ppPhysObj, int type);    // server.dll:0x8c9e50, client.dll:0x874830

    CPhysSaveRestoreBlockHandler() : m_QueuedSaves(0, 0, SaveQueueFunc), m_QueuedRestores(0, 0, EntityLessFunc) {}

    virtual const char* GetBlockName();
    virtual void PreSave(CGameSaveRestoreInfo* pSaveRestoreInfo);
    virtual void Save(IPhysSaveRestoreWriter* pSave);
    virtual void WriteSaveHeaders(IPhysSaveRestoreWriter* pSave);                               // server.dll:0x8c9440, client.dll:0x873f30
    virtual void PostSave();                                                                    // server.dll:0x8c9490, client.dll:0x873f80
    virtual void PreRestore();
    virtual void ReadRestoreHeaders(IPhysSaveRestoreReader* pRestore);                          // server.dll:0x8c9500, client.dll:0x873fd0
    virtual void Restore(IPhysSaveRestoreReader* pRestore, int nSpawnGroup, bool createPlayers);
    virtual void PostRestore();
#ifndef CLIENT_DLL
    virtual void OnEntityCreated(CEntityInstance* pEntity);
    virtual void OnEntitySpawned(CEntityInstance* pEntity);
    virtual void OnEntityDeleted(CEntityInstance* pEntity); // server.dll:0x8ca1f0
    virtual void OnEntityParentChanged(CEntityInstance* pEntity, CEntityInstance* pNewParent);
#endif

    // public SDK CDefOps<CBaseEntity*>::LessFunc. server.dll:0x3a4510, client.dll:0x25a730; guess: name
    static bool EntityLessFunc(CSharedBaseEntity* const& left, CSharedBaseEntity* const& right) { return left < right; }
    static bool SaveQueueFunc(const QueuedItem_t& left, const QueuedItem_t& right); // server.dll:0x8ca370, client.dll:0x874bd0

    CUtlPriorityQueue<QueuedItem_t> m_QueuedSaves;                    // +0x10 server / +0x08 client
    CUtlMap<CSharedBaseEntity*, CEntityRestoreSet*> m_QueuedRestores; // +0x30 server / +0x28 client
    bool m_fDoLoad;                                                   // +0x58 server / +0x50 client
    PhysBlockHeader_t m_SaveHeader;                                   // +0x60 server / +0x58 client; guess: name
};
#ifdef CLIENT_DLL
static_assert(offsetof(CPhysSaveRestoreBlockHandler, m_QueuedSaves) == 0x08, "client m_QueuedSaves");
static_assert(offsetof(CPhysSaveRestoreBlockHandler, m_fDoLoad) == 0x50, "client m_fDoLoad");
static_assert(offsetof(CPhysSaveRestoreBlockHandler, m_SaveHeader) == 0x58, "client m_SaveHeader");
#else
static_assert(offsetof(CPhysSaveRestoreBlockHandler, m_QueuedSaves) == 0x10, "server m_QueuedSaves");
static_assert(offsetof(CPhysSaveRestoreBlockHandler, m_fDoLoad) == 0x58, "server m_fDoLoad");
static_assert(offsetof(CPhysSaveRestoreBlockHandler, m_SaveHeader) == 0x60, "server m_SaveHeader");
#endif

extern CPhysSaveRestoreBlockHandler g_PhysSaveRestoreBlockHandler; // src: server.dll:0x11f98b8, client.dll:0x10beec0
