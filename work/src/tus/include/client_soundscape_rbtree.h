#pragma once
// src: RTTI .?AVC_SoundscapeSystem@@ (client.dll vtable 0xe78740), str "scripts/soundscapes_%s.txt",
//      str "GAME"; public Source SDK filesystem.h (IFileSystem::FileExists, LoadKeyValues) and
//      tier1/utlrbtree.h (`CUtlRBTree::Insert(node, 0)`).
// Declarations for client_soundscape_spawngroup_rbtree.cpp (/GL LTCG unity group).

#include <stddef.h>
#include <stdint.h>
#include "source2/tier0_memalloc.h"
#include "source2/filesystem.h"
#include "source2/tier1/utlvector.h"
#include "utlrbtree_insert_mode.h"

extern "C" {
__declspec(dllimport) void _V_ExtractFilePath(const char* path, char* dest, int destSize);
}

const char* UTIL_VarArgs_Soundscape(const char* format, ...);

class CMapListServiceSS {
public:
    const char* GetSpawnGroupName(unsigned int hSpawnGroup); // src: client.dll:0x2cae70
};
extern CMapListServiceSS* g_pMapListServiceSS; // src: client.dll:0x1184170

#pragma pack(push, 4)
// src: tier1/keyvalues.h KeyValues (0x14 B, 4-byte packed; operator new client.dll:0xbfc8e0,
//      ctor client.dll:0xbfc780, GetFirstSubKey 0xbfd6f0, GetNextKey 0xbfda60, deleteThis 0xc05a60)
class KeyValues {
public:
    void* m_pValue;
    uint32_t m_nHeaderBits;
    KeyValues* m_pPeer;

    static void* operator new(size_t nAllocSize);
    KeyValues(const char* pszSetName);
    KeyValues* GetFirstSubKey();
    KeyValues* GetNextKey();
    void deleteThis();
};
#pragma pack(pop)
static_assert(sizeof(KeyValues) == 0x14, "KeyValues size");

template <class T, class I, typename L>
class CUtlRBTreeHetSS : public CUtlRBTreeInsertable<T, I, L> {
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

class C_SoundscapeSystemLtcg {
public:
    struct SoundscapeInfo_t {
        CUtlVector<KeyValues*> m_SoundscapeScripts; // +0x00 (0x18 B)
        CUtlVector<KeyValues*> m_Soundscapes;       // +0x18 (0x18 B)

        SoundscapeInfo_t() : m_SoundscapeScripts(), m_Soundscapes() {}

        void DeleteScripts() {
            int nScripts = m_SoundscapeScripts.Count();
            m_Soundscapes.RemoveAll();
            for (int i = 0; i < nScripts; ++i) {
                m_SoundscapeScripts[i]->deleteThis();
            }
            m_SoundscapeScripts.RemoveAll();
        }
    };
    static_assert(sizeof(SoundscapeInfo_t) == 0x30, "SoundscapeInfo_t size");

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
    typedef CUtlRBTreeHetSS<Node_t, uint16_t, CKeyLess> MapTree_t;

    uint64_t m_nBaseSlots[10]; // +0x00..+0x50 (IGameSystem + pre-map fields matching client_soundscape_system.h)
    MapTree_t m_SpawnGroupSoundscapes; // +0x50

    void LoadSoundscapeFile(const char* pszFileName, SoundscapeInfo_t* pInfo);
    void LoadSpawnGroupSoundscapes(unsigned int hSpawnGroup);
};
static_assert(offsetof(C_SoundscapeSystemLtcg, m_SpawnGroupSoundscapes) == 0x50, "m_SpawnGroupSoundscapes offset");
