#pragma once
// src: RTTI (.?AVCFakeSpawnGroup@@ in client.dll:0x2c7900, 0x2c7a50, 0x2c7b20;
//      str "main lump" @ 0xd7df98, "<none>" @ 0xd78e38, "CL" @ 0xd6d9f4,
//      "%s:  [%d:%s/%s/%s]" @ 0xd7e1c0, "%s:  [%d:%s]" @ 0xd7e1d8)
// Canonical Source 2 CFakeSpawnGroup header (client.dll).

#include <stddef.h>
#include <stdint.h>

struct SpawnGroupMatrix3x4_t {
    void SetToIdentity(); // src: client.dll:0xadc700
    float m[12];
};
static_assert(sizeof(SpawnGroupMatrix3x4_t) == 0x30, "SpawnGroupMatrix3x4_t size");

class CSpawnGroupString {
public:
    char* m_pString; // +0x00

    CSpawnGroupString() : m_pString(nullptr) {}
    ~CSpawnGroupString() {
        if (m_pString) {
            Purge();
        }
    }

    CSpawnGroupString& operator=(const CSpawnGroupString& rhs); // src: client.dll:0xbf6490
    CSpawnGroupString& operator=(const char* pszValue);         // src: client.dll:0xbf6550
    const char* Get() const { return m_pString ? m_pString : ""; }
    void Format(const char* pszFormat, ...);                    // src: client.dll:0xbf6df0
    void Purge();                                               // src: client.dll:0xaf4d00
};
static_assert(sizeof(CSpawnGroupString) == 0x08, "CSpawnGroupString size");

class ISpawnGroupEntityFilter; // guess: name; the result of slot 9, asked for a count and a list at client.dll:0x2c8693

class ISpawnGroupResource {
public:
    virtual void AddRef(); // slot 0: client.dll:0x2c7d10
    virtual void Release(); // slot 1 (+0x08)
};

struct CSpawnGroupDesc {
    CSpawnGroupDesc() { m_Transform.SetToIdentity(); } // expanded in client.dll:0x673a00

    SpawnGroupMatrix3x4_t m_Transform; // +0x00..+0x30
    const char* m_pszName30 = nullptr; // +0x30
    const char* m_pszName38 = nullptr; // +0x38
    const char* m_pszName40 = nullptr; // +0x40
    const char* m_pszName48 = nullptr; // +0x48
    const char* m_pszName50 = nullptr; // +0x50 "DAC Units" in client.dll:0x673a00
    const char* m_pszName58 = nullptr; // +0x58
    const char* m_pszName60 = nullptr; // +0x60
    const char* m_pszName68 = nullptr; // +0x68
    uint32_t m_nFlags70 = 0;           // +0x70
    uint32_t m_nFlags74 = 0;           // +0x74
    int32_t m_nFlags78 = -2;           // +0x78
    int32_t m_nFlags7C = -1;           // +0x7c
    float m_flField80 = 0.0f;          // +0x80
    CSpawnGroupString m_strWorldName;  // +0x88
    bool m_bFlag90 = false;            // +0x90
    bool m_bFlag91 = false;            // +0x91
    bool m_bFlag92 = false;            // +0x92
    bool m_bFlag93 = true;             // +0x93
    bool m_bFlag94 = false;            // +0x94
    bool m_bFlag95 = false;            // +0x95
    bool m_bFlag96 = false;            // +0x96
    bool m_bFlag97 = true;             // +0x97
    bool m_bFlag98 = false;            // +0x98
};
static_assert(offsetof(CSpawnGroupDesc, m_strWorldName) == 0x88, "CSpawnGroupDesc::m_strWorldName");
static_assert(offsetof(CSpawnGroupDesc, m_bFlag98) == 0x98, "CSpawnGroupDesc::m_bFlag98");
static_assert(sizeof(CSpawnGroupDesc) == 0xa0, "CSpawnGroupDesc size");

// src: RTTI .?AVISpawnGroup@@, the only base of CFakeSpawnGroup; the slots from the vtable client.dll:0xd78d48.
//      guess: the method names; a slot without a name is not called by the functions studied
class ISpawnGroup {
public:
    virtual const char* GetWorldName() const = 0;                       // slot 0 (+0x00)
    virtual const char* GetLumpName() const = 0;                        // slot 1 (+0x08)
    virtual const char* GetMapName() const = 0;                         // slot 2 (+0x10)
    virtual int32_t GetHandle() const = 0;                              // slot 3 (+0x18)
    virtual void v04() = 0; virtual void v05() = 0;
    virtual int32_t VFunc_6() const = 0;                                // slot 6 (+0x30)
    virtual int32_t VFunc_7() const = 0;                                // slot 7 (+0x38)
    virtual int32_t VFunc_8() const = 0;                                // slot 8 (+0x40)
    virtual ISpawnGroupEntityFilter* VFunc_9() const = 0;               // slot 9 (+0x48)
    virtual void v10() = 0;
    virtual ISpawnGroupResource* GetResource() const = 0;               // slot 11 (+0x58)
    virtual CSpawnGroupString GetDescription() const = 0;               // slot 12 (+0x60)
    virtual int32_t VFunc_13() const = 0;                               // slot 13 (+0x68)
    virtual void SetEntitiesSpawned(bool bSpawned) = 0;                 // slot 14 (+0x70): client.dll:0x2c8bf9; guess: name
    virtual int32_t VFunc_15() const = 0;                               // slot 15 (+0x78)
    virtual void v16() = 0;
    virtual uint32_t VFunc_17() const = 0;                              // slot 17 (+0x88)
    virtual void v18() = 0;
    virtual void CopySpawnGroupDesc(CSpawnGroupDesc* pOut) const = 0;   // slot 19 (+0x98)
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0;
    virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0;
    virtual ~ISpawnGroup() = default;                                   // slot 29 (+0xe8)
};

