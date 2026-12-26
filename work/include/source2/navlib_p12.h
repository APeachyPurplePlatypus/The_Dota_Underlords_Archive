#pragma once
// Standalone Source 2 navlib mesh area registration, spatial grid lookup, polygon edge/height queries,
// ladder shift, 2D polygon simplification, and navlib schema registration declarations.
// src: RTTI (.?AVCNavMesh@@, .?AVCNavPoly@@, .?AVCNavArea@@, .?AVCSchemaRegistration_navlib@@ in server.dll);
//      str ("navlib" at server.dll:0xbc9230);
//      verified against server.dll:0xba6b30 (166 B), 0xba7e10 (121 B), 0xbb3220 (131 B, exact-refs),
//      0xbb33e0 (101 B), 0xbb4140 (206 B), 0xbbae80 (163 B), 0xbc6680 (145 B), 0xbc9230 (229 B).
// Canonical recipe: plain 14.29.30037 --profile valve (0 /d2, 0 /fp:fast; reads navlib_volumes.h & navlib_ext.h read-only).

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <xmmintrin.h>

#include "source2/navlib_volumes.h"
#include "source2/navlib_ext.h"

// ---- 1) CNavMesh::AddNavArea (server.dll:0xba6b30, 166 B) ----

// src: server.dll:0xba6b30 (20-byte packed CUtlHashMap<uint32_t, CNavArea*> node at CNavMesh+0xd0)
#pragma pack(push, 4)
struct NavAreaHashEntry_t {
    uint32_t m_nHash;
    uint32_t m_nKey;
    uint32_t m_nNext;
    CNavArea* m_pArea;
};
#pragma pack(pop)
static_assert(sizeof(NavAreaHashEntry_t) == 20, "NavAreaHashEntry_t size");
static_assert(offsetof(NavAreaHashEntry_t, m_pArea) == 12, "NavAreaHashEntry_t::m_pArea offset");

// src: server.dll:0xba6b30 (spatial grid area insertion view at CNavMesh+0xa0)
struct NavAreaSpatialList_t {
    void AddToTail(CNavArea* pArea);
};

// src: server.dll:0xba6b30 (CUtlHashMap<uint32_t, CNavArea*> view at CNavMesh+0xd0)
struct NavAreaHashMapView_t {
    NavAreaHashEntry_t* m_pEntries;

    int InsertUnchecked(uint32_t nKey, CNavArea* pArea, uint32_t nHash, bool* pbInserted);

    static uint32_t HashKey(uint32_t n) {
        n = (n + 0x7ed55d16u) + (n << 12);
        n = (n ^ 0xc761c23cu) ^ (n >> 19);
        n = (n + 0x165667b1u) + (n << 5);
        n = (n + 0xd3a2646cu) ^ (n << 9);
        n = (n + 0xfd7046c5u) + (n << 3);
        n = (n ^ 0xb55a4f09u) ^ (n >> 16);
        return n;
    }

    void InsertOrReplace(uint32_t nKey, CNavArea* pArea) {
        bool bInserted;
        int nIdx = InsertUnchecked(nKey, pArea, HashKey(nKey), &bInserted);
        if (!bInserted) {
            m_pEntries[nIdx].m_pArea = pArea;
        }
    }
};

// src: RTTI (.?AVCNavMesh@@ in server.dll), server.dll:0xba6b30 (166 B)
class CNavMeshRegistry : public CNavMesh {
public:
    void AddNavArea(CNavArea* pArea); // src: server.dll:0xba6b30 (166 B)
};
static_assert(offsetof(CNavMesh, m_SpatialGrid) == 0xa0, "CNavMesh::m_SpatialGrid offset");
static_assert(offsetof(CNavMesh, m_AreaHashTable) == 0xd0, "CNavMesh::m_AreaHashTable offset");

// ---- 2) CNavSpatialGridLookup::FindAreaAtPos (server.dll:0xba7e10, 121 B) ----

// src: server.dll:0xba7e10 (121 B, spatial grid cell lookup on NavSpatialGridView_t)
struct CNavSpatialGridLookup : public NavSpatialGridView_t {
    CNavArea* LookupCell(int nGridX, int nGridY, float flZ, float flTol) const;
    CNavArea* FindAreaAtPos(const Vector& vPos, float flTol) const; // src: server.dll:0xba7e10 (121 B)
};

// ---- 3 & 4) CNavPoly::GetEdgeLength & GetEdgeNormal2D (server.dll:0xbb3220 131 B exact-refs, 0xbb33e0 101 B) ----

