#pragma once
// src: public/saverestore.h (Source save/restore ops interface), checked against the ops objects that
//      data-description tables point at (RTTI: ISaveRestoreOps <- CDefSaveRestoreOps <- ...).
// Own header (worker w197): server.dll copy of client.dll/include/w183_saverestore_ops.h (no datadesc header; include
// w183_datadesc.h or w183_datadesc_enum.h first; nothing here needs typedescription_t).
//
// The CDefSaveRestoreOps-derived ops that the tables reference by address (CEntityComponentDataOps<T>,
// CProtobufSaveRestoreOps<T>, RTTI) are constant-initialized objects in the module's data (vtable pointer in
// the image, no guard), yet the tables store their address at run time when it is the first such member
// (client.dll 0x0246b0 C_LightEntity, 0x843f10 CDecalInfo; server.dll 0x053f60 CLightEntity): the address comes from an inline accessor that
// returns a function-local static, as the Source 1 CUtlVectorDataopsInstantiator does.
// The vtables have five slots, as the Source 1 ISaveRestoreOps interface below; the Source 2 slot order of the
// overrides is not verified (no override is called by the tables).


struct SaveRestoreFieldInfo_t;
class ISave;
class IRestore;

// src: RTTI ISaveRestoreOps
class ISaveRestoreOps {
public:
    virtual void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) = 0;
    virtual void Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore) = 0;
    virtual bool IsEmpty(const SaveRestoreFieldInfo_t& fieldInfo) = 0;
    virtual void MakeEmpty(const SaveRestoreFieldInfo_t& fieldInfo) = 0;
    virtual bool Parse(const SaveRestoreFieldInfo_t& fieldInfo, const char* szValue) = 0;
};

// src: RTTI CDefSaveRestoreOps
class CDefSaveRestoreOps : public ISaveRestoreOps {
public:
    void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) override {}
    void Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore) override {}
    bool IsEmpty(const SaveRestoreFieldInfo_t& fieldInfo) override { return false; }
    void MakeEmpty(const SaveRestoreFieldInfo_t& fieldInfo) override {}
    bool Parse(const SaveRestoreFieldInfo_t& fieldInfo, const char* szValue) override { return false; }
};

// src: RTTI CEntityComponentDataOps<T> (bodies live in the entity component code, not needed here)
template <class T>
class CEntityComponentDataOps : public CDefSaveRestoreOps {
public:
    void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) override;
    void Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore) override;
};

// guess: accessor and static names
template <class T>
ISaveRestoreOps* GetEntityComponentDataOps() {
    static CEntityComponentDataOps<T> s_ops;
    return &s_ops;
}

// src: RTTI CProtobufSaveRestoreOps<T> (bodies live in the save/restore code, not needed here)
template <class T>
class CProtobufSaveRestoreOps : public CDefSaveRestoreOps {
public:
    void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) override;
    void Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore) override;
};

// guess: accessor and static names
template <class T>
ISaveRestoreOps* GetProtobufSaveRestoreOps() {
    static CProtobufSaveRestoreOps<T> s_ops;
    return &s_ops;
}
