// Link-time (/GL) group: the CCollisionProperty methods that make the surrounding bounds dirty and with them the render
// callbacks of the owner, linked with CRenderCallbackManager::MarkChanged (client.dll:0x2d3040), whose object argument the link drops.
// src: public Source SDK game/shared/collisionproperty.cpp; field change registration of CCollisionProperty (client.dll:0x299878:
//      str "MarkSurroundingBoundsDirty", "OnUpdateOBB", "OnUpdateSolidFlags"); server twin of SetSolid: server.dll:0x8056a0
#include "source2/client_render_callbacks.h"
#include "source2/client_sprite.h"
#include "source2/mathlib/vector_inlines.h"

void CRenderCallbackManager::MarkChanged(RenderCallbackEntry_t* pEntry) {
    int nFrame = m_nFrame[pEntry->m_nLayer];
    if (pEntry->m_nFrame == nFrame)
        return;
    pEntry->m_nActiveIndex = m_Active[pEntry->m_nLayer][nFrame & 1].AddToTail(pEntry);
    pEntry->m_nFrame = nFrame;
}

void CollisionProp_MarkPartitionHandleDirty(CCollisionProperty* pProp); // client.dll:0x8349a0, server twin 0x8066f0

enum { EFL_DIRTY_SURROUNDING_COLLISION_BOUNDS = 1 << 14 }; // public SDK name
enum { FSOLID_USE_TRIGGER_BOUNDS = 1 << 1 };               // public SDK name; guess: the value in this engine

static inline C_BaseEntity* GetOuter(const CCollisionProperty* pProp) { return static_cast<C_BaseEntity*>(pProp->m_pOuter); }

static inline void MarkSurroundingBoundsDirty(CCollisionProperty* pProp) {
    if (GetOuter(pProp)->IsWorld())
        return;
    GetOuter(pProp)->m_iEFlags |= EFL_DIRTY_SURROUNDING_COLLISION_BOUNDS;
    CollisionProp_MarkPartitionHandleDirty(pProp);
    if (GetOuter(pProp)->m_pRenderComponent)
        MarkRenderCallbacksChanged(GetOuter(pProp)->m_pRenderComponent);
}

// Assignment of a networked member on the client: it writes only on change and gives the member back.
template <class T>
static inline const T& SetNetworkVar(T& member, const T& value) {
    if (member != value)
        member = value;
    return member;
}

static inline void SetSolidFlags(CCollisionProperty* pProp, uint8_t nFlags) {
    int nOldFlags = pProp->m_usSolidFlags;
    SetNetworkVar(pProp->m_usSolidFlags, nFlags);
    if (nOldFlags == pProp->m_usSolidFlags)
        return;
    // This flag, if changed, can produce different surrounding bounds
    if ((nOldFlags & FSOLID_USE_TRIGGER_BOUNDS) != (pProp->m_usSolidFlags & FSOLID_USE_TRIGGER_BOUNDS))
        MarkSurroundingBoundsDirty(pProp);
}

// client.dll:0x834760 (158 B), the field change callback "MarkSurroundingBoundsDirty"
void CollisionProp_MarkSurroundingBoundsDirty(CCollisionProperty* pProp) {
    MarkSurroundingBoundsDirty(pProp);
}

// client.dll:0x833ac0 (206 B)
void CollisionProp_SetSolidFlags(CCollisionProperty* pProp, uint8_t nFlags) {
    SetSolidFlags(pProp, nFlags);
}

// client.dll:0x7eb0b0 (206 B)
void CCollisionProperty::AddSolidFlags(int nFlags) {
    SetSolidFlags(this, m_usSolidFlags | nFlags);
}

// client.dll:0x832980 (222 B), the field change callback "OnUpdateOBB"
void CollisionProp_OnUpdateOBB(CCollisionProperty* pProp) {
    pProp->m_flRadius = (pProp->m_vecMaxs - pProp->m_vecMins).Length() * 0.5f;
    MarkSurroundingBoundsDirty(pProp);
}

// client.dll:0x89d690 (206 B)
void C_Sprite::SetScale(float flScale) {
    SetNetworkVar(m_flScaleDuration, 0.0f);
    if (m_flSpriteScale != flScale) {
        m_flSpriteScale = flScale;
        MarkSurroundingBoundsDirty(&m_Collision); // the surrounding box is based on the sprite scale
    }
}
