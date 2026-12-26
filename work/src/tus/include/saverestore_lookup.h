#pragma once
// src: str "%s:  FindOrAddRestoreLookupTable( %s )\n", "SV" (server.dll), "CL" (client.dll);
//      str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`;
//      RTTI CRestoreLookupTable / CUtlMap<const char*, CRestoreLookupTable*, int>.
// Shared definitions for server_saverestore_lookup_rbtree.cpp and client_saverestore_lookup_rbtree.cpp.

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlmap.h"
#include "utlrbtree_insert_mode.h"

extern int LOG_SAVERESTORE;

extern "C" {
__declspec(dllimport) LoggingResponse_t LoggingSystem_Log(
    int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);
}

struct matrix3x4_t {
    float m[3][4];
};
static_assert(sizeof(matrix3x4_t) == 0x30, "matrix3x4_t size");

alignas(16) extern matrix3x4_t g_matIdentity;

// src: server.dll:0x7280e8..0x72817a (0xa8 B, CUtlVector + metadata + two identity matrix3x4_t)
struct CRestoreLookupTable {
    CUtlVector<void*> m_vecEntries; // +0x00 (0x18 B)
    uint64_t m_nField18;            // +0x18
    uint64_t m_nField20;            // +0x20
    int m_nState28;                 // +0x28
    int m_nCapacity2C;              // +0x2c (0x20)
    bool m_bFlag30;                 // +0x30
    void* m_pOwner38;               // +0x38
    matrix3x4_t m_matTransformA;    // +0x40..+0x70
    matrix3x4_t m_matTransformB;    // +0x70..+0xa0
    bool m_bInitialized;            // +0xa0

    CRestoreLookupTable()
        : m_vecEntries(),
          m_nField18(0),
          m_nField20(0),
          m_nState28(0),
          m_nCapacity2C(0x20),
          m_bFlag30(false),
          m_pOwner38(nullptr)
    {
        memcpy(&m_matTransformA, &g_matIdentity, sizeof(m_matTransformA));
        memcpy(&m_matTransformB, &g_matIdentity, sizeof(m_matTransformB));
        m_bInitialized = false;
    }
};
static_assert(sizeof(CRestoreLookupTable) == 0xa8, "CRestoreLookupTable size");

template <class T, class I, typename L>
class CUtlRBTreeHeterogeneous : public CUtlRBTreeInsertable<T, I, L> {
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

template <class T, class I = int>
class CRestoreLookupDict {
public:
    struct Node_t {
        const char* key;
        T elem;
    };
    class CKeyLess {
    public:
        bool (*m_LessFunc)(const char* const&, const char* const&);
        bool operator()(const Node_t& a, const Node_t& b) const { return m_LessFunc(a.key, b.key); }
        bool operator()(const char* const& a, const Node_t& b) const { return m_LessFunc(a, b.key); }
        bool operator()(const Node_t& a, const char* const& b) const { return m_LessFunc(a.key, b); }
    };
    typedef CUtlRBTreeHeterogeneous<Node_t, I, CKeyLess> Tree_t;

    static I InvalidIndex() { return Tree_t::InvalidIndex(); }

    I Find(const char* pName) const {
        const char* key = pName;
        if (pName) {
            return m_Elements.FindKey(key);
        }
        return InvalidIndex();
    }

    T& Element(I i) { return m_Elements.Element(i).elem; }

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

// guess: class name (manager owning CUtlDict<CRestoreLookupTable*, int> at +0x18)
class CRestoreLookupManager {
public:
    uint64_t m_nHeader00; // +0x00
    uint64_t m_nHeader08; // +0x08
    uint64_t m_nHeader10; // +0x10
    CRestoreLookupDict<CRestoreLookupTable*, int> m_Tables; // +0x18

    CRestoreLookupTable* FindOrAddRestoreLookupTable(const char* pName);
};
static_assert(offsetof(CRestoreLookupManager, m_Tables) == 0x18, "m_Tables offset");
