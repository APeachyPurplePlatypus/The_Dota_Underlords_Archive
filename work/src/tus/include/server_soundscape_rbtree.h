#pragma once
// src: RTTI .?AVCSoundscapeSystem@@ (server.dll), str "CSoundscapeSystem::InitGlobalSoundscapes",
//      str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\soundscape_system.cpp",
//      str "scripts/soundscapes_manifest.txt", str "scripts/soundscapes_%s.txt";
//      public Source SDK filesystem.h, tier1/convar.h, tier1/utlmap.h, tier1/utlrbtree.h,
//      tier1/utlvector.h, tier1/utlstring.h, stringregistry.h.
// Declarations for server_soundscape_spawngroup_rbtree.cpp (/GL LTCG unity group).

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "source2/tier0_memalloc.h"
#include "source2/filesystem.h"
#include "source2/tier1/convar.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/tier1_string_less.h"
#include "utlrbtree_insert_mode.h"

extern "C" {
__declspec(dllimport) void _V_ExtractFilePath(const char* path, char* dest, int destSize);
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
}

char* SharedVarArgs(const char* format, ...); // src: server.dll:0x98b7e0

class ISpawnGroupSoundscape {
public:
    virtual const char* GetMapName() const = 0;
};

struct SpawnGroupEntrySoundscape {
    ISpawnGroupSoundscape* m_pSpawnGroup;
};

class CSpawnGroupMgrSoundscape {
public:
    SpawnGroupEntrySoundscape* FindSpawnGroup(unsigned int hSpawnGroup); // src: server.dll:0x40a500
};
extern CSpawnGroupMgrSoundscape* g_pSpawnGroupMgrSoundscape; // src: server.dll:0x12a9778
extern ConVar* g_pDeveloperSoundscape;                       // src: server.dll:0x12b5fa8

#pragma pack(push, 4)
// src: tier1/keyvalues.h KeyValues (0x14 B, 4-byte packed; ctor server.dll:0xbdfa00, dtor 0xbdfac0,
//      GetFirstSubKey 0xbe0870, GetName 0xbe0b20, GetNextKey 0xbe0b60, GetString 0xbe0c60)
class KeyValues {
public:
    void* m_pValue;
    uint32_t m_nHeaderBits;
    KeyValues* m_pPeer;

    KeyValues(const char* pszSetName);
    ~KeyValues();
    KeyValues* GetFirstSubKey();
    const char* GetName() const;
    KeyValues* GetNextKey();
    const char* GetString(const char* keyName, const char* defaultValue, char* pOutBuf, void* pArg4) const;
};
#pragma pack(pop)
static_assert(sizeof(KeyValues) == 0x14, "KeyValues size");

template <class T, class I, typename L>
class CUtlRBTreeHetServerSS : public CUtlRBTreeInsertable<T, I, L> {
public:
    typedef CUtlRBTreeInsertable<T, I, L> Base;
    using Base::InvalidIndex;
    using Base::Element;
    using Base::LeftChild;
    using Base::RightChild;
    using Base::m_LessFunc;
    using Base::m_Root;

    template <typename K>
    I FindKey(const K& search) const {
        I current = m_Root;
        while (current != InvalidIndex()) {
            if (m_LessFunc(search, Element(current)))
                current = LeftChild(current);
            else if (m_LessFunc(Element(current), search))
                current = RightChild(current);
            else
                break;
        }
        return current;
    }
};

struct SoundscapeStringNode_t {
    const char* pszString;
    int stringID;
};
static_assert(sizeof(SoundscapeStringNode_t) == 0x10, "SoundscapeStringNode_t size");

struct CSoundscapeNameMap : public CUtlMap<const char*, int> {
    CSoundscapeNameMap() { SetLessFunc(CaseInsensitiveStringLessFunc); }
    void RemoveAll();                                                        // src: server.dll:0xa58060
    uint16_t Insert(const SoundscapeStringNode_t& node, int bInsertDup);     // src: server.dll:0xa58500
};
static_assert(sizeof(CSoundscapeNameMap) == 0x28, "CSoundscapeNameMap size");

static inline char* SoundscapeCopyString(const char* in) {
    if (!in)
        return nullptr;
    size_t nLen = static_cast<size_t>(static_cast<int>(strlen(in))) + 1;
    char* out = new char[nLen];
    strcpy(out, in);
    return out;
}

static inline const char* SoundscapeStrStr(const char* s1, const char* s2) {
    return strstr(s1, s2);
}

class CSoundscapeStringRegistry {
public:
    CSoundscapeNameMap* m_pStringList;

    CSoundscapeStringRegistry() : m_pStringList(new CSoundscapeNameMap()) {}
    int Count() const { return m_pStringList ? static_cast<int>(m_pStringList->Count()) : 0; }
    const char* GetStringText(int stringID); // src: server.dll:0xa57bc0
    void ClearStrings() { m_pStringList->RemoveAll(); }
    void AddString(const char* pszName, int stringID) {
        CSoundscapeNameMap* pTree = m_pStringList;
        SoundscapeStringNode_t node;
        node.pszString = SoundscapeCopyString(pszName);
        node.stringID = stringID;
        pTree->Insert(node, 1);
    }
};

class CSoundscapeSystemBase {
public:
    virtual ~CSoundscapeSystemBase() = default;
    const char* m_pszName;
};
static_assert(sizeof(CSoundscapeSystemBase) == 0x10, "CSoundscapeSystemBase size");

class CSoundscapeSystemLtcg : public CSoundscapeSystemBase {
public:
    struct SoundscapeInfo_t {
        CSoundscapeStringRegistry m_Registry;              // +0x00 (0x08 B)
        CUtlVector<CUtlVector<CUtlString>> m_Soundscapes;  // +0x08 (0x18 B)

        SoundscapeInfo_t() : m_Registry(), m_Soundscapes() {}
    };
    static_assert(sizeof(SoundscapeInfo_t) == 0x20, "SoundscapeInfo_t size");

    struct Node_t {
        unsigned int key;
        SoundscapeInfo_t* elem;
    };
    class CKeyLess {
    public:
        bool (*m_LessFunc)(const unsigned int&, const unsigned int&);
        bool operator()(const Node_t& a, const Node_t& b) const { return m_LessFunc(a.key, b.key); }
        bool operator()(const unsigned int& a, const Node_t& b) const { return m_LessFunc(a, b.key); }
        bool operator()(const Node_t& a, const unsigned int& b) const { return m_LessFunc(a.key, b); }
    };
    typedef CUtlRBTreeHetServerSS<Node_t, uint16_t, CKeyLess> MapTree_t;

    const char* m_pszManifest; // +0x10
    SoundscapeInfo_t m_Table;  // +0x18..+0x38
    MapTree_t m_ById;          // +0x38..+0x60
    SoundscapeInfo_t* m_pCur;  // +0x60
    int m_nSoundscapes;        // +0x68

    void LoadSoundscapeFile(const char* pszFilename, SoundscapeInfo_t* pInfo);
    void InitGlobalSoundscapes();
    void LoadSpawnGroupSoundscapes(unsigned int hSpawnGroup);
};
static_assert(offsetof(CSoundscapeSystemLtcg, m_Table) == 0x18, "m_Table offset");
static_assert(offsetof(CSoundscapeSystemLtcg, m_ById) == 0x38, "m_ById offset");
static_assert(offsetof(CSoundscapeSystemLtcg, m_nSoundscapes) == 0x68, "m_nSoundscapes offset");
