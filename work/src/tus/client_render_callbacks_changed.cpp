// Link-time (/GL) group: the functions that mark the render callbacks of an entity as changed, linked with
// CRenderCallbackManager::MarkChanged (client.dll:0x2d3040), whose object argument the link drops.
// src: vtables of C_EnvDeferredLight (client.dll:0xe1a3c0), class data description of C_DynamicProp (0x6e2360) and field change registration of CEnvSky (0x277bd0)
#include <float.h>

#include "source2/client_env_deferred_light.h"
#include "source2/client_env_sky.h"
#include "source2/client_props.h"
#include "source2/client_prop_vr_hand.h"
#include "source2/client_render_callbacks.h"

void CRenderCallbackManager::MarkChanged(RenderCallbackEntry_t* pEntry) {
    int nFrame = m_nFrame[pEntry->m_nLayer];
    if (pEntry->m_nFrame == nFrame)
        return;
    pEntry->m_nActiveIndex = m_Active[pEntry->m_nLayer][nFrame & 1].AddToTail(pEntry);
    pEntry->m_nFrame = nFrame;
}

// client.dll:0x277250 (110 B)
void C_EnvSky::SkyStateChanged() {
    if (m_pRenderComponent)
        MarkRenderCallbacksChanged(m_pRenderComponent);
}

bool VariantToVector(const CVariant* pValue, Vector* pOut); // src: client.dll:0x2802f0, str "No free conversion of %s variant to Vector right now\n"

// What a change of a glow member does to the entity that glows. guess: name
static inline void OnGlowChanged(CGlowProperty& glow) {
    if (glow.m_pOuter && glow.m_pOuter->m_pRenderComponent)
        MarkRenderCallbacksChanged(glow.m_pOuter->m_pRenderComponent);
}

// client.dll:0x6e59a0 (190 B)
void C_DynamicProp::InputSetGlowOverride(inputdata_t& inputdata) {
    Vector vecColor;
    VariantToVector(&inputdata.value, &vecColor);
    Color color(static_cast<int>(vecColor.x), static_cast<int>(vecColor.y), static_cast<int>(vecColor.z), 255);
    uint32_t nColor = *reinterpret_cast<const uint32_t*>(&color);
    if (m_Glow.m_glowColorOverride != nColor)
        m_Glow.m_glowColorOverride = nColor;
    OnGlowChanged(m_Glow);
}

// Value of an integer input (floats and doubles are cut off).
static inline int InputValueInt(const CVariant& value) {
    if (value.m_type == FIELD_FLOAT32)
        return static_cast<int>(value.m_flValue);
    if (value.m_type == FIELD_FLOAT64)
        return static_cast<int>(value.m_dValue);
    return value.m_nValue;
}

// client.dll:0x6e5a60 (174 B)
void C_DynamicProp::InputSetGlowRange(inputdata_t& inputdata) {
    int nGlowRange = InputValueInt(inputdata.value);
    if (m_Glow.m_nGlowRange != nGlowRange)
        m_Glow.m_nGlowRange = nGlowRange;
    OnGlowChanged(m_Glow);
}

void BaseEntity_OnDataChanged(C_BaseEntity* pEntity, int nUpdateType);              // src: client.dll:0x7ca2b0; guess: name
bool BaseEntity_SetSimulationTime(C_BaseEntity* pEntity, float flTime, int nFlags); // src: client.dll:0x262040; guess: name

// client.dll:0x5c73f0 (298 B)
void C_EnvDeferredLight::OnDataChanged(int nUpdateType) {
    if (m_pRenderComponent)
        MarkRenderCallbacksChanged(m_pRenderComponent);
    BaseEntity_OnDataChanged(this, nUpdateType);
    m_pClientAlphaProperty->SetRenderFX(m_nRenderFX, m_nRenderMode, FLT_MAX, 0.0f);
    IClientAlphaProperty* pAlphaProperty = m_pClientAlphaProperty;
    int32_t nEntity;
    QueryEntityIndex(&nEntity);
    pAlphaProperty->SetEntityIndex(nEntity);
    m_pClientAlphaProperty->SetDistanceFade(m_flFadeScale, m_fadeMinDist, m_fadeMaxDist);
    if (m_flShadowStrength > -1.0f && !(m_nSceneObjectOverrideFlags & 1))
        m_nSceneObjectOverrideFlags |= 1;
}

