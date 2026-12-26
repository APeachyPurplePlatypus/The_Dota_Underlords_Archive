// src: RTTI .?AVCParticleSystemQuery@@ (client.dll vtable 0xe92620); Source SDK particlemgr / iparticles.h for the public names
//   TraceAgainstRayTraceEnv (0x86ddb0, 126 B; slot 9), FindSoundEventField (0x86ed30, 135 B; slot 36; guess: name),
//   GetSoundEventFieldFloat (0x86edc0, 204 B; slot 37; guess: name)
#define SOURCE2_NO_GLOBAL_NEW
#include <string.h>
#include <xmmintrin.h>

#include "../../include/source2/client_particlequery.h"
#include "../../include/source2/entity_common.h"
#include "../../include/source2/interfaces/isoundopsystem.h"
#include "../../include/source2/tier1/utlvector.h"

class ITransparentTriangleCallback;
class RayStream;

// src: public SDK raytrace.h; the trailing arguments of this build are only seen as zeros here.
class RayTracingEnvironment {
public:
    void Trace4Rays(const FourRays& rays, __m128 TMin, __m128 TMax, RayTracingResult* pResultOut, int32_t nSkipId,
                    ITransparentTriangleCallback* pCallback, int32_t nFlags, void* pUnknown8, void* pUnknown9); // src: client.dll:0xbe7b00
};

extern CUtlVector<RayTracingEnvironment*> g_RayTraceEnvironments; // src: client.dll:0x115faa8 (Source SDK name)

extern void* g_pSoundEventFieldSource; // src: client.dll:0x1131fb0 guess: name (only tested against null)

// A sound event field value: small values are stored in place, larger ones on the heap.
struct SoundEventFieldValue_t { // guess: names
    enum { TYPE_FLOAT = 8 };

    explicit SoundEventFieldValue_t(const float& flDefault) {
        m_nElementSize = sizeof(float);
        m_nType = TYPE_FLOAT;
        m_pHeapData = nullptr;
        m_nSize = sizeof(float);
        memcpy(m_InlineData, &flDefault, sizeof(float));
    }
    ~SoundEventFieldValue_t() {
        if (m_nSize > sizeof(m_InlineData)) {
            g_pMemAlloc->Free(m_pHeapData);
        }
    }
    const void* Data() const {
        if (m_nSize > sizeof(m_InlineData)) {
            return m_pHeapData;
        }
        return m_nSize ? m_InlineData : nullptr;
    }

    uint8_t m_nType;         // +0x00
    uint32_t m_nElementSize; // +0x04
    uint32_t m_nSize;        // +0x08
    union {                  // +0x10
        void* m_pHeapData;
        uint8_t m_InlineData[8];
    };
};
static_assert(sizeof(SoundEventFieldValue_t) == 0x18, "SoundEventFieldValue_t size");

// client.dll:0x86ddb0 (126 B)
void CParticleSystemQuery::TraceAgainstRayTraceEnv(int32_t nEnvironment, const FourRays& rays, __m128 TMin, __m128 TMax,
                                                   RayTracingResult* pResultOut, int32_t nSkipId) const {
    if (nEnvironment >= 0 && nEnvironment < g_RayTraceEnvironments.Count()) {
        g_RayTraceEnvironments[nEnvironment]->Trace4Rays(rays, TMin, TMax, pResultOut, nSkipId, nullptr, 0, nullptr, nullptr);
    }
}

inline PsqSoundEventField_t::PsqSoundEventField_t(const char* pszEvent, const char* pszField, void* pFieldOut) : m_nEventHash(~0u), m_nFieldHash(~0u) {
    ISoundOpSystem* pSoundOpSystem = g_pSoundOpSystem;
    m_nEventHash = pSoundOpSystem->HashSoundEventName(pszEvent);
    m_nFieldHash = pSoundOpSystem->HashSoundOpField(pszField, static_cast<const char*>(pFieldOut));
}

// client.dll:0x86ed30 (135 B)
PsqSoundEventField_t CParticleSystemQuery::FindSoundEventField(const char* pszEvent, const char* pszField, void* pFieldOut) {
    if (g_pSoundEventFieldSource) {
        return PsqSoundEventField_t(pszEvent, pszField, pFieldOut);
    }
    PsqSoundEventField_t none;
    return none;
}

// client.dll:0x86edc0 (204 B)
float CParticleSystemQuery::GetSoundEventFieldFloat(int32_t nField, uint16_t nEvent) {
    if (g_pSoundEventFieldSource) {
        SoundEventFieldValue_t value(0.0f);
        if (g_pSoundOpSystem->GetSoundEventField(nField, &value, nEvent)) {
            return *static_cast<const float*>(value.Data());
        }
    }
    return 0.0f;
}
