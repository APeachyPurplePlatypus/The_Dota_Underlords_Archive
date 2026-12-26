#pragma once
// The outline glow of an entity: a handle to an entry of the one glow object manager.
// src: public Source SDK 2013 game/client/glow_outline_effect.h (CGlowObject, CGlowObjectManager, GlowObjectDefinition_t);
//      the entity's CGlowProperty takes the type and the colour (client.dll:0x5d6f70, 0x5d70d0, 0x5d7370)
#include "source2/client_entities.h"
#include "source2/client_entity_handle_lookup.h"
#include "source2/client_render_callbacks.h"
#include "source2/entity_handle_set.h"

// The entity of a glow draws again. guess: name
inline void GlowChanged(CGlowProperty* pGlow) {
    if (pGlow->m_pOuter && pGlow->m_pOuter->m_pRenderComponent)
        MarkRenderCallbacksChanged(pGlow->m_pOuter->m_pRenderComponent);
}

inline void SetGlowColorOverride(CGlowProperty* pGlow, Color color) { // guess: name
    uint32_t nColor = reinterpret_cast<const uint32_t&>(color);
    if (pGlow->m_glowColorOverride != nColor)
        pGlow->m_glowColorOverride = nColor;
    GlowChanged(pGlow);
}

struct GlowObjectDefinition_t {
    CHandle<C_BaseModelEntity> m_hEntity;           // +0x00
    Vector m_vGlowColor;                            // +0x04
    float m_flGlowAlpha;                            // +0x10
    bool m_bRenderWhenOccluded;                     // +0x14
    bool m_bRenderWhenUnoccluded;                   // +0x15
    bool m_bFullBloomRender;                        // +0x16
    int m_nFullBloomStencilTestValue;               // +0x18
    int m_nSplitScreenSlot;                         // +0x1c
    int m_nGlowStyle;                               // +0x20
    int m_nNextFreeSlot;                            // +0x24 (client.dll:0x5d7484)
};
static_assert(sizeof(GlowObjectDefinition_t) == 0x28, "GlowObjectDefinition_t size");

class CGlowObjectManager {
public:
    static const int END_OF_FREE_LIST = -1;

    CGlowObjectManager() : m_nFirstFreeSlot(END_OF_FREE_LIST) {}

    void SetEntity(int nGlowObjectHandle, C_BaseModelEntity* pEntity) {
        CEntityHandle hOld = m_GlowObjectDefinitions[nGlowObjectHandle].m_hEntity;
        C_BaseModelEntity* pOld = static_cast<C_BaseModelEntity*>(ClientEntityFromHandle(hOld));
        if (pOld) {
            pOld->m_Glow.SetGlowType(0);
        }
        SetHandleFromEntity(m_GlowObjectDefinitions[nGlowObjectHandle].m_hEntity, pEntity);
        if (pEntity) {
            pEntity->m_Glow.SetGlowType(3);
        }
    }

    void SetColor(int nGlowObjectHandle, const Vector& vGlowColor) {
        m_GlowObjectDefinitions[nGlowObjectHandle].m_vGlowColor = vGlowColor;
        CEntityHandle hEntity = m_GlowObjectDefinitions[nGlowObjectHandle].m_hEntity;
        C_BaseModelEntity* pEntity = static_cast<C_BaseModelEntity*>(ClientEntityFromHandle(hEntity));
        if (pEntity)
            SetGlowColorOverride(&pEntity->m_Glow, Color(vGlowColor.x * 255.0f, vGlowColor.y * 255.0f, vGlowColor.z * 255.0f, 255));
    }

    void UnregisterGlowObject(int nGlowObjectHandle) {
        SetEntity(nGlowObjectHandle, nullptr);
        m_GlowObjectDefinitions[nGlowObjectHandle].m_nNextFreeSlot = m_nFirstFreeSlot;
        m_nFirstFreeSlot = nGlowObjectHandle;
    }

    CUtlVector<GlowObjectDefinition_t> m_GlowObjectDefinitions; // +0x00
    int m_nFirstFreeSlot;                                       // +0x18
};

static inline CGlowObjectManager& GlowObjectManager() {
    static CGlowObjectManager s_GlowObjectManager;
    return s_GlowObjectManager;
}

class CGlowObject {
public:
    ~CGlowObject() {
        if (m_nGlowObjectHandle != -1) {
            GlowObjectManager().UnregisterGlowObject(m_nGlowObjectHandle);
            m_nGlowObjectHandle = -1;
        }
    }

    void SetEntity(C_BaseModelEntity* pEntity);
    void SetColor(const Vector& vGlowColor);

    int m_nGlowObjectHandle; // +0x00
};
