// src: RTTI .?AVCInfoWorldLayer@@ (client.dll vtable 0xd6a0a8); str "ShowWorldLayer", "HideWorldLayer", "DestroyEntities",
//      "ShowWorldLayerAndSpawnEntities", "HideWorldLayerAndDestroyEntities" (data description client.dll:0x28c920)
// Reconstructed Source 2 client CInfoWorldLayer methods:
//   scalar deleting destructor (0x28cd10, 148 B), OnSpawn (0x28cdb0, 209 B; guess: name, as C_InfoVisibilityBox::OnSpawn),
//   UpdateOnRemove (0x28cf50, 71 B; vtable slot 10), OnDataChanged (0x28ce90, 188 B), ShowWorldLayer (0x28d2e0, 163 B), HideWorldLayer (0x28d390, 163 B),
//   DestroyEntities (0x28d450, 63 B), ShowWorldLayerAndSpawnEntities (0x28d490, 171 B),
//   HideWorldLayerAndDestroyEntities (0x28d540, 209 B).
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/client_info_world_layer.h"

void __cdecl operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

inline void CInfoWorldLayer::UpdateWorldLayerVisibility(bool bVisible) {
    if (bVisible == m_bWorldLayerActuallyVisible) {
        return;
    }
    const char* pszLayer = m_layerName.String();
    IWorldLayerWorldReference* pWorld = g_pWorldLayerWorldRendererMgr->GetWorldReference(GetEntityWorldGroupId(this));
    if (pWorld) {
        if (pWorld->SetLayerVisibility(pszLayer, bVisible)) {
            m_bWorldLayerActuallyVisible = bVisible;
        }
        pWorld->Release();
    }
}

inline void CInfoWorldLayer::SetWorldLayerVisible(bool bVisible) {
    if (IsEntityInterpolating()) {
        m_bWorldLayerVisible = bVisible;
    }
    UpdateWorldLayerVisibility(bVisible);
}

CInfoWorldLayer::CInfoWorldLayer() {}

// client.dll:0x28cdb0 (209 B)
void CInfoWorldLayer::OnSpawn(CEntityKeyValues* pKV) {
    WorldLayer_EntityInstanceSpawn(this, pKV);
    Spawn(pKV);
    if (m_spawnflags & 1) {
        ShowWorldLayer();
        SpawnEntities();
    }
}

// client.dll:0x28cf50 (71 B)
void CInfoWorldLayer::UpdateOnRemove() {
    WorldLayer_BaseUpdateOnRemove(this);
    DestroyEntities();
}

// client.dll:0x28ce90 (188 B)
void CInfoWorldLayer::OnDataChanged(DataUpdateType_t updateType) {
    WorldLayer_BaseOnDataChanged(this, updateType);
    SetWorldLayerVisible(m_bWorldLayerVisible);
}

// client.dll:0x28d2e0 (163 B)
void CInfoWorldLayer::ShowWorldLayer() {
    SetWorldLayerVisible(true);
}

// client.dll:0x28d390 (163 B)
void CInfoWorldLayer::HideWorldLayer() {
    SetWorldLayerVisible(false);
}

// client.dll:0x28d450 (63 B)
void CInfoWorldLayer::DestroyEntities() {
    if (IsEntityInterpolating() && m_hLayerSpawnGroup) {
        g_pUnitSceneEngine->DestroySceneWorld(m_hLayerSpawnGroup, 0);
        m_hLayerSpawnGroup = 0;
    }
}

// client.dll:0x28d490 (171 B)
void CInfoWorldLayer::ShowWorldLayerAndSpawnEntities() {
    SpawnEntities();
    ShowWorldLayer();
}

// client.dll:0x28d540 (209 B)
void CInfoWorldLayer::HideWorldLayerAndDestroyEntities() {
    DestroyEntities();
    HideWorldLayer();
}
