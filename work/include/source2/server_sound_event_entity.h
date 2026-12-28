#pragma once
// src: RTTI (.?AVCSoundEventEntity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CSoundEventEntity 0x4f0 [13 fields], base CBaseEntity 0x440);
//      reads server_entities.h read-only.
// Standalone Source 2 server CSoundEventEntity header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "tier1/utlmap.h"
#include "tier1/utlvector.h"
#include "tier1_containers.h"

class ISoundEventAudioSystem {
public:
    virtual void As0(); virtual void As1(); virtual void As2(); virtual void As3();
    virtual void As4(); virtual void As5(); virtual void As6(); virtual void As7();
    virtual void As8(); virtual void As9(); virtual void As10(); virtual void As11();
    virtual void As12(); virtual void As13(); virtual void As14(); virtual void As15();
    virtual void As16(); virtual void As17(); virtual void As18(); virtual void As19();
    virtual void As20(); virtual void As21(); virtual void As22(); virtual void As23();
    virtual void As24(); virtual void As25();
    virtual bool IsSoundPlaying(uint32_t nGuid); // slot 26 (+0xd0)
    virtual void As27(); virtual void As28(); virtual void As29(); virtual void As30();
    virtual void As31(); virtual void As32(); virtual void As33(); virtual void As34();
    virtual void As35(); virtual void As36(); virtual void As37(); virtual void As38();
    virtual void As39(); virtual void As40(); virtual void As41(); virtual void As42();
    virtual void As43();
    virtual bool IsSoundFinished(uint32_t nGuid); // slot 44 (+0x160)
    virtual void As45();
    virtual void GetSoundEventOpvarNames(const char* pszEventName, CUtlVector<const char*>& outNames); // slot 46 (+0x170): server.dll:0x95c0d0
    virtual void As47(); virtual void As48();
    virtual void As49(); virtual void As50(); virtual void As51(); virtual void As52();
    virtual void As53(); virtual void As54(); virtual void As55(); virtual void As56();
    virtual void As57(); virtual void As58(); virtual void As59(); virtual void As60();
    virtual void As61(); virtual void As62(); virtual void As63(); virtual void As64();
    virtual void As65(); virtual void As66(); virtual void As67(); virtual void As68();
    virtual void As69(); virtual void As70(); virtual void As71(); virtual void As72();
    virtual void As73(); virtual void As74(); virtual void As75(); virtual void As76();
    virtual void As77(); virtual void As78(); virtual void As79(); virtual void As80();
    virtual void As81(); virtual void As82(); virtual void As83(); virtual void As84();
    virtual void As85(); virtual void As86(); virtual void As87(); virtual void As88();
    virtual void As89(); virtual void As90(); virtual void As91(); virtual void As92();
    virtual void As93(); virtual void As94();
    virtual float GetSoundElapsedTime(uint32_t nGuid); // slot 95 (+0x2f8)
};

struct CSoundEventFinishedOutput {
    CEntityOutput m_Base;                                   // +0x00 (40 B)
    CUtlMap<const char*, float, uint16_t> m_mapSavedOpvars; // +0x28 (40 B; CSoundEventEntity +0x4b8)
};
static_assert(sizeof(CSoundEventFinishedOutput) == 80, "CSoundEventFinishedOutput size");

extern ISoundEventAudioSystem* g_pSoundEventEngine;   // src: server.dll:0x1254430
extern ISoundEventAudioSystem* g_pSoundEventTracker;  // src: server.dll:0x1254440

void Server_BaseEntityOnSave(CBaseEntity* pEntity);                         // src: server.dll:0x7dcf30

// ---- CSoundEventEntity (schema server.dll.json: sizeof 0x4f0, 13 fields, base CBaseEntity 0x440) ----
class CSoundEventEntity : public CBaseEntity {
public:
    CSoundEventEntity(); // server.dll:0x95ac70 (schema class ops 0x95cc80)
    ~CSoundEventEntity() override;
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // guess: name (inlined into op 0 of the class ops)
    int Save(class ISaveFull& save); // server.dll:0x95a210
    void OnSave();                        // server.dll:0x95b0c0 (177 B)
    bool HasOpvar(CUtlStringToken token);                         // src: server.dll:0x435d70
    float GetOpvarFloat(CUtlStringToken token, float flDefault);  // src: server.dll:0x436310
    void InputPauseSound(struct inputdata_t& inputdata); // server.dll:0x95b350 (246 B, data description 0x95a5b0)
    void RefreshOpvarMap();                                       // src: server.dll:0x95c0d0 (419 B, 9 chunks)

    bool m_bStartOnSpawn;                       // +0x440
    bool m_bToLocalPlayer;                      // +0x441
    bool m_bStopOnNew;                          // +0x442
    bool m_bSaveRestore;                        // +0x443
    bool m_bSavedIsPlaying;                     // +0x444
    float m_flSavedElapsedTime;                 // +0x448
    CUtlSymbolLarge m_iszSoundName;             // +0x450
    CUtlSymbolLarge m_iszSourceEntityName;      // +0x458
    CUtlSymbolLarge m_iszAttachmentName;        // +0x460
    CEntityOutput m_onGUIDChanged;              // +0x468
    CSoundEventFinishedOutput m_onSoundFinished;// +0x490
    uint32_t m_nGUID;                           // +0x4e0
    uint32_t m_nGUIDTail;                       // +0x4e4
    CBaseHandle m_hSource;                      // +0x4e8
    uint32_t m_nSourceTail;                     // +0x4ec
};
static_assert(offsetof(CSoundEventEntity, m_bSaveRestore) == 0x443, "m_bSaveRestore");
static_assert(offsetof(CSoundEventEntity, m_bSavedIsPlaying) == 0x444, "m_bSavedIsPlaying");
static_assert(offsetof(CSoundEventEntity, m_flSavedElapsedTime) == 0x448, "m_flSavedElapsedTime");
static_assert(offsetof(CSoundEventEntity, m_nGUID) == 0x4e0, "m_nGUID");
static_assert(sizeof(CSoundEventEntity) == 0x4f0, "CSoundEventEntity size");
