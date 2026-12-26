#pragma once
// src: public Source 2 schema name; a world group id is the token of the group's name (client.dll:0x2c2302 looks the name up,
//      and the text of CUtlRBTree::NewNode, server.dll:0xe34130, has CUtlStringToken as the key of the map).
#include "tier1_containers.h"

typedef CUtlStringToken WorldGroupId_t;
