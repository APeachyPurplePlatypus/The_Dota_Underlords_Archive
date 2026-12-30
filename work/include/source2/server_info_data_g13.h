#pragma once
// src: RTTI (.?AVCInfoData@@ in server.dll);
//      schema (work/schemas/server.dll.json: CInfoData sizeof 2000 [0x7d0], base CServerOnlyEntity);
//      disasm server.dll:0x43da30 (QueryFloat), 0x43de40 (54 B, QueryVector, Track B legacy src=None rebind);
//      reads frozen source2/server_entities.h read-only.
// Canonical Source 2 CInfoData header (server.dll).

#include <emmintrin.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"

template <typename T>
struct CInfoDataBucket {
    struct Overflow_t {
        Overflow_t* m_pNext;
        __m128 m_Keys[4];
        T m_aValues[16];
    };

    ~CInfoDataBucket() {
        while (m_pOverflow) {
            Overflow_t* pNext = m_pOverflow->m_pNext;
            delete m_pOverflow;
            m_pOverflow = pNext;
        }
        for (int i = 0; i < 4; ++i) {
            m_Keys[i] = _mm_setzero_ps();
        }
        m_pNext = nullptr;
    }

    __m128 m_Keys[4];          // +0x00 (64 B, 4x16B SSE2 lookup)
    T m_aValues[16];           // +0x40
    CInfoDataBucket* m_pNext;
    Overflow_t* m_pOverflow;

    T QueryValue(uint32_t tok, T defaultVal); // Vector specialization: server.dll:0x3c0b60
};
static_assert(sizeof(CInfoDataBucket<float>) == 0x90, "CInfoDataBucket<float> size");
static_assert(sizeof(CInfoDataBucket<int32_t>) == 0x90, "CInfoDataBucket<int32_t> size");
static_assert(sizeof(CInfoDataBucket<Color>) == 0x90, "CInfoDataBucket<Color> size");
static_assert(sizeof(CInfoDataBucket<Vector>) == 0x110, "CInfoDataBucket<Vector> size");
static_assert(sizeof(CInfoDataBucket<const char*>) == 0xd0, "CInfoDataBucket<const char*> size");

class CInfoData : public CServerOnlyEntity {
public:
    CInfoData(); // server.dll:0x43e010
    CInfoDataBucket<float> m_FloatMap;         // +0x440..+0x4d0
    CInfoDataBucket<int32_t> m_IntMap;         // +0x4d0..+0x560
    CInfoDataBucket<Color> m_ColorMap;         // +0x560..+0x5f0
    CInfoDataBucket<Vector> m_VectorMap;       // +0x5f0..+0x700
    CInfoDataBucket<const char*> m_StringMap;  // +0x700..+0x7d0

    // The script-bound queries take the 4-byte CUtlStringToken by value (token in edx: server.dll:0x43de40; m1 REQUEST
    // 2026-11-28; names from the script descriptions "QueryFloat" ... "QueryString" registered by server.dll:0x43e3c0)
    float QueryFloat(CUtlStringToken tok, float flDefault);              // src: server.dll:0x43d640
    int QueryInt(CUtlStringToken tok, int nDefault);                     // src: server.dll:0x43d840
    float QueryNumber(CUtlStringToken tok, float flDefault);             // src: server.dll:0x43da30
    Vector QueryColor(CUtlStringToken tok, const Vector& vDefault);      // src: server.dll:0x43dd20 guess: parameter form (i12b draft)
    Vector QueryVector(CUtlStringToken tok, Vector defaultVal);          // src: server.dll:0x43de40 (54 B)
    const char* QueryString(CUtlStringToken tok, const char* pDefault);  // src: server.dll:0x43de80
};
static_assert(offsetof(CInfoData, m_FloatMap) == 0x440, "CInfoData::m_FloatMap");
static_assert(offsetof(CInfoData, m_IntMap) == 0x4d0, "CInfoData::m_IntMap");
static_assert(offsetof(CInfoData, m_VectorMap) == 0x5f0, "CInfoData::m_VectorMap");
static_assert(offsetof(CInfoData, m_StringMap) == 0x700, "CInfoData::m_StringMap");
static_assert(sizeof(CInfoData) == 2000, "CInfoData size");
