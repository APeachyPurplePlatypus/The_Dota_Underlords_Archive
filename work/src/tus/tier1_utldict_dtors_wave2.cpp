// src: public/tier1/utldict.h (`CUtlDict<T, I>::~CUtlDict()`, `CUtlDict<T, I>::Purge()`, `RemoveAll()`),
//      matching open CUtlDict destructors and Purge/RemoveAll instantiations across server.dll & client.dll
//      where `CUtlRBTree::RemoveAll()` is called out-of-line (server.dll:0x1f2750, 0x297ee0,
//      0x71ced0, 0x76c2f0, 0x826580; client.dll:0x2d3860, 0x60d490, 0x6b0b70, 0x71e2b0, 0x851f50).
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /fp:fast /d2OptimizeMagicStatics- /Iwork/include`).

#include <stdint.h>
#include "source2/tier1/utlmemory.h"

namespace Tier1UtlDictWave2 {

struct Val8_t { uint64_t q[1]; };
struct Val16_t { uint64_t q[2]; };
struct Val24_t { uint64_t q[3]; };

template <class T, class I = int>
class CUtlRBTreeExtRemove {
public:
    struct Node_t {
        I m_Left;
        I m_Right;
        I m_Parent;
        I m_Tag;
        T m_Data;
    };

    bool (*m_LessFunc)(const T&, const T&);
    CUtlMemory<Node_t, I> m_Elements;
    I m_Root;
    I m_NumElements;
    I m_FirstFree;
    typename CUtlMemory<Node_t, I>::Iterator_t m_LastAlloc;
    Node_t* m_pElements;

    static I InvalidIndex() { return (I)-1; }

    bool IsValidIndex(I i) const {
        if (!m_Elements.IsIdxValid(i))
            return false;
        if (m_Elements.IsIdxAfter(i, m_LastAlloc))
            return false;
        return LeftChild(i) != i;
    }

    I LeftChild(I i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Left : InvalidIndex(); }
    I RightChild(I i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Right : InvalidIndex(); }
    I Parent(I i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Parent : InvalidIndex(); }
    bool IsRightChild(I i) const { return RightChild(Parent(i)) == i; }

    I FirstInorder() const {
        I i = m_Root;
        while (LeftChild(i) != InvalidIndex())
            i = LeftChild(i);
        return i;
    }

    I NextInorder(I i) const {
        if (!IsValidIndex(i))
            return InvalidIndex();
        I next;
        if (RightChild(i) != InvalidIndex()) {
            next = RightChild(i);
            I left;
            while ((left = LeftChild(next)) != InvalidIndex())
                next = left;
        } else {
            next = Parent(i);
            while (IsRightChild(i)) {
                i = next;
                if (i == InvalidIndex())
                    break;
                next = Parent(i);
            }
        }
        return next;
    }

    T& Element(I i) { return m_Elements[i].m_Data; }

    void RemoveAll(); // out-of-line CUtlRBTree::RemoveAll
    ~CUtlRBTreeExtRemove() { RemoveAll(); }
};

template <class K, class T, class I = int>
class CUtlMapExtRemove {
public:
    struct Node_t {
        K key;
        T elem;
    };

    CUtlRBTreeExtRemove<Node_t, I> m_Tree;

    static I InvalidIndex() { return (I)-1; }
    I FirstInorder() const { return m_Tree.FirstInorder(); }
    I NextInorder(I i) const { return m_Tree.NextInorder(i); }
    K& Key(I i) { return m_Tree.Element(i).key; }
    T& Element(I i) { return m_Tree.Element(i).elem; }
    void RemoveAll() { m_Tree.RemoveAll(); }
};

template <class T, class I = int>
class CUtlDictExtRemove {
public:
    CUtlMapExtRemove<const char*, T, I> m_Elements;

    ~CUtlDictExtRemove() { Purge(); }

    void RemoveAll() {
        I index = m_Elements.FirstInorder();
        while (index != m_Elements.InvalidIndex()) {
            g_pMemAlloc->Free((void*)m_Elements.Key(index));
            index = m_Elements.NextInorder(index);
        }
        m_Elements.RemoveAll();
    }

    void Purge() { RemoveAll(); }
};

template CUtlDictExtRemove<Val8_t, int>::~CUtlDictExtRemove();
template void CUtlDictExtRemove<Val8_t, int>::Purge();
template CUtlDictExtRemove<Val16_t, int>::~CUtlDictExtRemove();
template void CUtlDictExtRemove<Val16_t, int>::Purge();
template void CUtlDictExtRemove<Val24_t, int>::Purge();

} // namespace Tier1UtlDictWave2
