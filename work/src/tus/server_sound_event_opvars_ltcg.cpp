// src: RTTI (.?AVCSoundEventEntity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CSoundEventEntity 0x4f0 via work/include/source2/server_sound_event_entity.h);
//      public Source 2 SDK tier1/utlstringtoken.h + tier1/utlrbtree.h (FindInsertionPosition, InsertAt, Insert).
// LTCG /GL whole-program optimization: compiling CSoundEventEntity::RefreshOpvarMap (server.dll:0x95c0d0,
// 419 B, 9 chunks) together with CUtlRBTree<CUtlMap<const char*, float, uint16_t>::Node_t, uint16_t, ...>::Insert
// (server.dll:0x9632d0, 378 B) under /GL allows MSVC 14.29 to constant-propagate nMode=0 into Insert and match both
// functions byte-identically.
// Compiler: MSVC 14.29.30148 (--profile valve, /GL /LTCG), flags /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_sound_event_entity.h"
#include "source2/interfaces/istringtokensystem.h"

namespace {

// src: public Source SDK tier1/utlrbtree.h InsertAt / FindInsertionPosition member helpers
template <class T, class I, typename L, class M>
struct CUtlRBTreeInsertOps : CUtlRBTree<T, I, L, M> {
    I InsertAt(I parent, bool leftchild, const T& insert) {
        I newNode = this->NewNode(&insert);
        this->LinkToParent(newNode, parent, leftchild);
        this->InsertRebalance(newNode);
        ++this->m_NumElements;
        return newNode;
    }

    bool FindInsertionPosition(const T& insert, bool bCheckForDuplicates, I& parent, bool& leftchild,
                               bool& bIsDuplicate) {
        I current = this->m_Root;
        parent = this->InvalidIndex();
        leftchild = false;
        bIsDuplicate = false;
        while (current != this->InvalidIndex()) {
            parent = current;
            if (this->m_LessFunc(insert, this->Element(current))) {
                leftchild = true;
                current = this->LeftChild(current);
            } else if (!bCheckForDuplicates || this->m_LessFunc(this->Element(current), insert)) {
                leftchild = false;
                current = this->RightChild(current);
            } else {
                bIsDuplicate = true;
                return false;
            }
        }
        return true;
    }
};

// src: public Source 2 SDK tier1/utlstringtoken.h CUtlStringToken(const char* pString)
inline CUtlStringToken ConstructStringToken(const char* pszString) {
    enum { STRINGTOKEN_MURMURHASH_SEED = 0x31415926 };
    CUtlStringToken token;
    token.m_nHashCode = 0;
    if (pszString && *pszString) {
        token.m_nHashCode = SoftbodyMurmurHash2LowerCase(pszString, STRINGTOKEN_MURMURHASH_SEED);
        if (g_bSoftbodyRegisterStringTokens)
            RegisterStringToken(token.m_nHashCode, pszString, 0, true);
    }
    return token;
}

} // namespace

// src: server.dll:0x9a860 (out-of-line CUtlRBTree::Purge)
extern template void CUtlRBTree<
    CUtlMap<const char*, float, uint16_t>::Node_t,
    uint16_t,
    CUtlMap<const char*, float, uint16_t>::CKeyLess,
    CUtlMemory<UtlRBTreeNode_t<CUtlMap<const char*, float, uint16_t>::Node_t, uint16_t>, uint16_t> >::Purge();

// src: public Source SDK tier1/utlrbtree.h Insert with Source 2 insertion mode (server.dll:0x9632d0, 378 B)
template <class T, class I, typename L, class M>
I CUtlRBTree<T, I, L, M>::Insert(const T& insert, int nMode) {
    CUtlRBTreeInsertOps<T, I, L, M>* self = static_cast<CUtlRBTreeInsertOps<T, I, L, M>*>(this);
    I parent = InvalidIndex();
    bool leftchild = false;
    bool bIsDuplicate = false;
    self->FindInsertionPosition(insert, nMode != 1, parent, leftchild, bIsDuplicate);
    if (bIsDuplicate) {
        if (nMode == 2) {
            Element(parent) = insert;
            return parent;
        }
        if (nMode == 0) {
            return self->InsertAt(parent, false, insert);
        }
        return parent;
    }
    return self->InsertAt(parent, leftchild, insert);
}

// server.dll:0x95c0d0 (419 B, 9 chunks)
void CSoundEventEntity::RefreshOpvarMap() {
    m_onSoundFinished.m_mapSavedOpvars.Purge();
    CUtlVector<const char*> vecNames;
    g_pSoundEventTracker->GetSoundEventOpvarNames(m_iszSoundName.m_pString ? m_iszSoundName.m_pString : "", vecNames);
    if (!vecNames.IsEmpty()) {
        for (int i = 0; i < vecNames.Count(); ++i) {
            CUtlStringToken token = ConstructStringToken(vecNames[i]);
            if (HasOpvar(token)) {
                float flVal = GetOpvarFloat(token, 0.0f);
                m_onSoundFinished.m_mapSavedOpvars.Insert(vecNames[i], flVal);
            }
        }
    }
}
