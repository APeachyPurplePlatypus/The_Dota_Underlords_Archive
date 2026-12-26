// src: RTTI .?AVCThinkContextsSaveDataOps@@ : CDefSaveRestoreOps, slots 0 and 1; public Source SDK game/server/baseentity.cpp
// server.dll:0x7d1fd0 (340 B) Save, 0x7d2130 (355 B) Restore
#include "source2/server_entities.h"
#include "source2/entity_thinkfunc.h"
#include "include/w169_utlvector_dataops.h"

struct datamap_t;
struct typedescription_t;

struct SaveRestoreFieldInfo_t { // public SDK
    void* pField;
    void* pOwner;
    typedescription_t* pTypeDesc;
};

struct SaveRestoreRecordHeader_t { // public SDK
    unsigned short size;
    unsigned short symbol;
};

// src: public Source SDK saverestoretypes.h; only the slots called here have a name
class ISave {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0;
    virtual void StartBlock() = 0; // slot 7 (+0x38)
    virtual void Slot08() = 0;
    virtual void EndBlock() = 0; // slot 9 (+0x48)
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
    virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot20() = 0;
    virtual void WriteBool(const bool* value, int count = 1) = 0; // slot 21 (+0xa8)
    virtual void Slot22() = 0; virtual void Slot23() = 0; virtual void Slot24() = 0; virtual void Slot25() = 0;
    virtual void Slot26() = 0; virtual void Slot27() = 0; virtual void Slot28() = 0; virtual void Slot29() = 0;
    virtual void Slot30() = 0; virtual void Slot31() = 0; virtual void Slot32() = 0; virtual void Slot33() = 0;
    virtual void Slot34() = 0; virtual void Slot35() = 0; virtual void Slot36() = 0; virtual void Slot37() = 0;
    virtual void Slot38() = 0; virtual void Slot39() = 0; virtual void Slot40() = 0; virtual void Slot41() = 0;
    virtual void Slot42() = 0; virtual void Slot43() = 0; virtual void Slot44() = 0; virtual void Slot45() = 0;
    virtual void Slot46() = 0; virtual void Slot47() = 0; virtual void Slot48() = 0; virtual void Slot49() = 0;
    virtual void Slot50() = 0; virtual void Slot51() = 0; virtual void Slot52() = 0; virtual void Slot53() = 0;
    virtual void Slot54() = 0; virtual void Slot55() = 0; virtual void Slot56() = 0; virtual void Slot57() = 0;
    virtual void Slot58() = 0; virtual void Slot59() = 0; virtual void Slot60() = 0; virtual void Slot61() = 0;
    virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void WriteFunction(datamap_t* pMap, const char* pname, void* const* value, int count = 1) = 0; // slot 64 (+0x200)
};

class IRestore {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0;
    virtual void StartBlock() = 0; // slot 7 (+0x38)
    virtual void Slot08() = 0; virtual void Slot09() = 0;
    virtual void EndBlock() = 0;                                   // slot 10 (+0x50)
    virtual void ReadHeader(SaveRestoreRecordHeader_t* pheader) = 0; // slot 11 (+0x58)
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0;
    virtual int ReadFunction(datamap_t* pMap, void** pValue, int count, int nBytesAvailable) = 0; // slot 34 (+0x110)
    virtual void Slot35() = 0; virtual void Slot36() = 0; virtual void Slot37() = 0;
    virtual int ReadBool(bool* pValue, int count = 1, int nBytesAvailable = 0) = 0; // slot 38 (+0x130)
};

enum { FIELD_EMBEDDED = 10 }; // public SDK

// public SDK saverestore_utlvector.h
template <int FIELD_TYPE, class T>
inline void SaveUtlVector(ISave* pSave, CUtlVector<T>* pUtlVector) {
    ISaveRestoreOps* pOps = CUtlVectorDataopsInstantiator<FIELD_TYPE>::GetDataOps(pUtlVector);
    SaveRestoreFieldInfo_t fieldInfo = { pUtlVector, nullptr, nullptr };
    pOps->Save(fieldInfo, pSave);
}

template <int FIELD_TYPE, class T>
inline void RestoreUtlVector(IRestore* pRestore, CUtlVector<T>* pUtlVector) {
    ISaveRestoreOps* pOps = CUtlVectorDataopsInstantiator<FIELD_TYPE>::GetDataOps(pUtlVector);
    SaveRestoreFieldInfo_t fieldInfo = { pUtlVector, nullptr, nullptr };
    pOps->Restore(fieldInfo, pRestore);
}

class CThinkContextsSaveDataOps : public CDefSaveRestoreOps {
public:
    void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) override;
    void Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore) override;
};

// server.dll:0x7d1fd0
void CThinkContextsSaveDataOps::Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) {
    // Write out the vector
    CUtlVector<thinkfunc_t>* pUtlVector = static_cast<CUtlVector<thinkfunc_t>*>(fieldInfo.pField);
    SaveUtlVector<FIELD_EMBEDDED>(pSave, pUtlVector);

    // Get our owner
    CBaseEntity* pOwner = static_cast<CBaseEntity*>(fieldInfo.pOwner);

    pSave->StartBlock();

    // Now write out all the functions
    for (int i = 0; i < pUtlVector->Count(); i++) {
        thinkfunc_t* thinkfunc = &pUtlVector->Element(i);
        bool bHasFunc = (thinkfunc->m_pfnThink != nullptr);
        pSave->WriteBool(&bHasFunc, 1);
        if (bHasFunc)
            pSave->WriteFunction(static_cast<datamap_t*>(pOwner->GetDataDescMap()), "m_think", &thinkfunc->m_pfnThink, 1);
    }

    pSave->EndBlock();
}

// server.dll:0x7d2130
void CThinkContextsSaveDataOps::Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore) {
    // Read in the vector
    CUtlVector<thinkfunc_t>* pUtlVector = static_cast<CUtlVector<thinkfunc_t>*>(fieldInfo.pField);
    RestoreUtlVector<FIELD_EMBEDDED>(pRestore, pUtlVector);

    // Get our owner
    CBaseEntity* pOwner = static_cast<CBaseEntity*>(fieldInfo.pOwner);

    pRestore->StartBlock();

    // Now read in all the functions
    for (int i = 0; i < pUtlVector->Count(); i++) {
        bool bHasFunc;
        pRestore->ReadBool(&bHasFunc, 1);
        thinkfunc_t* thinkfunc = &pUtlVector->Element(i);
        if (bHasFunc) {
            SaveRestoreRecordHeader_t header;
            pRestore->ReadHeader(&header);
            pRestore->ReadFunction(static_cast<datamap_t*>(pOwner->GetDataDescMap()), &thinkfunc->m_pfnThink, 1, header.size);
        }
    }

    pRestore->EndBlock();
}
