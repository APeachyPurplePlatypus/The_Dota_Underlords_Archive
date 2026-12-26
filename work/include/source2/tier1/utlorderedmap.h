#pragma once
// src: str (`C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`,
//      shipped `CUtlRBTree<..., unsigned short>` / `CUtlMap<..., unsigned short>` instantiations
//      across host.dll, server.dll, client.dll; imp:tier0.dll!g_pMemAlloc)
// Ordered RB-tree container specializations over tier1/utlrbtree.h using inline IMemAlloc::Free
// destruction semantics matching Source 2 CUtlRBTree<T, unsigned short>::Purge() and ~CUtlRBTree().
// Zero edits to read-only tier1/utlrbtree.h or tier1/utlmemory.h; zero ODR overlap.

#include <stddef.h>
#include <stdint.h>

#include "../tier0_memalloc.h"
// The CUtlDirectMemory trees of this header and their users (tier1_utldict_ops.h, work/src/tus/tier1_rbtree_purge.cpp,
// tier1_utldict_ops.cpp) were written against the constructor-less CUtlRBTree and purge by hand: they keep that form
// (hs3 2026-11-29, work/notes/legacy-header-users.md). A translation unit that wants the SDK-form tree must include
// tier1/utlrbtree.h before this header - or better, convert these users.
#ifndef SOURCE2_UTLRBTREE_LEGACY_TRIVIAL
#define SOURCE2_UTLRBTREE_LEGACY_TRIVIAL 1
#endif
#include "utlrbtree.h"

template <class T, class I = uint16_t>
class CUtlDirectMemory {
public:
    class Iterator_t {
    public:
        Iterator_t() : index(InvalidIndex()) {}
        Iterator_t(I i) : index(i) {}
        I index;
        bool operator==(const Iterator_t& it) const { return index == it.index; }
        bool operator!=(const Iterator_t& it) const { return index != it.index; }
    };

    T& operator[](I i) { return m_pMemory[i]; }
    const T& operator[](I i) const { return m_pMemory[i]; }
    bool IsExternallyAllocated() const { return (m_nGrowSize & 0xc0000000u) != 0; }
    static I InvalidIndex() { return static_cast<I>(-1); }

    bool IsIdxValid(I i) const {
        int64_t x = i;
        return (x >= 0) && (x < m_nAllocationCount);
    }

    Iterator_t First() const { return Iterator_t(IsIdxValid(0) ? 0 : InvalidIndex()); }
    Iterator_t Next(const Iterator_t& it) const {
        return Iterator_t(IsIdxValid(static_cast<I>(it.index + 1)) ? static_cast<I>(it.index + 1) : InvalidIndex());
    }
    I GetIndex(const Iterator_t& it) const { return it.index; }
    Iterator_t InvalidIterator() const { return Iterator_t(InvalidIndex()); }

    void Purge() {
        if (!IsExternallyAllocated()) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CUtlDirectMemory() {
        Purge();
    }

    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
};

template <class T, class I = uint16_t>
class CUtlOrderedSet
    : public CUtlRBTree<T, I, bool (*)(const T&, const T&), CUtlDirectMemory<UtlRBTreeNode_t<T, I>, I>> {
public:
    typedef CUtlRBTree<T, I, bool (*)(const T&, const T&), CUtlDirectMemory<UtlRBTreeNode_t<T, I>, I>> Base_t;
    typedef CUtlDirectMemory<UtlRBTreeNode_t<T, I>, I> Mem_t;

    bool IsValidIndex(I i) const {
        if (!this->m_Elements.IsIdxValid(i)) {
            return false;
        }
        if (i > this->m_LastAlloc.index) {
            return false;
        }
        return this->LeftChild(i) != i;
    }

    void RemoveAll() {
        if (this->m_LastAlloc != this->m_Elements.InvalidIterator()) {
            for (typename Mem_t::Iterator_t it = this->m_Elements.First();
                 it != this->m_Elements.InvalidIterator();
                 it = (it == this->m_LastAlloc) ? this->m_Elements.InvalidIterator() : this->m_Elements.Next(it))
            {
                I i = this->m_Elements.GetIndex(it);
                if (IsValidIndex(i)) {
                    this->SetRightChild(i, this->m_FirstFree);
                    this->SetLeftChild(i, i);
                    this->m_FirstFree = i;
                }
            }
            this->m_Root = Base_t::InvalidIndex();
            this->m_NumElements = 0;
        }
        this->m_FirstFree = Base_t::InvalidIndex();
    }

    void Purge();
    ~CUtlOrderedSet();
};

#ifdef UTLORDEREDMAP_DEFINE_OUT_OF_LINE
template <class T, class I>
void CUtlOrderedSet<T, I>::Purge() {
    RemoveAll();
    this->m_Elements.Purge();
    this->m_LastAlloc = this->m_Elements.InvalidIterator();
}

template <class T, class I>
CUtlOrderedSet<T, I>::~CUtlOrderedSet() {
    Purge();
}
#endif

template <class K, class V>
struct UtlOrderedMapPair_t {
    K key;
    V elem;
};

template <class K, class V, class I = uint16_t>
class CUtlOrderedMap : public CUtlOrderedSet<UtlOrderedMapPair_t<K, V>, I> {};
