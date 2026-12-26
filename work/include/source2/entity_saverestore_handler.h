#pragma once
// src: RTTI (.?AVCEntitySaveRestoreBlockHandler@@ in client.dll & server.dll)
//      str "%s | " @ 0xe4be24, "ETABLE" @ 0xe4be1c
// Canonical Source 2 CEntitySaveRestoreBlockHandler header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

struct CESRUtlString {
    char* m_pString;

    CESRUtlString() : m_pString(nullptr) {}
    ~CESRUtlString() {
        if (m_pString) {
            Purge();
        }
    }

    const char* Get() const { return m_pString ? m_pString : ""; }
    void Set(const char* pszValue); // src: client.dll:0xbf7c40
    void Purge();                   // src: client.dll:0xaf4d00
};
static_assert(sizeof(CESRUtlString) == 0x08, "CESRUtlString size");

class CESRFmtStr {
public:
    virtual void FormatV(); // slot 0 (+0x00) — vtable set by constructor at client.dll:0x090530
    bool m_bQuietTruncation; // +0x08
    char m_szText[256];      // +0x09..+0x109
    int32_t m_nLength;       // +0x10c

    explicit CESRFmtStr(const char* pszFmt, ...); // src: client.dll:0x090530

    const char* Access() const { return m_szText; }
};
static_assert(offsetof(CESRFmtStr, m_szText) == 0x09, "CESRFmtStr::m_szText");
static_assert(offsetof(CESRFmtStr, m_nLength) == 0x10c, "CESRFmtStr::m_nLength");
static_assert(sizeof(CESRFmtStr) == 0x110, "CESRFmtStr size");

struct CESREntityTableEntry {
    uint8_t m_OpaqueData[0xb8]; // +0x00..+0xb8 // RULE-EXCEPTION: filler-member, opaque entitytable_t record (stride 0xb8)
};
static_assert(sizeof(CESREntityTableEntry) == 0xb8, "CESREntityTableEntry size");

struct CESRSaveRestoreData {
    uint8_t m_Opaque00[0x330];       // +0x000..+0x330 // RULE-EXCEPTION: filler-member, opaque CSaveRestoreData prefix before entity table (+0x330)
    int32_t m_nEntityCount;          // +0x330
    CESREntityTableEntry* m_pTable;  // +0x338

    void InitEntities(int32_t nCount); // src: client.dll:0x94b4a0
};
static_assert(offsetof(CESRSaveRestoreData, m_nEntityCount) == 0x330, "CESRSaveRestoreData::m_nEntityCount");
static_assert(offsetof(CESRSaveRestoreData, m_pTable) == 0x338, "CESRSaveRestoreData::m_pTable");

struct CESRDataMap {
    void* m_pFields;      // +0x00 (0x10817d8)
    int32_t m_nNumFields; // +0x08 (0x10817e0)
};
static_assert(offsetof(CESRDataMap, m_nNumFields) == 0x08, "CESRDataMap::m_nNumFields");

class IESRSave {
public:
    virtual void v000(); virtual void v001(); virtual void v002();
    virtual int32_t GetWritePos(); // slot 3 (+0x18) server.dll:0x734fba
    virtual void SetWritePos(int32_t nPos); // slot 4 (+0x20) server.dll:0x7354b0
    virtual void v005();
    virtual void WriteFields(const char* pszName, void* pBaseData, void* pDataMap, void* pFields, int32_t nFieldCount); // slot 6 (+0x30)
    virtual void v007(); virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012();
    virtual void WriteInt(const int32_t* pValue, int32_t nCount); // slot 13 (+0x68)
    virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018();
    virtual void v019(); virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028();
    virtual void v029(); virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033();
    virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038();
    virtual void v039(); virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048();
    virtual void v049(); virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053();
    virtual void v054(); virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058();
    virtual void v059(); virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068();
    virtual void v069(); virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073();
    virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078();
    virtual void v079(); virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
    virtual void v084(); virtual void v085(); virtual void v086();
    virtual CESRSaveRestoreData* GetGameSaveRestoreInfo(); // slot 87 (+0x2b8)
    virtual void v088();
    virtual void SetAsyncInfo(bool bFlag, const char* pszLabel); // slot 89 (+0x2c8)
    virtual void SetPlaceholderMode(bool bPlaceholder); // slot 90 (+0x2d0) guess: name; on while PostSave writes the empty block headers (server.dll:0x735281)
};

