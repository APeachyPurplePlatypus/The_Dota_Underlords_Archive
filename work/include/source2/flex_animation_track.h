#pragma once
// src: RTTI (.?AVCFlexAnimationTrack@@ in server.dll & client.dll, sizeof 0xc8);
//      imp:tier0.dll!g_pMemAlloc; disasm server.dll:0xb02de0 & client.dll:0xa37ca0 (236 B, 66 insns, 2-DLL twin).
// Canonical Source 2 CFlexAnimationTrack header (reuses read-only tier0_memalloc.h).

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
// the entity headers require these two before mathlib/vector.h is first included
#ifndef SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#endif
#ifndef SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#endif
#include "source2/curve_data_accessor.h"
#include "source2/mathlib_types.h"
#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

struct CExpressionSample { // public SDK name and members
    float time;
    float value;
    uint16_t selected : 1;
    uint16_t m_curvetype : 15;
};

class CFlexAnimationTrack;
class CChoreoEventController;

extern const Vector2D vec2_origin; // public SDK name. src: server.dll:0x1255748 (two floats, read as a pair)

struct CFlexTrackCurveEdge { // public SDK EdgeInfo_t; the constructor is server.dll:0xb02790
    CFlexTrackCurveEdge() : m_vecZeroPos(vec2_origin), m_nCurveType(0), m_n0a(0x7fff), m_bActive(false) {}

    Vector2D m_vecZeroPos; // +0x00 guess: name; SetEdgeInfo stores the zero value in y
    int16_t m_nCurveType;  // +0x08
    int16_t m_n0a;         // +0x0a guess: unknown second half, 0x7fff by default
    bool m_bActive;        // +0x0c
};
static_assert(sizeof(CFlexTrackCurveEdge) == 0x10, "CFlexTrackCurveEdge size");

struct CFlexTrackCurveData {
    CFlexAnimationTrack* m_pAccessor;  // +0x00 the track (server.dll:0xb0388b)
    CUtlVector<CExpressionSample> m_Samples; // +0x08..+0x20
    CFlexTrackCurveEdge m_EdgeInfo[2]; // +0x20..+0x40
    void* m_pSampleCache;              // +0x40 guess: name

    CFlexTrackCurveData() : m_pAccessor(nullptr), m_pSampleCache(nullptr) {}
    void Clear();                      // src: server.dll:0xb105f0, client.dll
    void Resort(); // public SDK name. src: server.dll:0xb106a0
    void SetEdgeInfo(bool bLeftEdge, int nCurveType, float flZeroPos, bool bActive); // src: server.dll:0xb10a10
    ~CFlexTrackCurveData() {
        Clear();
    }
};
static_assert(sizeof(CFlexTrackCurveData) == 0x48, "CFlexTrackCurveData size");

class CFlexAnimationTrack : public ICurveDataAccessor {
public:
    const char* GetCurveSourceName() const override; // src: server.dll:0xb4800
    int GetLoggingChannel() const override;          // src: server.dll:0xb03ab0
    float GetDuration() override;                    // src: server.dll:0xb03f40
    bool CurveHasEndTime() override;                 // src: server.dll:0xb03b00
    int GetDefaultCurveType() override;              // src: server.dll:0xb03d80
    float GetDefaultCurveValue() override;           // src: server.dll:0xb03d90
    virtual ~CFlexAnimationTrack() {}  // slot 6. src: server.dll:0xb02de0, client.dll:0xa37ca0 (scalar deleting dtor, 236 B)

    // Member names: public SDK CFlexAnimationTrack
    CUtlString m_sName;                 // +0x08
    CChoreoEventController* m_pEvent;   // +0x10
    float m_flMin;                      // +0x18
    float m_flMax;                      // +0x1c
    CFlexTrackCurveData m_Curves[2];    // +0x20..+0xb0
    int m_nFlexControllerIndex[2];      // +0xb0
    int m_nFlexControllerIndexRaw[2];   // +0xb8
    bool m_bActive : 1;                 // +0xc0
    bool m_bCombo : 1;
    bool m_bServerSide : 1;

    void Resort(); // public SDK name
    explicit CFlexAnimationTrack(CChoreoEventController* pEvent); // expanded in CChoreoEvent::AddTrack (server.dll:0xb037f0)
    CFlexAnimationTrack();
};
static_assert(offsetof(CFlexAnimationTrack, m_sName) == 0x08, "CFlexAnimationTrack::m_sName offset");
static_assert(offsetof(CFlexAnimationTrack, m_Curves) == 0x20, "CFlexAnimationTrack::m_Curves offset");
static_assert(sizeof(CFlexAnimationTrack) == 0xc8, "CFlexAnimationTrack size");
