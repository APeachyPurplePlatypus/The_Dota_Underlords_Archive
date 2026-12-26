// src: RTTI .?AVCSave@@ (ISave vtable server.dll:0xef3760 slot 67, client.dll:0xe51780 slot 67);
//      str "WriteEHandle to slot %d for entity %d:%s\n"; Source SDK saverestore.cpp CSave::WriteEHandle
#include "include/w174_dac_entity_lookup.h"
#include "source2/entity_spawner.h" // GetEntityRefEHandle

extern int g_nSaveRestoreChannel; // src: str "SaveRestore" (server.dll:0x1289198, registered logging channel)

class CGameSaveRestoreInfo {
public:
    int GetEntityIndex(const CBaseEntity* pEntity) const; // src: Source SDK name; server.dll:0xa57600
};

// Base part of CSave (0x40 bytes, ISave follows); full member list in source2/csave_writer.h.
class CSaveRestoreBuffer { // guess: name
public:
    virtual ~CSaveRestoreBuffer();

    void* m_pOwner;                    // +0x08
    void* m_pSaveData;                 // +0x10
    CGameSaveRestoreInfo* m_pGameInfo; // +0x18 Source SDK name
    void* m_pBlockHeader;              // +0x20
    void* m_pEntityTable;              // +0x28
    void* m_pCurrentField;             // +0x30
    void* m_pGameSaveRestoreBlockSet;  // +0x38
};
static_assert(sizeof(CSaveRestoreBuffer) == 0x40, "CSaveRestoreBuffer size");

class ISave {
public:
    virtual void VSlot0() = 0; virtual void VSlot1() = 0; virtual void VSlot2() = 0; virtual void VSlot3() = 0;
    virtual void VSlot4() = 0; virtual void VSlot5() = 0; virtual void VSlot6() = 0; virtual void VSlot7() = 0;
    virtual void VSlot8() = 0; virtual void VSlot9() = 0; virtual void VSlot10() = 0; virtual void VSlot11() = 0;
    virtual void VSlot12() = 0;
    virtual void WriteInt(const int* value, int count) = 0; // slot 13 (+0x68): server.dll:0x737e40
    virtual void VSlot14() = 0; virtual void VSlot15() = 0;
    virtual void VSlot16() = 0; virtual void VSlot17() = 0; virtual void VSlot18() = 0; virtual void VSlot19() = 0;
    virtual void VSlot20() = 0; virtual void VSlot21() = 0; virtual void VSlot22() = 0; virtual void VSlot23() = 0;
    virtual void VSlot24() = 0; virtual void VSlot25() = 0; virtual void VSlot26() = 0; virtual void VSlot27() = 0;
    virtual void VSlot28() = 0; virtual void VSlot29() = 0; virtual void VSlot30() = 0; virtual void VSlot31() = 0;
    virtual void VSlot32() = 0; virtual void VSlot33() = 0; virtual void VSlot34() = 0; virtual void VSlot35() = 0;
    virtual void VSlot36() = 0; virtual void VSlot37() = 0; virtual void VSlot38() = 0; virtual void VSlot39() = 0;
    virtual void VSlot40() = 0; virtual void VSlot41() = 0; virtual void VSlot42() = 0; virtual void VSlot43() = 0;
    virtual void VSlot44() = 0; virtual void VSlot45() = 0; virtual void VSlot46() = 0; virtual void VSlot47() = 0;
    virtual void VSlot48() = 0; virtual void VSlot49() = 0; virtual void VSlot50() = 0; virtual void VSlot51() = 0;
    virtual void VSlot52() = 0; virtual void VSlot53() = 0; virtual void VSlot54() = 0; virtual void VSlot55() = 0;
    virtual void VSlot56() = 0; virtual void VSlot57() = 0; virtual void VSlot58() = 0; virtual void VSlot59() = 0;
    virtual void VSlot60() = 0; virtual void VSlot61() = 0; virtual void VSlot62() = 0; virtual void VSlot63() = 0;
    virtual void VSlot64() = 0; virtual void VSlot65() = 0; virtual void VSlot66() = 0;
    virtual void WriteEHandle(const CHandle<CBaseEntity>* pEHandle, int count) = 0; // slot 67
};

class CSave : public CSaveRestoreBuffer, public ISave {
public:
    virtual void WriteEHandle(const CHandle<CBaseEntity>* pEHandle, int count) override;

    int EntityIndex(const CBaseEntity* pEntity) const { return m_pGameInfo->GetEntityIndex(pEntity); }
};

inline int EntityIndexFromEntity(const CBaseEntity* pEntity) {
    return EntitySystemEntryIndex(GetEntityRefEHandle(pEntity));
}

void CSave::WriteEHandle(const CHandle<CBaseEntity>* pEHandle, int count) {
    const int MAX_ENTITY_ARRAY = 1024;
    int entityArray[MAX_ENTITY_ARRAY];

    for (int i = 0; i < count && i < MAX_ENTITY_ARRAY; i++) {
        CBaseEntity* pEntity = EntityFromHandle(pEHandle[i]);
        entityArray[i] = EntityIndex(pEntity);
        if (pEntity && LoggingSystem_IsChannelEnabled(g_nSaveRestoreChannel, LS_MESSAGE)) {
            LoggingSystem_Log(g_nSaveRestoreChannel, LS_MESSAGE, "WriteEHandle to slot %d for entity %d:%s\n",
                              entityArray[i], EntityIndexFromEntity(pEntity), pEntity->m_pEntity->GetClassname());
        }
    }

    WriteInt(entityArray, count);
}
