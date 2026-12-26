#pragma once
// src: str "scripts/%s", "read weapon file '%s'\n"; RTTI .?AVGameFileWeaponInfo_t@@ (server.dll:0xef9c20,
//      client.dll:0xe5fd00); public Source SDK game/shared/weapon_parse.cpp (FileWeaponInfo_t, ReadWeaponDataFromFile).
// Shared declarations for shared_weapon_parse_rbtree.cpp.

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/fmtstr.h"
#include "source2/tier1/keyvalues.h"
#include "utlrbtree_insert_mode.h"

extern int LOG_WEAPONS;

extern "C" {
__declspec(dllimport) LoggingResponse_t LoggingSystem_Log(
    int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);
}

#pragma pack(push, 4)
// src: tier1/keyvalues.h CKeyValuesTier1 (0x14 B, 4-byte packed; ctor server.dll:0xbdfa00, dtor server.dll:0xbdfac0)
struct CWeaponKeyValues {
    void* m_pValue;
    uint32_t m_nHeaderBits;
    void* m_pPeer;
    CWeaponKeyValues(const char* pszSetName);
    ~CWeaponKeyValues();
};
#pragma pack(pop)
static_assert(sizeof(CWeaponKeyValues) == 0x14, "CWeaponKeyValues size");

bool ReadWeaponDataFromFileForSlot(CWeaponKeyValues* pKV, const char* pszPath, void* pKeyValuesSystem);
bool WeaponInfoSubTreeLess(const void* const& lhs, const void* const& rhs);

struct WeaponInfoSubNode_t {
    const void* key;
    void* elem;
};

struct WeaponInfoSubKeyLess {
    bool (*m_LessFunc)(const void* const&, const void* const&);
    bool operator()(const WeaponInfoSubNode_t& a, const WeaponInfoSubNode_t& b) const {
        return m_LessFunc(a.key, b.key);
    }
};

// src: public Source SDK game/shared/weapon_parse.h FileWeaponInfo_t (+0x00..+0x90)
class FileWeaponInfo_t {
public:
    virtual ~FileWeaponInfo_t();
    virtual void Parse(CWeaponKeyValues* pKeyValuesData, const char* szWeaponName);

    CUtlString m_strClassName;       // +0x08
    uint64_t m_nPrintNameSlot;       // +0x10 guess: string/metadata fields (+0x10..+0x48)
    uint64_t m_nViewModelSlot;       // +0x18 guess
    uint64_t m_nWorldModelSlot;      // +0x20 guess
    uint64_t m_nAnimPrefixSlot;      // +0x28 guess
    uint64_t m_nAmmoPrimarySlot;     // +0x30 guess
    uint64_t m_nAmmoSecondarySlot;   // +0x38 guess
    uint64_t m_nSoundPrefixSlot;     // +0x40 guess
    uint64_t m_nHudIconSlot;         // +0x48 guess
    uint64_t m_nSlotPositionPair;    // +0x50 guess: integer/flag weapon properties (+0x50..+0x78)
    uint64_t m_nClipSettingsPair;    // +0x58 guess
    uint64_t m_nWeightFlagsPair;     // +0x60 guess
    int32_t m_iWeight;               // +0x68 guess
    int32_t m_iMaxClip1;             // +0x6c (-1)
    uint64_t m_nAmmoTypePair;        // +0x70 guess
    uint64_t m_nParsedFlagsPair;     // +0x78 (m_bParsedScript byte at +0x7c)
    bool m_bAutoSwitchFrom;          // +0x80 (false)
    bool m_bBuiltRightHanded;        // +0x81 (true)
    bool m_bAllowFlipping;           // +0x82 (true)
    bool m_bShowUsageHint;           // +0x83 guess
    uint32_t m_nReservedFlags;       // +0x84 guess
    int32_t m_iRumbleEffect;         // +0x88 (0)

