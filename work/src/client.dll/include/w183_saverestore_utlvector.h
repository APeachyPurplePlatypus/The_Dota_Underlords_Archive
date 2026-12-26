#pragma once
// src: public/saverestore_utlvector.h + public/saverestore.h (Source save/restore ops for CUtlVector
//      members, DEFINE_UTLVECTOR), checked against client.dll's data-description initializers that build
//      the ops object in place (first one: client.dll 0x03b0f0, globalentitydatabase_t::m_list).
// Own header (worker w183): copy of w171_saverestore_utlvector.h on top of w183_saverestore_ops.h.
//
// Evidence: the initializer constructs a function-local static under its own thread-safe guard by storing
// one vtable pointer, `CUtlVectorDataOps<CUtlVector<globalentity_t, CUtlMemory<globalentity_t, int>>, 10>`
// (RTTI, bases CDefSaveRestoreOps and ISaveRestoreOps), and stores its address at typedescription_t +0x28.
// The ops classes carry no data members and no destructor (no atexit registration in the shipped code).
// ISaveRestoreOps / CDefSaveRestoreOps: w183_saverestore_ops.h.

#include "w183_saverestore_ops.h"
#include "../../../include/source2/tier1/utlvector.h"

// src: RTTI CUtlVectorDataOps<UTLVECTOR, FIELD_TYPE> (bodies live in the save/restore code, not needed here)
// The constructor is user-provided: the shipped function-local static is constructed at run time under its
// guard, while the CDefSaveRestoreOps-derived globals with implicit constructors (CUtlSymbolDataOps,
// CEntityComponentDataOps<...>) are constant-initialized in client.dll's data.
template <class UTLVECTOR, int FIELD_TYPE>
class CUtlVectorDataOps : public CDefSaveRestoreOps {
public:
    CUtlVectorDataOps() {}
    void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) override;
    void Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore) override;
    bool IsEmpty(const SaveRestoreFieldInfo_t& fieldInfo) override;
    void MakeEmpty(const SaveRestoreFieldInfo_t& fieldInfo) override;
};

// src: public/saverestore_utlvector.h (Source 1 spelling of the DEFINE_UTLVECTOR helper)
template <int FIELD_TYPE>
class CUtlVectorDataopsInstantiator {
public:
    template <class UTLVECTOR>
    static ISaveRestoreOps* GetDataOps(UTLVECTOR*) {
        static CUtlVectorDataOps<UTLVECTOR, FIELD_TYPE> ops;
        return &ops;
    }
};

#define UTLVECTOR_DATAOPS(fieldtype, vectortype) \
    CUtlVectorDataopsInstantiator<fieldtype>::GetDataOps(static_cast<vectortype*>(nullptr))
