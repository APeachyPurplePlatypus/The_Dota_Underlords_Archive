#include "source2/clientmode_shared.h"
#include "source2/client_glow_helper_scene_object.h"
#include "source2/mathlib/vector4d.h"
#include "source2/client_gamemovement.h"
#include <math.h>

// src: guess - client.dll:0x8260e0 updates or removes glow overlays for a model.
void CGlowProperty::UpdateSceneObjects(CSceneObject* pSceneObject) {
    if (m_iGlowType) {
        C_BaseModelEntity* owner = m_pOuter;
        Vector4D color = g_pClientMode->GetGlowColor(owner);
        const Color defaultOverride(0, 0, 0, 255);
        if (m_glowColorOverride != *reinterpret_cast<const uint32_t*>(&defaultOverride)) {
            constexpr double channelScale = 1.0 / 255.0;
            const Color& tint = reinterpret_cast<const Color&>(m_glowColorOverride);
            color.x = static_cast<float>(tint.r * channelScale);
            color.y = static_cast<float>(tint.g * channelScale);
            color.z = static_cast<float>(tint.b * channelScale);
        }
        if (m_bFlashing) {
            constexpr float radiansPerSecond = 20.0f;
            constexpr float amplitude = 0.3f;
            constexpr float midpoint = 0.7f;
            const float pulse = midpoint + amplitude * sinf(ReadClientCurTime() * radiansPerSecond);
            color.x *= pulse;
            color.y *= pulse;
            color.z *= pulse;
        }
        UpdateGlowHelpers(m_pOverlayB, m_pOverlayA, pSceneObject, color, m_nGlowRangeMin,
                          m_nGlowRange, owner->m_flGlowBackfaceMult);
        if (m_pOverlayB) {
            static_cast<CGlowHelperSceneObject*>(m_pOverlayB)->m_iGlowType = m_iGlowType;
            if (m_pOverlayB && static_cast<CGlowHelperSceneObject*>(m_pOverlayB)->m_flBackfaceMult < 1.0f) {
                QAngle angles = owner->m_pGameSceneNode->GetAbsAngles();
                AngleVectors(angles, &static_cast<CGlowHelperSceneObject*>(m_pOverlayB)->m_vecForward, nullptr, nullptr);
            }
        }
    } else {
        if (m_pOverlayB) {
            g_pSceneSystem->DeleteSceneObject(m_pOverlayB);
            m_pOverlayB = nullptr;
            if (pSceneObject->m_pExtraData)
                pSceneObject->m_pExtraData->m_GlowBindings.Purge();
        }
        if (m_pOverlayA) {
            g_pSceneSystem->DeleteSceneObject(m_pOverlayA);
            m_pOverlayA = nullptr;
        }
    }
}