// src: RTTI (.?AVCNavPoly@@ in server.dll), server.dll:0xbb3220 (131 B, exact-refs), 0xbb33e0 (101 B)
class CNavPolyEdgeQueries : public CNavPoly {
public:
    float GetEdgeLength(int nEdge) const;    // src: server.dll:0xbb3220 (131 B, exact-refs)
    Vector GetEdgeNormal2D(int nEdge) const; // src: server.dll:0xbb33e0 (101 B)
};

// ---- 5) CNavPolyHeightQuery::ComputeHeightDifference (server.dll:0xbb4140, 206 B) ----

// src: server.dll:0xbb4140 (component-wise 3-float vector copy for height-difference closest-point query)
struct NavHeightVec3 {
    float x;
    float y;
    float z;

    NavHeightVec3() {}
    NavHeightVec3& operator=(const NavHeightVec3& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};
static_assert(sizeof(NavHeightVec3) == 12, "NavHeightVec3 size");

// src: server.dll:0xbb4140 (206 B, m_vCenter@+0x38, m_nFlags@+0x73 bit 0 = flat/point fast path)
class CNavPolyHeightQuery {
public:
    NavHeightVec3 GetClosestPoint(const NavHeightVec3& vPt) const;
    float ComputeHeightDifference(const CNavPolyHeightQuery* pOther) const; // src: server.dll:0xbb4140 (206 B)

    // RULE-EXCEPTION: filler-member, opaque prefix 0x00..0x38 unread by server.dll:0xbb4140
    uint8_t m_aPrefixOpaque[0x38];
    NavHeightVec3 m_vCenter; // +0x38
    // RULE-EXCEPTION: filler-member, opaque interior 0x44..0x73 unread by server.dll:0xbb4140
    uint8_t m_aInteriorOpaque[0x73 - 0x44];
    uint8_t m_nFlags; // +0x73
};
static_assert(offsetof(CNavPolyHeightQuery, m_vCenter) == 0x38, "CNavPolyHeightQuery::m_vCenter offset");
static_assert(offsetof(CNavPolyHeightQuery, m_nFlags) == 0x73, "CNavPolyHeightQuery::m_nFlags offset");

// ---- 6) CNavArea::ShiftWithLadders (server.dll:0xbbae80, 163 B) ----

// src: server.dll:0xbbae80 (ladder Shift helper on CNavLadder)
class CNavLadderShift : public CNavLadder {
public:
    void Shift(const Vector& vDelta);
};

// src: server.dll:0xbbae80 (163 B, shifts base CNavArea then iterates m_pLadders->m_pLists[0..1])
class CNavAreaLadderShift : public CNavArea {
public:
    void ShiftBase(const Vector& vDelta);
    void ShiftWithLadders(const Vector& vDelta); // src: server.dll:0xbbae80 (163 B)
};

// ---- 7) SimplifyPoly2DToBox (server.dll:0xbc6680, 145 B) ----

// src: server.dll:0xbc6680 (145 B, 2D polygon bounding-box simplification helper)
extern void ComputeNavPolyBounds2D(int nCount, const Vector2D* pPts, Vector2D* pMin, Vector2D* pMax);
int SimplifyPoly2DToBox(int nCount, const Vector2D* pIn, int nMaxVerts, Vector2D* pOut);

// ---- 8) CSchemaRegistration_navlib::ProcessRegistrationPhase (server.dll:0xbc9230, 229 B) ----

// src: server.dll:0xbc9230 (ISchemaSystem slots +0x108/+0x110/+0x118 matching host_systems.h ISchemaSystemHost)
class ISchemaSystemNav {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void RegisterTypeScopeA(const char* pszDll, const char* pszMod, void* pDesc, int nCount, const void* pInfo) = 0; // +0x100 (slot 32)
    virtual void RegisterTypeScopeB(const char* pszDll, const char* pszMod, void* pDesc, int nCount, const void* pInfo) = 0; // +0x108 (slot 33)
    virtual bool RegisterClassBindings(const char* pszDll, const char* pszMod, void* pDesc, int nCount, const void* pInfo, void* pExtra) = 0; // +0x110 (slot 34)
    virtual void FinishRegistration(const void* pInfo) = 0; // +0x118 (slot 35)
};

extern const char* GetNavSchemaDllName();
extern void InitNavSchemaDescriptors();
extern uint8_t g_NavSchemaModuleDesc;
extern const uint8_t g_NavSchemaTypeInfo;
extern const uint8_t g_NavSchemaClassInfo;
extern int g_nNavSchemaRegistrationPhase;

// src: RTTI (.?AVCSchemaRegistration_navlib@@ in server.dll), server.dll:0xbc9230 (229 B, str "navlib")
class CSchemaRegistration_navlib {
public:
    bool ProcessRegistrationPhase(ISchemaSystemNav* pSchema, int nPhase, void* pExtra); // src: server.dll:0xbc9230 (229 B)
};
