// src: public Source SDK physics_prop_ragdoll.cpp CRagdollProp::DrawDebugTextOverlays, props.cpp GetMassEquivalent
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entities.h"
#include "source2/ragdoll_shared.h"
#include "source2/server_env_explosion.h"

int32_t Server_AnimatingDrawDebugText(CBaseEntity* pSelf, uint64_t nDebugBits, uint32_t nFlags); // src: server.dll:0x6f76d0


constexpr uint64_t OVERLAY_TEXT_BIT = 0x1;      // public Source SDK baseentity.h
constexpr uint32_t DEBUG_TEXT_PHYSICS = 0x800;  // src: guess - bit 11 of the second argument, as in server.dll:0x8d3460
constexpr float POUNDS_PER_KG = 2.2f;           // public Source SDK vphysics_interface.h

// src: public Source SDK props.cpp; the table is server.dll:0x11758d0
struct massEquivalents_t {
    float flMaxMass;
    const char* pszName;
};
static massEquivalents_t s_MassEquivalents[] = {
    { 5e-6f, "snowflake" },         { 2.5e-3f, "ping-pong ball" }, { 5e-3f, "penny" },         { 0.05f, "golf ball" },
    { 0.17f, "billard ball" },      { 2.f, "bag of sugar" },       { 7.f, "male cat" },        { 10.f, "bowling ball" },
    { 30.f, "dog" },                { 60.f, "cheetah" },           { 90.f, "adult male human" }, { 250.f, "refrigerator" },
    { 600.f, "race horse" },        { 1000.f, "small car" },       { 1650.f, "medium car" },   { 2500.f, "large car" },
    { 6000.f, "t-rex" },            { 7200.f, "elephant" },        { 8e4f, "space shuttle" },  { 7e5f, "locomotive" },
    { 9.2e6f, "Eiffel tower" },     { 6e24f, "the Earth" },        { 7e24f, "really freaking heavy" },
};

constexpr unsigned int MASS_EQUIVALENT_COUNT = sizeof(s_MassEquivalents) / sizeof(s_MassEquivalents[0]);

static const char* GetMassEquivalent(float flMass) {
    for (int i = 0; i < MASS_EQUIVALENT_COUNT - 1; i++) {
        if (flMass < s_MassEquivalents[i].flMaxMass)
            return s_MassEquivalents[i].pszName;
    }
    return s_MassEquivalents[MASS_EQUIVALENT_COUNT - 1].pszName;
}

// server.dll:0x8c3d70 (383 B)
int32_t CRagdollProp::DrawDebugTextOverlays(uint64_t nDebugBits, uint32_t nFlags) {
    int32_t nTextOffset = Server_AnimatingDrawDebugText(this, nDebugBits, nFlags);

    if ((nDebugBits & OVERLAY_TEXT_BIT) && (nFlags & DEBUG_TEXT_PHYSICS)) {
        if (m_ragdoll.list.m_Size) {
            float flMass = 0;
            for (int i = 0; i < m_ragdoll.list.m_Size; i++) {
                if (RagdollElementObject(m_ragdoll, i))
                    flMass += RagdollElementObject(m_ragdoll, i)->GetMass();
            }

            char szText[512];
            V_snprintf(szText, sizeof(szText), "Mass: %.2f kg / %.2f lb (%s)", flMass, flMass * POUNDS_PER_KG, GetMassEquivalent(flMass));
            g_pEnvExplosionDebugOverlay->AddEntityText(this, nTextOffset, szText, 0, 255, 255, 255, 255);
            nTextOffset++;
        }
    }
    return nTextOffset;
}
