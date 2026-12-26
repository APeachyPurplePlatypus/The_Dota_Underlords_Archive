// src: RTTI .?AVCDecalEmitterSystem@@; public Source SDK game/shared/decals.cpp, copy constructor of
//      CDecalEmitterSystem::DecalEntry (client.dll:0x845150, server.dll:0x8168a0), called where the node of m_Decals is copied (client.dll:0x854f12).
#include "source2/decal_emitter_system.h"

typedef CUtlMap<const char*, CDecalEmitterSystem::DecalEntry, int> DecalMap_t;
template int DecalMap_t::CTree::NewNode(const DecalMap_t::Node_t* pCopyFrom); // client.dll:0x854cf0, server.dll:0x8279e0
