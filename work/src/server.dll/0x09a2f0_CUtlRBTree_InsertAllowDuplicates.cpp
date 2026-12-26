// src: str (`C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`, `-defaultgamedir`, `-game`, `hl2`), RTTI (`CAchievementMgr`, `CBaseAchievement`, `CUtlMap`, `CUtlRBTree`);
//      server.dll:0x09a2f0 (378 B) — called from CAchievementMgr::Init (server.dll:0x096880/0x0969f1) to insert a
//      CBaseAchievement* by achievement ID into m_mapAchievement; calls CUtlRBTree::NewNode (server.dll:0x09abd0)
//      and InsertRebalance (server.dll:0x09b560).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlrbtree.h"

namespace {
template <class T, class I, typename L, class M>
class CUtlRBTreeInsertHelper : public CUtlRBTree<T, I, L, M> {
public:
    using Base = CUtlRBTree<T, I, L, M>;
    I InsertAt(I parent, bool leftchild, const T& insert) {
        I newNode = this->NewNode(&insert);
        this->LinkToParent(newNode, parent, leftchild);
        this->InsertRebalance(newNode);
        ++this->m_NumElements;
        return newNode;
    }

    bool FindInsertionPosition(const T& insert, I& parent, bool& leftchild) const {
        I current = this->m_Root;
        parent = Base::InvalidIndex();
        leftchild = false;
        while (current != Base::InvalidIndex()) {
            parent = current;
            if (this->m_LessFunc(insert, this->Element(current))) {
                leftchild = true;
                current = this->LeftChild(current);
            } else if (this->m_LessFunc(this->Element(current), insert)) {
                leftchild = false;
                current = this->RightChild(current);
            } else {
                return false;
            }
        }
        return true;
    }
};
} // namespace

template <class T, class I, typename L, class M>
I CUtlRBTree<T, I, L, M>::InsertAllowDuplicates(const T& insert) {
    auto* self = static_cast<CUtlRBTreeInsertHelper<T, I, L, M>*>(this);
    I parent = InvalidIndex();
    bool leftchild = false;
    if (!self->FindInsertionPosition(insert, parent, leftchild)) {
        return self->InsertAt(parent, false, insert);
    }
    return self->InsertAt(parent, leftchild, insert);
}

class CBaseAchievement;

template <typename K, typename T, typename I = unsigned short, typename LessFunc_t = bool (*)(const K&, const K&)>
class CUtlMap {
public:
    struct Node_t {
        K key;
        T elem;
    };
    class CKeyLess {
    public:
        explicit CKeyLess(const LessFunc_t& lessFunc) : m_LessFunc(lessFunc) {}
        bool operator()(const Node_t& left, const Node_t& right) const { return m_LessFunc(left.key, right.key); }
        LessFunc_t m_LessFunc;
    };
};

using AchievementMap_t = CUtlMap<int, CBaseAchievement*, unsigned short>;
using AchievementTree_t = CUtlRBTree<
    AchievementMap_t::Node_t,
    unsigned short,
    AchievementMap_t::CKeyLess,
    CUtlMemory<UtlRBTreeNode_t<AchievementMap_t::Node_t, unsigned short>, unsigned short> >;

// server.dll:0x09a2f0 (378 B)
template unsigned short AchievementTree_t::InsertAllowDuplicates(const AchievementMap_t::Node_t&);
