// The cache of compiled caption files: one map from the file name's symbol to the loaded file, and the tree functions of that map.
// The link step folds the one map object into them, so they are recorded as a link-time group (caption_file_cache.group.json).
//   server.dll:0x991cc0, client.dll:0x8bc630  CUtlRBTree::InsertAllowDuplicates (391 B)
//   server.dll:0x992740, client.dll:0x8bcd60  CUtlRBTree::InsertRebalance (613 B)
//   server.dll:0x9929b0, client.dll:0x8bcfd0  CUtlRBTree::RotateLeft (386 B)
//   server.dll:0x992b40, client.dll:0x8bd160  CUtlRBTree::RotateRight (387 B)
// Real neighbours that do not match yet, without rows:
//   server.dll:0x98e660, client.dll:0x8b93c0  AsyncCaption_t::LoadFromFile, the only caller of the insertion (575 B). Open: the shipped code
//     calls the destructor of m_RequestedBlocks (server.dll:0x9a1e0), this link expands it; the registers follow from that.
//   server.dll:0x992490, client.dll:0x8bcab0  CUtlRBTree::NewNode (687 B). Open: the shipped code reads m_LastAlloc again after Grow.
// src: the stored name in NewNode, CUtlRBTree<struct CUtlMap<class CUtlSymbol,struct AsyncCaption_t *,unsigned short,bool (__cdecl*)(...)>::Node_t,...>;
//      str "AsyncCaption_t::LoadFromFile_Internal"; public Source SDK game/client/hud_closecaption.cpp (AsyncCaption_t::LoadFromFile)
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/hud_closecaption.h"
#include "source2/tier1/utldefops.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlrbtree_insert.h"

// guess: name
class CAsyncCaptionMap : public CUtlMap<CUtlSymbol, AsyncCaption_t*> {
public:
    CAsyncCaptionMap() : CUtlMap<CUtlSymbol, AsyncCaption_t*>(DefLessFunc(CUtlSymbol)) {}

    // src: server.dll:0x98e755; an equal key goes to the right
    IndexType_t Insert(const KeyType_t& key, const ElemType_t& insert) {
        Node_t node;
        node.key = key;
        node.elem = insert;
        return m_Tree.InsertAllowDuplicates(node);
    }
};
static CAsyncCaptionMap g_AsyncCaptions; // server.dll:0x11fa920, client.dll: the object of 0x8bcd60. guess: name

bool AsyncCaption_t::LoadFromFile(const char* pszFullPath) {
    CUtlSymbol symbol(pszFullPath);
    unsigned short i = g_AsyncCaptions.FindKey(symbol);
    if (!g_AsyncCaptions.IsValidIndex(i)) {
        i = g_AsyncCaptions.Insert(symbol, nullptr);
        AsyncCaption_t* pCaption = new AsyncCaption_t;
        if (!pCaption->LoadFromFile_Internal(pszFullPath)) {
            delete pCaption;
            return false;
        }
        g_AsyncCaptions[i] = pCaption;
    }
    if (!g_AsyncCaptions[i])
        return false;
    *this = *g_AsyncCaptions[i];
    return true;
}
