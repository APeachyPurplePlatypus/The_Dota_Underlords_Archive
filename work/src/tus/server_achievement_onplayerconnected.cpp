// src: RTTI (.?AVCServerAchievementManager@@ in server.dll, COLs 0xfbf430, 0xfbf480);
//      str (`"CServerAchievementManager: PlayerConnected but has no valid steamID.  Player Name = %s\n"`,
//           `"CServerAchievementManager: PlayerConnected but has no valid PlayerID.  Player Name = %s ID = %d\n"`);
//      imp:tier0.dll!Warning; public Source SDK tier1/utlrbtree.h (FindInsertionPosition, InsertAt, Insert)
//      + steam/steamclientpublic.h.
// LTCG /GL whole-program optimization: compiling CServerAchievementManager::OnPlayerConnected (server.dll:0x0997c0,
// 653 B, 8 chunks) together with CUtlRBTree<CUtlMap<int, CPlayerAchievementState*>::Node_t, uint16_t, ...>::Insert
// (server.dll:0x09a480, 378 B) under /GL allows MSVC 14.29 to constant-propagate nMode=0 into Insert and match both
// functions byte-identically.
// Compiler: MSVC 14.29.30148 (--profile valve, /GL /LTCG), flags /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_achievements.h"

namespace {

// src: public Source SDK tier1/utlrbtree.h InsertAt / FindInsertionPosition member helpers (kept local to this TU so
//      frozen tier1/utlrbtree.h keeps Insert out-of-line for non-LTCG callers).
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

} // namespace

// src: public Source SDK tier1/utlrbtree.h Insert with Source 2 insertion mode (server.dll:0x09a480, 378 B)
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

// server.dll:0x0997c0 (653 B, 8 chunks)
void CServerAchievementManager::OnPlayerConnected(CBasePlayer* pPlayer) {
    if (!pPlayer)
        return;
    if (pPlayer->IsFakeClient())
        return;

    CSteamID steamID;
    {
        int32_t nEntIndex;
        Server_QueryEntityIndex(pPlayer, &nEntIndex);
        const CSteamID* pSteamID = g_pEngineServerAch->GetClientSteamIDPtr(nEntIndex);
        if (pSteamID)
            steamID = *pSteamID;
    }

    if (!steamID.IsValid()) {
        Warning("CServerAchievementManager: PlayerConnected but has no valid steamID.  Player Name = %s\n",
                pPlayer->GetPlayerName());
        return;
    }

    int32_t nPlayerID = GetPlayerID(pPlayer);
    if (nPlayerID < 0) {
        Warning("CServerAchievementManager: PlayerConnected but has no valid PlayerID.  Player Name = %s ID = %d\n",
                pPlayer->GetPlayerName(), nPlayerID);
        return;
    }

    if (FindPlayerState(nPlayerID))
        return;

    CPlayerAchievementState* pState = new CPlayerAchievementState(nPlayerID, steamID);
    pState->Init(static_cast<IAchievementMgr*>(this));
    m_mapAchievement.Insert(nPlayerID, pState);
}