    FileWeaponInfo_t()
        : m_strClassName(),
          m_nPrintNameSlot(0),
          m_nViewModelSlot(0),
          m_nWorldModelSlot(0),
          m_nAnimPrefixSlot(0),
          m_nAmmoPrimarySlot(0),
          m_nAmmoSecondarySlot(0),
          m_nSoundPrefixSlot(0),
          m_nHudIconSlot(0),
          m_iRumbleEffect(0)
    {
        m_nSlotPositionPair = 0;
        m_nClipSettingsPair = 0;
        m_nWeightFlagsPair = 0;
        m_iWeight = 0;
        m_nAmmoTypePair = 0;
        m_nParsedFlagsPair = 0;
        m_iMaxClip1 = -1;
        m_bAutoSwitchFrom = false;
        m_bBuiltRightHanded = true;
        m_bAllowFlipping = true;
    }
};
static_assert(offsetof(FileWeaponInfo_t, m_iMaxClip1) == 0x6c, "m_iMaxClip1 offset");
static_assert(offsetof(FileWeaponInfo_t, m_bAutoSwitchFrom) == 0x80, "m_bAutoSwitchFrom offset");
static_assert(offsetof(FileWeaponInfo_t, m_iRumbleEffect) == 0x88, "m_iRumbleEffect offset");
static_assert(sizeof(FileWeaponInfo_t) == 0x90, "FileWeaponInfo_t size");

class CWeaponInfoStorageBase : public FileWeaponInfo_t {
public:
    CUtlString m_aShootSounds[11]; // +0x90..+0xe8 (11 sound script names)
    CUtlRBTree<WeaponInfoSubNode_t, uint16_t, WeaponInfoSubKeyLess> m_SubProperties; // +0xe8..+0x110

    CWeaponInfoStorageBase()
        : FileWeaponInfo_t(),
          m_SubProperties(0, 0, WeaponInfoSubKeyLess{ &WeaponInfoSubTreeLess })
    {}
};
static_assert(offsetof(CWeaponInfoStorageBase, m_SubProperties) == 0xe8, "m_SubProperties offset");
static_assert(sizeof(CWeaponInfoStorageBase) == 0x110, "CWeaponInfoStorageBase size");

// src: RTTI .?AVGameFileWeaponInfo_t@@ (server.dll:0xef9c20, client.dll:0xe5fd00)
class GameFileWeaponInfo_t : public CWeaponInfoStorageBase {
public:
    GameFileWeaponInfo_t() : CWeaponInfoStorageBase() {}
};
static_assert(sizeof(GameFileWeaponInfo_t) == 0x110, "GameFileWeaponInfo_t size");

class IWeaponInfoLookup {
public:
    virtual GameFileWeaponInfo_t* FindCachedWeaponInfo();
};

template <class T, class I = int>
class CWeaponInfoDict {
public:
    struct Node_t {
        Node_t() {}
        Node_t(const Node_t& from) : key(from.key), elem(from.elem) {}
        const char* key;
        T elem;
    };
    class CKeyLess {
    public:
        bool (*m_LessFunc)(const char* const&, const char* const&);
        bool operator()(const Node_t& a, const Node_t& b) const { return m_LessFunc(a.key, b.key); }
    };
    typedef CUtlRBTreeInsertable<Node_t, I, CKeyLess> Tree_t;

    static char* DuplicateName(const char* pName) {
        if (!pName) {
            return nullptr;
        }
        size_t nLen = static_cast<int>(strlen(pName));
        char* pCopy = static_cast<char*>(g_pMemAlloc->Alloc(nLen + 1));
        return strcpy(pCopy, pName);
    }

    I Insert(const char* pName, const T& element) {
        Node_t node;
        node.key = DuplicateName(pName);
        node.elem = element;
        return m_Elements.Insert(node, 0);
    }

    Tree_t m_Elements;
};

// src: str "CWeaponScriptParser::LoadFileWeaponInfoDatabase" (server.dll:0x792f20). It owns the weapon scripts by name.
class CWeaponScriptParser {
public:
    uint64_t m_nHeader00; // +0x00 guess
    uint64_t m_nHeader08; // +0x08 guess
    IWeaponInfoLookup m_Lookup; // +0x10
    uint64_t m_nHeader18; // +0x18 guess
    CWeaponInfoDict<GameFileWeaponInfo_t*, int> m_WeaponInfos; // +0x20

    GameFileWeaponInfo_t* LoadWeaponInfo(const char* pszWeaponName, void* pKeyValuesSystem);
    void LoadFileWeaponInfoDatabase(void* pKeyValuesSystem); // src: server.dll:0x792f20
};
static_assert(offsetof(CWeaponScriptParser, m_Lookup) == 0x10, "m_Lookup offset");
static_assert(offsetof(CWeaponScriptParser, m_WeaponInfos) == 0x20, "m_WeaponInfos offset");