class CFakeSpawnGroup : public ISpawnGroup { // RULE-EXCEPTION: standin-class, Valve RTTI .?AVCFakeSpawnGroup@@
public:
    CFakeSpawnGroup() : m_pResource(nullptr) {} // expanded in client.dll:0x2c7bc0

    const char* GetWorldName() const override;                       // client.dll:0x7bce0
    const char* GetLumpName() const override;                        // client.dll:0x2c7860
    const char* GetMapName() const override;                         // client.dll:0x2c7880
    int32_t GetHandle() const override;                              // client.dll:0x2c78a0
    void v04() override; void v05() override;
    int32_t VFunc_6() const override; int32_t VFunc_7() const override; int32_t VFunc_8() const override;
    ISpawnGroupEntityFilter* VFunc_9() const override;
    void v10() override;
    ISpawnGroupResource* GetResource() const override;               // client.dll:0x204d30
    CSpawnGroupString GetDescription() const override;               // client.dll:0x2c7a50
    int32_t VFunc_13() const override;                               // client.dll:0x769c0
    void SetEntitiesSpawned(bool bSpawned) override;                    // client.dll:0x74100
    int32_t VFunc_15() const override;                               // client.dll:0x2c78d0
    void v16() override;
    uint32_t VFunc_17() const override;                              // client.dll:0x2c78f0
    void v18() override;
    void CopySpawnGroupDesc(CSpawnGroupDesc* pOut) const override;   // client.dll:0x2c7900
    void v20() override; void v21() override; void v22() override; void v23() override; void v24() override;
    void v25() override; void v26() override; void v27() override; void v28() override;
    ~CFakeSpawnGroup() override;                                     // client.dll:0x2c7b20

    CSpawnGroupString m_strA;          // +0x08
    CSpawnGroupString m_strB;          // +0x10
    CSpawnGroupString m_strC;          // +0x18
    int32_t m_nHandle;                 // +0x20
    uint32_t m_nFlags24;               // +0x24
    int32_t m_nUnk28;                  // +0x28 slot 13
    int32_t m_nUnk2c;                  // +0x2c slot 15
    ISpawnGroupResource* m_pResource;  // +0x30
    uint64_t m_nReserved38;            // +0x38
    CSpawnGroupDesc m_Desc;            // +0x40..+0xe0
};
static_assert(offsetof(CFakeSpawnGroup, m_nHandle) == 0x20, "CFakeSpawnGroup::m_nHandle");
static_assert(offsetof(CFakeSpawnGroup, m_pResource) == 0x30, "CFakeSpawnGroup::m_pResource");
static_assert(offsetof(CFakeSpawnGroup, m_Desc) == 0x40, "CFakeSpawnGroup::m_Desc");
static_assert(sizeof(CFakeSpawnGroup) == 0xe0, "CFakeSpawnGroup size");

// What the client's manager keeps for one spawn group: 0x10 bytes, allocated at client.dll:0x2c7fc2. guess: type and member names
struct ClientSpawnGroupEntry_t {
    explicit ClientSpawnGroupEntry_t(ISpawnGroup* pSpawnGroup = nullptr)
        : m_pSpawnGroup(pSpawnGroup), m_bInitialized(false), m_bNamed(false), m_bKeepAfterRelease(false), m_bReleased(false) {}
    ~ClientSpawnGroupEntry_t() { // expanded in client.dll:0x2c83f9
        if (m_bReleased && m_pSpawnGroup)
            delete m_pSpawnGroup;
    }

    void Release(); // client.dll:0x2c7bc0
    CSpawnGroupString GetDescription() const { return m_pSpawnGroup->GetDescription(); } // expanded in client.dll:0x2c830d, 0x2c8578; guess: name

    ISpawnGroup* m_pSpawnGroup;   // +0x00
    bool m_bInitialized;          // +0x08 set after the init and precache events (client.dll:0x2c8803)
    bool m_bNamed;                // +0x09 only these take part in the search by name (client.dll:0x2cad68)
    bool m_bKeepAfterRelease : 1; // +0x0a
    bool m_bReleased : 1;         // +0x0a
};
static_assert(sizeof(ClientSpawnGroupEntry_t) == 0x10, "ClientSpawnGroupEntry_t size");
