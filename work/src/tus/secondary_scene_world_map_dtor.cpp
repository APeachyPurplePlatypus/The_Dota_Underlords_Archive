// The tree of the secondary scene world map: its destructor (server.dll:0x2d8e00, client.dll:0x2d32d0, 227 B)
// src: see source2/secondary_scene_worlds.h; the exit functions server.dll:0xc3dd50 and client.dll:0xc73a10 pass the global map.
//      The linker folded the trees of other 24-byte elements into it, CUtlRBTree<CHLTVGameEvent, int> among them (server.dll:0x86a296).
#include "source2/secondary_scene_worlds.h"

typedef CUtlMap<WorldGroupId_t, SecondarySceneWorld_t, int, CDefLess<WorldGroupId_t> > SecondarySceneWorldMapBase_t;
template CUtlRBTree<SecondarySceneWorldMapBase_t::Node_t, int, SecondarySceneWorldMapBase_t::CKeyLess>::~CUtlRBTree();
