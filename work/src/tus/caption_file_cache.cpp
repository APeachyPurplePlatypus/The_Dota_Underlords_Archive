// The cache of compiled caption files: one map from the file name's symbol to the loaded file, and the tree functions of that map.
// The link step folds the one map object into them, so they are recorded as a link-time group (caption_file_cache.group.json,
// caption_file_cache_client.group.json).
//   server.dll:0x991e50, client.dll:0x8bc7c0  CUtlMap::PurgeAndDeleteElements (698 B)
//   server.dll:0x991cc0, client.dll:0x8bc630  CUtlRBTree::InsertAllowDuplicates (391 B)
//   server.dll:0x992740, client.dll:0x8bcd60  CUtlRBTree::InsertRebalance (613 B)
//   server.dll:0x9929b0, client.dll:0x8bcfd0  CUtlRBTree::RotateLeft (386 B)
//   server.dll:0x992b40, client.dll:0x8bd160  CUtlRBTree::RotateRight (387 B)
// Real neighbours that do not match yet, without rows:
//   server.dll:0x98e660, client.dll:0x8b93c0  AsyncCaption_t::LoadFromFile, the only caller of the insertion (575 B). Open: the shipped code
//     expands ~AsyncCaption_t and calls the destructor of m_RequestedBlocks (server.dll:0x9a1e0), this link calls ~AsyncCaption_t;
//     the registers follow from that.
//   server.dll:0x992490, client.dll:0x8bcab0  CUtlRBTree::NewNode (687 B). Open: the register of the count across the constructor call of
//     the log location, and one operand order.
// src: the stored name in NewNode, CUtlRBTree<struct CUtlMap<class CUtlSymbol,struct AsyncCaption_t *,unsigned short,bool (__cdecl*)(...)>::Node_t,...>;
//      public Source SDK game/client/hud_closecaption.cpp (AsyncCaption_t::LoadFromFile)
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/hud_closecaption.h"
#include "source2/tier1/utldefops.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlrbtree_insert.h"

CUtlMap<CUtlSymbol, AsyncCaption_t*> g_AsyncCaptions; // server.dll:0x11fa920. guess: name

// A second global object beside the map, without data. src: two initializers follow each other and each registers a destructor of its
// own: server.dll:0x87db0 that of the map (0xc45d30), 0x87dc0 one that is only a jump to PurgeAndDeleteElements (0xc45d90). The
// second initializer also gives the map its less function, so that is the constructor of the second object. guess: names
class CAsyncCaptionCleanup {
public:
    CAsyncCaptionCleanup() { g_AsyncCaptions.SetLessFunc(DefLessFunc(CUtlSymbol)); }
    ~CAsyncCaptionCleanup() { g_AsyncCaptions.PurgeAndDeleteElements(); }
};
static CAsyncCaptionCleanup g_AsyncCaptionCleanup;

bool AsyncCaption_t::LoadFromFile(const char* pszFullPath) {
    CUtlSymbol symbol(pszFullPath);
    unsigned short i = g_AsyncCaptions.FindKey(symbol);
    if (!g_AsyncCaptions.IsValidIndex(i)) {
        i = g_AsyncCaptions.InsertWithDupes(symbol, nullptr); // src: server.dll:0x98e755; an equal key goes to the right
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
