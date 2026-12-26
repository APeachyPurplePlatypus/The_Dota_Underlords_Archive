// src: RTTI .?AVCRestore@@ (IRestore vtable server.dll:0xef31c0, client.dll:0xe514c8, slot 45);
//      Source SDK saverestore.cpp CRestore::ReadEHandle, CSaveRestore EntityFromIndex, saverestoretypes.h entitytable_t
#include "include/w174_dac_entity_lookup.h"
#include "source2/entity2saverestore.h"
#include "source2/entity_spawner.h" // GetEntityRefEHandle

// src: Source SDK saverestoretypes.h (the first five members); stride server.dll:0x73facd
struct entitytable_t {
    int id;                      // +0x00
    int edictindex;              // +0x04
    int saveentityindex;         // +0x08
    int restoreentityindex;      // +0x0c
    CHandle<CBaseEntity> hEnt;   // +0x10
    uint8_t m_Description[0xa4]; // +0x14 // RULE-EXCEPTION: filler-member, location, names and landmark data not read here
};
static_assert(offsetof(entitytable_t, hEnt) == 0x10, "entitytable_t::hEnt offset");
static_assert(sizeof(entitytable_t) == 0xb8, "entitytable_t size");
static_assert(offsetof(CGameSaveRestoreInfo, m_nCurrentEntityIndex) == 0x330, "entity table count offset");
static_assert(offsetof(CGameSaveRestoreInfo, m_pCurrentEntity) == 0x338, "entity table offset");

// Source SDK CGameSaveRestoreInfo::NumEntities / GetEntityInfo. The shared struct names the two entity table members
// m_nCurrentEntityIndex and m_pCurrentEntity; the loop at server.dll:0x73fab1 uses them as count and array.
inline int NumEntities(const CGameSaveRestoreInfo* pGameInfo) { return pGameInfo->m_nCurrentEntityIndex; }
inline entitytable_t* GetEntityInfo(const CGameSaveRestoreInfo* pGameInfo, int i) {
    return static_cast<entitytable_t*>(pGameInfo->m_pCurrentEntity) + i;
}

// Base part of CRestore (0x40 bytes, IRestore follows), same shape as the base part of CSave.
class CSaveRestoreBuffer { // guess: name
public:
    virtual ~CSaveRestoreBuffer();

    CBaseEntity* EntityFromIndex(int entityIndex) const {
        if (!m_pGameInfo || entityIndex < 0) {
            return nullptr;
        }
        for (int i = 0; i < NumEntities(m_pGameInfo); i++) {
            entitytable_t* pTable = GetEntityInfo(m_pGameInfo, i);
            if (pTable->id == entityIndex) {
                return EntityFromHandle(pTable->hEnt);
            }
        }
        return nullptr;
    }

    void* m_pOwner;                    // +0x08
    void* m_pSaveData;                 // +0x10
    CGameSaveRestoreInfo* m_pGameInfo; // +0x18 Source SDK name
    void* m_pBlockHeader;              // +0x20
    void* m_pEntityTable;              // +0x28
    void* m_pCurrentField;             // +0x30
    void* m_pGameSaveRestoreBlockSet;  // +0x38
};
static_assert(sizeof(CSaveRestoreBuffer) == 0x40, "CSaveRestoreBuffer size");

class IRestore {
public:
    virtual void VSlot0() = 0; virtual void VSlot1() = 0; virtual void VSlot2() = 0; virtual void VSlot3() = 0;
    virtual void VSlot4() = 0; virtual void VSlot5() = 0; virtual void VSlot6() = 0; virtual void VSlot7() = 0;
    virtual void VSlot8() = 0; virtual void VSlot9() = 0; virtual void VSlot10() = 0; virtual void VSlot11() = 0;
    virtual void VSlot12() = 0; virtual void VSlot13() = 0; virtual void VSlot14() = 0; virtual void VSlot15() = 0;
    virtual int ReadInt(int* pValue, int count, int nBytesAvailable) = 0; // slot 16 (+0x80)
    virtual void VSlot17() = 0; virtual void VSlot18() = 0; virtual void VSlot19() = 0; virtual void VSlot20() = 0;
    virtual void VSlot21() = 0; virtual void VSlot22() = 0; virtual void VSlot23() = 0; virtual void VSlot24() = 0;
    virtual void VSlot25() = 0; virtual void VSlot26() = 0; virtual void VSlot27() = 0; virtual void VSlot28() = 0;
    virtual void VSlot29() = 0; virtual void VSlot30() = 0; virtual void VSlot31() = 0; virtual void VSlot32() = 0;
    virtual void VSlot33() = 0; virtual void VSlot34() = 0; virtual void VSlot35() = 0; virtual void VSlot36() = 0;
    virtual void VSlot37() = 0; virtual void VSlot38() = 0; virtual void VSlot39() = 0; virtual void VSlot40() = 0;
    virtual void VSlot41() = 0; virtual void VSlot42() = 0; virtual void VSlot43() = 0; virtual void VSlot44() = 0;
    virtual int ReadEHandle(const void* pFieldName, CHandle<CBaseEntity>* pEHandle, int count, int nBytesAvailable) = 0; // slot 45, guess: the unused first parameter
};

class CRestore : public CSaveRestoreBuffer, public IRestore {
public:
    virtual int ReadEHandle(const void* pFieldName, CHandle<CBaseEntity>* pEHandle, int count, int nBytesAvailable) override;
};

// Public SDK CHandle<T>::Set.
inline void SetHandle(CHandle<CBaseEntity>& hEntity, const CBaseEntity* pEntity) {
    if (pEntity) {
        hEntity.m_Index = GetEntityRefEHandle(pEntity).m_Index;
    } else {
        hEntity.m_Index = CBaseHandle::INVALID_EHANDLE_INDEX;
    }
}

int CRestore::ReadEHandle(const void* pFieldName, CHandle<CBaseEntity>* pEHandle, int count, int nBytesAvailable) {
    const int MAX_ENTITY_ARRAY = 1024;
    int entityArray[MAX_ENTITY_ARRAY];

    int nRead = ReadInt(entityArray, count, nBytesAvailable);
    for (int i = 0; i < nRead; i++) {
        SetHandle(pEHandle[i], EntityFromIndex(entityArray[i]));
    }

    if (nRead < count) {
        memset(&pEHandle[nRead], 0xFF, (count - nRead) * sizeof(pEHandle[0]));
    }
    return nRead;
}
