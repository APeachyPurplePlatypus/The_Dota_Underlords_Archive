#pragma once
// src: console command "dump_secondary_scene_worlds" (client.dll:0x2c2630); the text of CUtlRBTree::NewNode (server.dll:0xe34130)
//      names CUtlMap<CUtlStringToken, SecondarySceneWorld_t, int, CDefLess<CUtlStringToken> >. Both modules have the map.
#include "interfaces/iscenesystem.h"
#include "interfaces/istringtokensystem.h"
#include "tier1/utlmap.h"
#include "tier1/utlrbtree_insert.h"
#include "world_group_id.h"

struct SecondarySceneWorld_t { // guess: member names, after the texts of the command
    ISceneWorld* m_pSceneWorld; // +0x00
    int32_t m_nRefCount;        // +0x08
};
// The scene worlds of the world groups other than the main one, by world group id.
class CSecondarySceneWorldMap : public CUtlMap<WorldGroupId_t, SecondarySceneWorld_t, int, CDefLess<WorldGroupId_t> > {
public:
    IndexType_t Insert(const KeyType_t& key, const ElemType_t& insert) { // src: client.dll:0x2c2331, server.dll:0x401a42; an equal key goes to the right
        Node_t node;
        node.key = key;
        node.elem = insert;
        return m_Tree.InsertAllowDuplicates(node);
    }
};
// src: server.dll:0x11f4088, client.dll:0x10abae8. Other source files reach it only through a lookup that
//      the link expands (e.g. server.dll:0x7f1ac0, client.dll:0x7f1b0). It has internal linkage in the LTCG group
//      (CUtlRBTree::Unlink server.dll:0x415090, client.dll:0x2d83c0 addresses its nodes that way only for a static map),
//      while standalone COFF users (e.g. CRenderGameSystem::GameShutdown server.dll:0x401640) declare it extern.
#ifdef SOURCE2_SECONDARY_SCENE_WORLDS_EXTERN
extern CSecondarySceneWorldMap g_SecondarySceneWorlds;
#else
static CSecondarySceneWorldMap g_SecondarySceneWorlds;
#endif

inline int FindSecondarySceneWorld(WorldGroupId_t worldGroupId) { return g_SecondarySceneWorlds.FindKey(worldGroupId); }

inline const char* ValueOrUnknown(const char* pszText) { return pszText[0] ? pszText : "<unknown>"; }

inline const char* GetWorldGroupName(WorldGroupId_t worldGroupId) {
    return g_pStringTokenSystem ? g_pStringTokenSystem->FindStringForToken(worldGroupId) : "";
}
