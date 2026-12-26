// src: RTTI .?AVCParticleSystemQuery@@ (client.dll vtable 0xe92620, slot 39); schema C_EnvTimeOfDay2 (sizeof 0x2020)
//   GetTimeOfDayValue (0x86c0c0, 200 B; guess: name): the current value of a named time-of-day key, a colour or a scalar.
#define CLIENT_DLL
#include "../../include/source2/client_entities.h"
#include "../../include/source2/client_particlequery.h"

enum { TIME_OF_DAY_KEY_COUNT = 16, TIME_OF_DAY_FRAME_COUNT = 9 }; // guess: names

struct TimeOfDayKeys_t { // guess: names; schema m_DynamicKeys, 136 bytes
    int32_t m_nFloatKeyCount;                       // +0x00
    int32_t m_nVectorKeyCount;                      // +0x04
    int32_t m_FloatKeys[TIME_OF_DAY_KEY_COUNT];     // +0x08
    int32_t m_VectorKeys[TIME_OF_DAY_KEY_COUNT];    // +0x48
};
static_assert(sizeof(TimeOfDayKeys_t) == 136, "TimeOfDayKeys_t size");

struct TimeOfDayValues_t { // guess: names; one frame of values, 0x118 bytes
    uint8_t m_OpaqueHeader[0x12];                   // +0x00..+0x12 // RULE-EXCEPTION: filler-member, frame header not read here
    bool m_bValid;                                  // +0x12 guess: name (tested and copied by the blend client.dll:0x27b560)
    float m_FloatValues[TIME_OF_DAY_KEY_COUNT];     // +0x14
    CPsqPodVec3 m_VectorValues[TIME_OF_DAY_KEY_COUNT]; // +0x54
    uint32_t m_nReserved114;                        // +0x114
};
static_assert(sizeof(TimeOfDayValues_t) == 0x118, "TimeOfDayValues_t size");

class C_EnvTimeOfDay2 : public C_BaseEntity {
public:
    int32_t FindVectorKey(int32_t nKey) const {
        for (int32_t i = 0; i < TIME_OF_DAY_KEY_COUNT; ++i) {
            if (nKey == m_DynamicKeys.m_VectorKeys[i]) {
                return i;
            }
        }
        return -1;
    }
    int32_t FindFloatKey(int32_t nKey) const {
        for (int32_t i = 0; i < TIME_OF_DAY_KEY_COUNT; ++i) {
            if (nKey == m_DynamicKeys.m_FloatKeys[i]) {
                return i;
            }
        }
        return -1;
    }

    uint8_t m_Outputs[12][40];                                      // +0x4d8 schema m_OnSunrise .. m_OnMidNight
    TimeOfDayKeys_t m_DynamicKeys;                                  // +0x6b8
    uint64_t m_nDynamicValuesHeader;                                // +0x740 guess: extent
    TimeOfDayValues_t m_DynamicValues[TIME_OF_DAY_FRAME_COUNT];     // +0x748
    uint8_t m_OpaqueValuesTail[0x30];                               // +0x1120 // RULE-EXCEPTION: filler-member, end of the schema's 2576-byte m_DynamicValues
    float m_flTimeLastUpdate;                                       // +0x1150
    uint8_t m_OpaqueRuntime[0x4d4];                                 // +0x1154 // RULE-EXCEPTION: filler-member, non-schema runtime state
    TimeOfDayValues_t m_CurrentValues[TIME_OF_DAY_FRAME_COUNT];     // +0x1628
    uint8_t m_OpaqueTail[0x20];                                     // +0x2000 // RULE-EXCEPTION: filler-member, non-schema runtime state
};
static_assert(offsetof(C_EnvTimeOfDay2, m_DynamicKeys) == 1720, "m_DynamicKeys");
static_assert(offsetof(C_EnvTimeOfDay2, m_flTimeLastUpdate) == 4432, "m_flTimeLastUpdate");
static_assert(offsetof(C_EnvTimeOfDay2, m_CurrentValues) == 0x1628, "m_CurrentValues");
static_assert(sizeof(C_EnvTimeOfDay2) == 8224, "C_EnvTimeOfDay2 size");

extern C_EnvTimeOfDay2* g_pEnvTimeOfDay; // src: client.dll:0x1181c48 (set by the constructor client.dll:0x27d060) guess: name

// client.dll:0x86c0c0 (200 B)
CPsqPodVec3 CParticleSystemQuery::GetTimeOfDayValue(int32_t nKey, const CPsqPodVec3& vecDefault) {
    const C_EnvTimeOfDay2* pTimeOfDay = g_pEnvTimeOfDay;
    if (pTimeOfDay) {
        const TimeOfDayValues_t& values = pTimeOfDay->m_CurrentValues[0];
        int32_t nVector = pTimeOfDay->FindVectorKey(nKey);
        if (nVector != -1) {
            return values.m_VectorValues[nVector];
        }
        int32_t nFloat = pTimeOfDay->FindFloatKey(nKey);
        if (nFloat != -1) {
            float flValue = values.m_FloatValues[nFloat];
            return {flValue, flValue, flValue};
        }
    }
    return vecDefault;
}
