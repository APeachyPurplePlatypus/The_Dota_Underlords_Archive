// Link-time (/GL) group: the glow of an entity and the objects that switch it on, linked with
// CRenderCallbackManager::MarkChanged (client.dll:0x2d3040), whose object argument the link drops.
// src: client.dll:0x5d6f70 (CGlowObject::SetEntity) calls SetGlowType with 0 and 3; list of the glows at client.dll:0x11422e0
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_glow_object.h"
#include "source2/client_render_callbacks.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

void CRenderCallbackManager::MarkChanged(RenderCallbackEntry_t* pEntry) {
    int nFrame = m_nFrame[pEntry->m_nLayer];
    if (pEntry->m_nFrame == nFrame)
        return;
    pEntry->m_nActiveIndex = m_Active[pEntry->m_nLayer][nFrame & 1].AddToTail(pEntry);
    pEntry->m_nFrame = nFrame;
}

class CGlowPropertyManager { // guess: name
public:
    void Add(CGlowProperty* pGlow) {
        if (pGlow && !m_Glows.HasElement(pGlow))
            m_Glows.AddToTail(pGlow);
    }
    void Remove(CGlowProperty* pGlow) {
        if (pGlow)
            m_Glows.FindAndFastRemove(pGlow);
    }

private:
    uint64_t m_nUnreferenced00[3]; // +0x00 the game system part, not read here
    CUtlVector<CGlowProperty*> m_Glows; // +0x18
};
extern CGlowPropertyManager* g_pGlowPropertyManager; // src: client.dll:0x11422e0

// client.dll:0x863150 (517 B)
void CGlowProperty::SetGlowType(int nGlowType) {
    // The member is a CNetworkVar: through the wrapper's own `this` the compiler keeps the null test of the manager (0x863191).
    CNetworkVariableBase<int32_t>& glowType = reinterpret_cast<CNetworkVariableBase<int32_t>&>(m_iGlowType);
    glowType = nGlowType;
    switch (glowType) {
    case 1:
    case 2:
    case 3:
        g_pGlowPropertyManager->Add(this);
        break;
    case 0:
        g_pGlowPropertyManager->Remove(this);
        m_bGlowing[0] = false;
        GlowChanged(this);
        break;
    }
}

// client.dll:0x5d70d0 (462 B)
void CGlowObject::SetColor(const Vector& vGlowColor) {
    GlowObjectManager().SetColor(m_nGlowObjectHandle, vGlowColor);
}

// client.dll:0x5d72a0 (206 B): NOT MATCHING yet, no row. The glows of a panel, room for eight in place. The link expands the
// deleting destructor of CGlowObject (client.dll:0x5d7370) here because this is its only caller; the other shipped caller is
// the panel's destructor client.dll:0x61f990, which is not written yet.
template void CUtlVector<CGlowObject*, CUtlMemoryFixedGrowable<CGlowObject*, 8> >::PurgeAndDeleteElements();
