#pragma once
// src: public/tier1/utlrbtree.h, public/tier1/utldict.h
//      server.dll:0x297e90 (CChoreoScene::~CChoreoScene dict RBTree dtor, 69 B),
//      server.dll:0x76d7d0 (CUtlDict<bool, int>::Insert, "ents"/"all", 435 B),
//      server.dll:0x76de10 (CUtlDict<CGameEventGroupDesc*, int>::Insert, gameevents.cpp, 435 B),
//      server.dll:0x76dfd0 & client.dll:0x720070 (CUtlDict<CGameEventMessageRegistration*, int>::Insert, RegisterGameEventMessages, 2x 435 B),
//      server.dll:0x7714d0 & client.dll:0x728ee0 (CUtlDict<CEntityClassNetworkInfo*, int>::Insert, EntitySystem networking, 2x 435 B),
//      server.dll:0x772fb0 & client.dll:0x72b240 (CUtlDict<CEntityFactoryRegistration*, int>::Insert, EntitySystem networking, 2x 435 B),
//      server.dll:0xa45930 (CUtlDict<CNavPlaceData*, int>::Insert, CNavMesh "maps/%s.txt", 435 B).
// Standalone Source 2 tier1 direct-memory CUtlRBTree / CUtlDict header
// (reads frozen source2/tier1/utlorderedmap.h read-only).

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>

#include "source2/tier1/utlorderedmap.h"

template <class T, class I = int32_t>
class CUtlRBTreeDirect
    : public CUtlRBTree<T, I, bool (*)(const T&, const T&), CUtlDirectMemory<UtlRBTreeNode_t<T, I>, I>> {
public:
    typedef CUtlRBTree<T, I, bool (*)(const T&, const T&), CUtlDirectMemory<UtlRBTreeNode_t<T, I>, I>> Base_t;
    typedef UtlRBTreeLinks_t<I> Links_t;

    void RemoveAllOut();
    I NewNodeOut(const T* pCopy);
    void InsertRebalanceOut(I elem);

    ~CUtlRBTreeDirect() {
        RemoveAllOut();
    }

    void LinkToParentLocal(I i, I parent, bool isLeft) {
        Links_t& elem = this->Links(i);
        elem.m_Parent = parent;
        elem.m_Left = elem.m_Right = Base_t::InvalidIndex();
        elem.m_Tag = Base_t::RED;
        if (parent != Base_t::InvalidIndex()) {
            if (isLeft) {
                this->Links(parent).m_Left = i;
            } else {
                this->Links(parent).m_Right = i;
            }
        } else {
            this->m_Root = i;
        }
    }

    // forceinline: CUtlDict::Insert inlines CUtlRBTree::Insert
    __forceinline I InsertInline(const T& insert) {
        I parent = Base_t::InvalidIndex();
        bool leftchild = false;
        I current = this->m_Root;
        while (current != Base_t::InvalidIndex()) {
            parent = current;
            if (this->m_LessFunc(insert, this->Element(current))) {
                leftchild = true;
                current = this->LeftChild(current);
            } else if (this->m_LessFunc(this->Element(current), insert)) {
                leftchild = false;
                current = this->RightChild(current);
            } else {
                I i = NewNodeOut(&insert);
                LinkToParentLocal(i, current, false);
                InsertRebalanceOut(i);
                ++this->m_NumElements;
                return i;
            }
        }
        I i = NewNodeOut(&insert);
        LinkToParentLocal(i, parent, leftchild);
        InsertRebalanceOut(i);
        ++this->m_NumElements;
        return i;
    }
};

template <class V, class I = int32_t>
struct UtlDictEntry_t {
    const char* key;
    V elem;
};

template <class V, class I = int32_t>
class CUtlDict {
public:
    typedef UtlDictEntry_t<V, I> Node_t;
    CUtlRBTreeDirect<Node_t, I> m_Elements;

    I Insert(const char* pName, const V& elem);
};

// Grounded distinct value types per caller site (1 unique symbol per specialization):
struct ChoreoSceneDictEntry_t {
    const char* m_pszName;
    void* m_pValue;
};
class CGameEventGroupDesc;
class CGameEventMessageRegistration;
class CEntityClassNetworkInfo;
class CEntityFactoryRegistration;
class CNavPlaceData;
