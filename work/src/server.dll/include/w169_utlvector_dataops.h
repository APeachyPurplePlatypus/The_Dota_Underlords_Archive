#pragma once
// src: Source SDK public/saverestoretypes.h + utlvector datadesc helpers (ISaveRestoreOps,
//      CDefSaveRestoreOps, CUtlVectorDataOps, CUtlVectorDataopsInstantiator), re-derived from server.dll:
//      the data-description initializers that describe CUtlVector members (e.g. 0x063af0
//      globalentitydatabase_t) initialize a function-local static under its own guard whose vtable's RTTI
//      names it, e.g. CUtlVectorDataOps<CUtlVector<globalentity_t, CUtlMemory<globalentity_t, int>>, 10>,
//      and store its address as the entry's save/restore ops. The vtable has five slots (Source's
//      ISaveRestoreOps: Save, Restore, IsEmpty, MakeEmpty, Parse).
// Own header (worker w169). Only declarations the initializers need; the ops' member bodies are not
// needed to rebuild them and are left undefined here.
// Include after include/w160_datadesc.h or include/w170_datadesc.h (they forward-declare ISaveRestoreOps).

struct SaveRestoreFieldInfo_t;
class ISave;
class IRestore;

class ISaveRestoreOps {
public:
    virtual void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) = 0;
    virtual void Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore) = 0;
    virtual bool IsEmpty(const SaveRestoreFieldInfo_t& fieldInfo) = 0;
    virtual void MakeEmpty(const SaveRestoreFieldInfo_t& fieldInfo) = 0;
    virtual bool Parse(const SaveRestoreFieldInfo_t& fieldInfo, const char* szValue) = 0;
};

class CDefSaveRestoreOps : public ISaveRestoreOps {
public:
    virtual void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) {}
    virtual void Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore) {}
    virtual bool IsEmpty(const SaveRestoreFieldInfo_t& fieldInfo) { return false; }
    virtual void MakeEmpty(const SaveRestoreFieldInfo_t& fieldInfo) {}
    virtual bool Parse(const SaveRestoreFieldInfo_t& fieldInfo, const char* szValue) { return false; }
};

template <class UTLVECTOR, int FIELD_TYPE>
class CUtlVectorDataOps : public CDefSaveRestoreOps {
public:
    CUtlVectorDataOps() {}
    virtual void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave);
    virtual void Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore);
    virtual bool IsEmpty(const SaveRestoreFieldInfo_t& fieldInfo);
    virtual void MakeEmpty(const SaveRestoreFieldInfo_t& fieldInfo);
};

template <int FIELD_TYPE>
class CUtlVectorDataopsInstantiator {
public:
    template <class UTLVECTOR>
    static ISaveRestoreOps* GetDataOps(UTLVECTOR*) {
        static CUtlVectorDataOps<UTLVECTOR, FIELD_TYPE> ops;
        return &ops;
    }
};

// Container templates named by the ops' RTTI (declared only; the initializers use pointer types).
template <class T, class I> class CUtlMemory;
template <class T, class A> class CUtlVector;
template <class T> class CHandle;
// guess: the meaning of the third parameter is unknown (-1 in every shipped instantiation).
template <class T, class Changer, int nUnknown> class CNetworkUtlVectorBase;
