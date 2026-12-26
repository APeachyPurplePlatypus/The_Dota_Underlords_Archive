#pragma once
// Saving and restoring the key values of an entity, and the log of them that both write; shared code of server.dll and client.dll.
// The including source provides GetEntityKeyValue and g_NullEntityKeyValue of its module.
// src: RTTI .?AVCEntityKeyValuesSaveRestoreOps@@, str "entitykv", "%sclassname='%s'\n", "DynamicAtr:%s"
#include <string.h>

#include "source2/entity_spawner.h"
#include "source2/interfaces/istringtokensystem.h"
#include "source2/tier1/utlbuffer.h"
#include "source2/tier1/utlstring.h"
#include "source2/variant.h"

extern "C" __declspec(dllimport) int LoggingSystem_GetChannelVerbosity(int nChannelID);

extern int LOG_SAVE_RESTORE;                                        // src: client.dll:0x11617e8

struct SaveRestoreFieldInfo_t { // public Source SDK isaverestore.h; only the first member is read here
    CEntityKeyValues* m_pField;
};

// src: public Source SDK isaverestore.h SaveRestoreRecordHeader_t; both members are written by slot 11 (client.dll:0x6fcdcb, 0x6fcdd7)
struct SaveRestoreRecordHeader_t {
    uint16_t size;   // +0x00
    uint16_t symbol; // +0x02
};

// guess: names of the methods without another source; the two interfaces with only the slots that this class uses
class ISave {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual void WriteData(const char* pszName, int nSize, const void* pData); // slot 26 (+0xd0): client.dll:0x6f3c2f
};

class IRestore {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void ReadHeader(SaveRestoreRecordHeader_t* pHeader); // slot 11 (+0x58): client.dll:0x6fcdb0, public SDK name
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void ReadData(const char* pszName, void* pData, int nSize, int nBytesAvailable); // slot 41 (+0x148): client.dll:0x6f3ced
};

// src: RTTI ISaveRestoreOps, CDefSaveRestoreOps; public Source SDK saverestore.h. As in w171_saverestore_ops.h, which cannot stand
// beside entity_common.h (both define CEntityInstance).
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
    void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) override {}
    void Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore) override {}
    bool IsEmpty(const SaveRestoreFieldInfo_t& fieldInfo) override { return false; }
    void MakeEmpty(const SaveRestoreFieldInfo_t& fieldInfo) override {}
    bool Parse(const SaveRestoreFieldInfo_t& fieldInfo, const char* szValue) override { return false; }
};

class CEntityKeyValuesSaveRestoreOps : public CDefSaveRestoreOps { // vtable client.dll:0xe51f00, five slots
public:
    void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) override;
    void Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore) override;
    bool IsEmpty(const SaveRestoreFieldInfo_t& fieldInfo) override;   // client.dll:0x6f3d90, server.dll:0x732110
    void MakeEmpty(const SaveRestoreFieldInfo_t& fieldInfo) override; // client.dll:0x6f3d80, server.dll:0x732100
};

CEntityKeyValuesSaveRestoreOps g_EntityKeyValuesSaveRestoreOps; // src: client.dll:0x10817d0 guess: name

// guess: names of the readers below, one per value that the log prints
static const uint32_t KEY_CLASSNAME = 0xc61b1c62;

static inline const char* StringOf(const CEntityKeyValues::KeyValueInfo_t& value) {
    return value.m_nType == FIELD_CSTRING ? static_cast<const char*>(value.m_pValue) : "";
}

// src: public Source 2 SDK entity2/entitykeyvalues.h (CEntityKeyValues::Iterator); guess: member names. Every read tests the index.
class EntityKeyValuesIterator {
public:
    explicit EntityKeyValuesIterator(CEntityKeyValues* pKeyValues) : m_pKeyValues(pKeyValues), m_nIndex(0) {}

    bool IsValid() const { return m_nIndex < m_pKeyValues->m_Keys.Count(); }
    void Advance() { ++m_nIndex; }

