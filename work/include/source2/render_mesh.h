#pragma once
// src: disasm server.dll:0x787f10 / client.dll:0x76b020 (CModel::GetMesh returns CRenderMesh* with bounds at +0x160/+0x16c);
//      client.dll:0x743cf0 (scene objects / draw calls pointer at +0x18).
#include <stddef.h>
#include <stdint.h>

#include "mathlib_types.h"

struct CRenderMesh {
    uint64_t m_Unreferenced00[3];   // +0x000 not reached here
    void* m_pSceneObjects;          // +0x018 client.dll:0x743cf0
    uint64_t m_Unreferenced20[40];  // +0x020..+0x160 not reached here
    Vector m_vMinBounds;            // +0x160 server.dll:0x787fa9, client.dll:0x76b0b9
    Vector m_vMaxBounds;            // +0x16c server.dll:0x787fc6, client.dll:0x76b0d6
};
static_assert(offsetof(CRenderMesh, m_pSceneObjects) == 0x18, "CRenderMesh::m_pSceneObjects offset");
static_assert(offsetof(CRenderMesh, m_vMinBounds) == 0x160, "CRenderMesh::m_vMinBounds offset");
static_assert(offsetof(CRenderMesh, m_vMaxBounds) == 0x16c, "CRenderMesh::m_vMaxBounds offset");