class IESRRestore {
public:
    virtual void v000(); virtual void v001();
    virtual int32_t GetReadPos();           // slot 2 (+0x10) server.dll:0x735b74
    virtual void SetReadPos(int32_t nPos); // slot 3 (+0x18) server.dll:0x735cee
    virtual void v004();
    virtual void ReadFields(const char* pszName, void* pBaseData, void* pDataMap, void* pFields, int32_t nFieldCount); // slot 5 (+0x28)
    virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009(); virtual void v010();
    virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void ReadInt(int32_t* pValue, int32_t nCount, int32_t nFlags); // slot 16 (+0x80)
    virtual void v017(); virtual void v018(); virtual void v019(); virtual void v020(); virtual void v021();
    virtual void v022(); virtual void v023(); virtual void v024(); virtual void v025(); virtual void v026();
    virtual void v027(); virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036();
    virtual void v037(); virtual void v038(); virtual void v039(); virtual void v040(); virtual void v041();
    virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046();
    virtual void v047(); virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055(); virtual void v056();
    virtual void v057(); virtual void v058(); virtual void v059(); virtual void v060();
    virtual CESRSaveRestoreData* GetGameSaveRestoreInfo(); // slot 61 (+0x1e8)
    virtual void v062();
    virtual void SetAsyncInfo(bool bFlag, const char* pszLabel); // slot 63 (+0x1f8)
};

extern int32_t g_nESRSaveScopeDepth;                                  // src: client.dll:0x118d62c
extern int32_t g_nESRRestoreScopeDepth;                               // src: client.dll:0x118d630
extern CESRDataMap g_ESREntityTableMap;                               // src: client.dll:0x10817d8

struct CESRSaveScope {
    IESRSave* m_pSave;        // +0x00
    CESRUtlString m_strLabel; // +0x08
    bool m_bActive;           // +0x10

    // bEnabled: false for a block that reports its parts itself (the "Entities" block, server.dll:0x735c03)
    CESRSaveScope(IESRSave* pSave, const char* pszLabel, bool bEnabled = true)
        : m_pSave(pSave), m_strLabel() {
        m_strLabel.Set(pszLabel);
        m_bActive = false;
        if (!bEnabled) {
            m_pSave = nullptr;
        } else if (g_nESRSaveScopeDepth++ == 0) {
            m_pSave->SetAsyncInfo(false, "");
        }
    }

    ~CESRSaveScope() {
        if (m_pSave) {
            if (--g_nESRSaveScopeDepth == 0) {
                m_pSave->SetAsyncInfo(m_bActive, m_strLabel.Get());
            }
            m_pSave = nullptr;
        }
    }
};
static_assert(sizeof(CESRSaveScope) == 0x18, "CESRSaveScope size");

struct CESRRestoreScope {
    IESRRestore* m_pRestore;  // +0x00
    CESRUtlString m_strLabel; // +0x08
    bool m_bActive;           // +0x10

    // bEnabled: false for a block that reports its parts itself (the "Entities" block, server.dll:0x735c03)
    CESRRestoreScope(IESRRestore* pRestore, const char* pszLabel, bool bEnabled = true)
        : m_pRestore(pRestore), m_strLabel() {
        m_strLabel.Set(pszLabel);
        m_bActive = false;
        if (!bEnabled) {
            m_pRestore = nullptr;
        } else if (g_nESRRestoreScopeDepth++ == 0) {
            m_pRestore->SetAsyncInfo(false, "");
        }
    }

    ~CESRRestoreScope() {
        if (m_pRestore) {
            if (--g_nESRRestoreScopeDepth == 0) {
                m_pRestore->SetAsyncInfo(m_bActive, m_strLabel.Get());
            }
            m_pRestore = nullptr;
        }
    }
};
static_assert(sizeof(CESRRestoreScope) == 0x18, "CESRRestoreScope size");

class IEntitySaveRestoreBlockHandler {
public:
    virtual const char* GetBlockName(); // slot 0 (+0x00)
};

class CEntitySaveRestoreBlockHandler : public IEntitySaveRestoreBlockHandler {
public:
    void WriteSaveHeaders(IESRSave* pSave);
    void ReadRestoreHeaders(IESRRestore* pRestore);
};
