// src: CUtlDict<CPrerequisitDescriptionHelper::Analysis_t, int>::Purge
//        (host.dll:0x1e4890, server.dll:0x421b60, client.dll:0x2f7270; 468 B x 3, 3 chunks each)
//      CUtlMap<const char*, CPrerequisitDescriptionHelper::Analysis_t, int>::Insert
//        (host.dll:0x1e4a70, server.dll:0x4227e0, client.dll:0x2f7ef0; 400 B x 3, 3 chunks each)
#include "source2/prerequisite_description_helper.h"
#include "source2/tier1/utldict.h"

template <class T, class I>
void CUtlDict<T, I>::Purge() {
    for (I i = m_Elements.FirstInorder(); i != m_Elements.InvalidIndex(); i = m_Elements.NextInorder(i)) {
        g_pMemAlloc->Free(const_cast<char*>(m_Elements.Key(i)));
    }
    m_Elements.Purge();
}

typedef CUtlDict<CPrerequisitDescriptionHelper::Analysis_t, int> PrerequisiteAnalysisDict_t;
typedef PrerequisiteAnalysisDict_t::DictElementMap_t PrerequisiteAnalysisMap_t;

template void PrerequisiteAnalysisDict_t::Purge();
template int PrerequisiteAnalysisDict_t::Insert(const char*, const CPrerequisitDescriptionHelper::Analysis_t&);

// Canonical Source 2 CUtlMap::Insert(key, elem) with value-constructed Node_t key+elem copy (matches shipped 0x1e4a70 / 0x4227e0 / 0x2f7ef0).
template <>
int PrerequisiteAnalysisMap_t::Insert(const char* const& key, const CPrerequisitDescriptionHelper::Analysis_t& insert) {
    struct NodeStorage_t {
        const char* key;
        CPrerequisitDescriptionHelper::Analysis_t elem;
    };
    union NodeOverlay_t {
        NodeStorage_t storage;
        Node_t node;
        NodeOverlay_t(const char* k, const CPrerequisitDescriptionHelper::Analysis_t& e) : storage{ k, e } {}
        ~NodeOverlay_t() { storage.~NodeStorage_t(); }
    };
    NodeOverlay_t overlay(key, insert);
    const Node_t& node = overlay.node;

    int parent = InvalidIndex();
    bool left = false;
    int current = m_Tree.Root();
    while (current != InvalidIndex()) {
        parent = current;
        if (m_Tree.m_LessFunc(node, m_Tree.Element(current))) {
            left = true;
            current = m_Tree.LeftChild(current);
        } else if (m_Tree.m_LessFunc(m_Tree.Element(current), node)) {
            left = false;
            current = m_Tree.Links(current).m_Right;
        } else {
            int n = m_Tree.NewNode(&node);
            m_Tree.LinkToParent(n, current, false);
            m_Tree.InsertRebalance(n);
            ++m_Tree.m_NumElements;
            return n;
        }
    }
    int n = m_Tree.NewNode(&node);
    m_Tree.LinkToParent(n, parent, left);
    m_Tree.InsertRebalance(n);
    ++m_Tree.m_NumElements;
    return n;
}
