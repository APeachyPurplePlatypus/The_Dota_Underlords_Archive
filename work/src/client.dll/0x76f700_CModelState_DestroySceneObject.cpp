// src: RTTI .?AVCModelState@@; caller CSkeletonInstance (client.dll:0x769e50). Link-time (/GL) with
//      CRenderCallbackManager::Remove (client.dll:0x2d2ee0), whose register use the caller knows.
#include "../../include/source2/client_render_callbacks.h"
#include "../../include/source2/interfaces/iscenesystem.h"

// client.dll:0x76f700 (357 B)
void CModelState::DestroySceneObject(CSkeletonInstance* pOwner) {
    if (m_hRenderCallback) {
        C_BaseEntity* pEntity = static_cast<C_BaseEntity*>(pOwner->m_pOwner);
        CRenderComponent* pRender = GetRenderComponent(pEntity);
        CSceneObject* pSceneObject = static_cast<CSceneObject*>(static_cast<RenderCallbackEntry_t*>(m_hRenderCallback)->m_pUserData);
        if (C_BaseModelEntity* pModelEntity = pEntity->GetBaseModelEntity()) {
            CGlowProperty& glow = pModelEntity->m_Glow;
            glow.SetGlowType(0);
            bool bGlowing = glow.m_iGlowType != 0;
            bool bHasSceneObjects = glow.HasSceneObjects();
            if (bGlowing != bHasSceneObjects) {
                glow.UpdateSceneObjects(pSceneObject);
            }
        }
        g_pSceneSystem->DeleteSceneObject(pSceneObject);
        UnregisterRenderCallback(pRender, m_hRenderCallback);
        m_hRenderCallback = nullptr;
    }
    DestroyCloth(pOwner);
    RemoveFromPhysicsUpdate(pOwner);
}
