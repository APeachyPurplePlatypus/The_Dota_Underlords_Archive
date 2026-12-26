// src: server.dll:0x3e72f0 (the resource reload listener for "vmdl" files; it sorts the records with 0x4154b0 and attaches the
//      nodes again) and 0x3e6bd0 (fills one record from a scene node: +0x130 name, +0x48 parent, +0x148 attachment name,
//      +0x12b hierarchical depth). guess: names of the record and its members.
// std::sort of the scene nodes whose model was reloaded, parents before children. Matched here:
//   0x41a490 (283 B) move assignment of the record, 0x420010 (360 B) std::_Med3_unchecked.
// The other instances of the same sort (0x4154b0, 0x418a60, 0x418db0, 0x419090, 0x41e8b0) and the move constructor (0x41a350)
// come out of this source too, with other inlining: work/notes/PARKED.md.
#define GAME_DLL
#include <algorithm>
#include "source2/reloaded_scene_node.h"

void SortReloadedSceneNodes(ReloadedSceneNode_t* pFirst, ReloadedSceneNode_t* pLast) { std::sort(pFirst, pLast); }