    const CEntityKeyValues::KeyValueInfo_t& GetValue() const { return IsValid() ? m_pKeyValues->m_Values[m_nIndex] : g_NullEntityKeyValue; }
    bool HasName() const { return IsValid() ? m_pKeyValues->m_Values[m_nIndex].m_pszKeyName != nullptr : false; }
    const char* GetName() const { return IsValid() ? m_pKeyValues->m_Values[m_nIndex].m_pszKeyName : "<none>"; }
    uint32_t GetKey() const { return IsValid() ? m_pKeyValues->m_Keys[m_nIndex] : 0; }

private:
    CEntityKeyValues* m_pKeyValues;
    int m_nIndex;
};

// client.dll:0x6f3da0, server.dll:0x732120 (881 B). NOT MATCHING YET, no row: one swapped pair, shipped clears strKey before it loads
// the number of keys for HasName, ours after. It is the real callee of Save and Restore; its first argument is dead after the link.
// guess: names. Both callers pass an empty prefix; the link folds it into the body and drops the argument.
void LogKeyValues(const char* pszPrefix, CEntityKeyValues* pKeyValues) {
    CUtlString strClassname(StringOf(GetEntityKeyValue(pKeyValues, KEY_CLASSNAME)));
    if (LoggingSystem_IsChannelEnabled(LOG_SAVE_RESTORE, LS_WARNING))
        LoggingSystem_Log(LOG_SAVE_RESTORE, LS_WARNING, "%sclassname='%s'\n", pszPrefix, strClassname.Get());
    if (LoggingSystem_IsChannelEnabled(LOG_SAVE_RESTORE, LS_WARNING))
        LoggingSystem_Log(LOG_SAVE_RESTORE, LS_WARNING, "%s{\n", pszPrefix);
    for (EntityKeyValuesIterator it(pKeyValues); it.IsValid(); it.Advance()) {
        char szValue[2048];
        reinterpret_cast<const CVariantBase<>&>(it.GetValue()).ToString(szValue, sizeof(szValue));
        CUtlString strKey;
        if (it.HasName()) {
            strKey.Format("DynamicAtr:%s", it.GetName());
        } else {
            CUtlStringToken key{ it.GetKey() };
            strKey = g_pStringTokenSystem->FindStringForToken(key);
            if (strKey.Length() == 0)
                strKey.Format("(0x%08X)'??'", key.m_nHashCode);
        }
        if (LoggingSystem_IsChannelEnabled(LOG_SAVE_RESTORE, LS_WARNING))
            LoggingSystem_Log(LOG_SAVE_RESTORE, LS_WARNING, "%s\t%32.32s = \"%s\"\n", pszPrefix, strKey.Get(), szValue);
    }
    if (LoggingSystem_IsChannelEnabled(LOG_SAVE_RESTORE, LS_WARNING))
        LoggingSystem_Log(LOG_SAVE_RESTORE, LS_WARNING, "%s}\n", pszPrefix);
}

static const int VERBOSITY_KEY_VALUES = 4; // guess: name

// client.dll:0x6f3bd0, server.dll:0x731f50 (148 B)
void CEntityKeyValuesSaveRestoreOps::Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) {
    CEntityKeyValues* pKeyValues = fieldInfo.m_pField;
    if (LoggingSystem_GetChannelVerbosity(LOG_SAVE_RESTORE) >= VERBOSITY_KEY_VALUES)
        LogKeyValues("", pKeyValues);
    CUtlBuffer buf;
    pKeyValues->Serialize(buf);
    pSave->WriteData("entitykv", buf.TellPut(), buf.Base());
}

// client.dll:0x6f3c70, server.dll:0x731ff0 (263 B)
void CEntityKeyValuesSaveRestoreOps::Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore) {
    CEntityKeyValues* pKeyValues = fieldInfo.m_pField;
    CUtlBuffer buf;
    SaveRestoreRecordHeader_t header;
    pRestore->ReadHeader(&header);
    buf.CheckPut(header.size);
    buf.SeekPut(CUtlBuffer::SEEK_HEAD, header.size);
    pRestore->ReadData("entitykv", buf.Base(), header.size, header.size);
    {
        CEntityKeyValuesArenaScope arenaScope(pKeyValues);
        pKeyValues->Unserialize(buf);
    }
    if (LoggingSystem_GetChannelVerbosity(LOG_SAVE_RESTORE) >= VERBOSITY_KEY_VALUES)
        LogKeyValues("", pKeyValues);
}