// client.dll:0x6e4340 (158 B), slot 86
void C_DynamicPropClientside::OnDataChanged(int nUpdateType) {
    BaseAnimatingOnDataChanged(nUpdateType);
    if (nUpdateType == 0 && m_flCreateTime != 0.0f)
        BaseEntity_SetSimulationTime(this, m_flCreateTime, 1);
    if (m_pRenderComponent)
        MarkRenderCallbacksChanged(m_pRenderComponent);
}

bool EntityKeyValues_HasKey(CEntityKeyValues* pKV, uint32_t nKeyHash);    // src: client.dll:0xa62440; guess: name
void EntityKeyValues_RemoveKey(CEntityKeyValues* pKV, uint32_t nKeyHash); // src: client.dll:0xa62a70; guess: name

// The string tokens (MurmurHash2, seed 0x31415926) of the two keys
static const uint32_t KEY_HASH_MINS = 0xb20e433d; // "mins"
static const uint32_t KEY_HASH_MAXS = 0x158de25f; // "maxs"

// client.dll:0x5c7ff0 (286 B), slot 7: the point entity spawn (0x262e50 in C_PointEntity), then the callbacks
void C_EnvDeferredLight::SpawnFromKeyValues(CEntityKeyValues* pKV) {
    if (EntityKeyValues_HasKey(pKV, KEY_HASH_MINS)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        EntityKeyValues_RemoveKey(pKV, KEY_HASH_MINS);
    }
    if (EntityKeyValues_HasKey(pKV, KEY_HASH_MAXS)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        EntityKeyValues_RemoveKey(pKV, KEY_HASH_MAXS);
    }
    C_BaseEntity::SpawnFromKeyValues(pKV);
    Spawn(pKV);
    if (IsEntityInterpolating() && m_pRenderComponent)
        MarkRenderCallbacksChanged(m_pRenderComponent);
}

// src: client.dll:0x25ba60 (public SDK ThinkSet: function, time, context token; the fifth argument is unread here)
extern void EntityThinkSet(C_BaseEntity* pEntity, void* pfnThink, float flNextThinkTime, int nContextToken, void* pUnk);

static const uint32_t INTENSITY_LERP_THINK_CONTEXT = 0x9b8b3a7f; // the string token of "IntensityLerpThink"

// client.dll:0x5c7c10 (464 B): moves the intensity to its target along a cubic curve
void C_EnvDeferredLight::IntensityLerpThink(C_EnvDeferredLight* pLight) {
    float flFraction = pLight->m_flRampDuration != 0.0f ? (ReadClientCurTime() - pLight->m_flRampStartTime) / pLight->m_flRampDuration : 1.0f;
    if (flFraction > 1.0f)
        flFraction = 1.0f;
    flFraction = flFraction * flFraction * flFraction;
    pLight->m_flIntensity = pLight->m_flStartIntensity + (pLight->m_flTargetIntensity - pLight->m_flStartIntensity) * flFraction;
    MarkRenderCallbacksChanged(GetRenderComponent(pLight));
    if (flFraction < 1.0f)
        EntityThinkSet(pLight, reinterpret_cast<void*>(&C_EnvDeferredLight::IntensityLerpThink), ReadClientCurTime() + g_pClientGlobalVars->m_flTickInterval,
                       INTENSITY_LERP_THINK_CONTEXT, nullptr);
}

// client.dll:0x88a140 (186 B, 6 chunks), slot 209: updates light group on render callbacks and resets hand attachment indices
void C_PropVRHand::OnModelChanged() {
    CRenderComponent* pRender = m_pRenderComponent;
    if (pRender) {
        CUtlStringToken nLightGroup = m_LightGroup;
        SetRenderCallbacksLightGroup(pRender, nLightGroup);
    }
    m_nAttachUseIndex = 0;
    m_nAttachHoldIndex = 0;
}
