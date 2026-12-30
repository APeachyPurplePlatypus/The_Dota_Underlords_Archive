#pragma once
// Shared Source 2 navlib volume, polygon, ladder, and activity save/restore declarations.
// src: RTTI (??_7CNavVolume@@6B@, ??_7CNavVolumeSphere@@6B@, ??_7CNavVolumeSphericalShell@@6B@,
//            ??_7CNavPoly@@6B@, ??_7CNavArea@@6B@, ??_7CNavMesh@@6B@, ??_7CActivityDataOps@@6B@);
//      str ("NavSystem", "NavStepHeight", "maps\\%s.vpk", "ACT_INVALID").
// Canonical recipe: plain 14.29.30037 --profile valve (0 /d2, 0 /fp:fast).

#include <stddef.h>
#include <stdint.h>
#include "source2/mathlib_types.h"
#include "source2/tier1/utlvector.h"

class CUtlBuffer; // tier1/utlbuffer.h
class CUtlString; // tier1/utlstring.h

// src: server.dll:0xbbade0, 0xbbad90, 0xbba500 (8-byte non-POD bitmask returned by CNavPoly::GetSerializableAttributeMask via sret)
struct CNavAttrMask {
    uint64_t m_nBits;
    CNavAttrMask() : m_nBits(0) {}
};
static_assert(sizeof(CNavAttrMask) == 8, "CNavAttrMask size");

// src: server.dll:0xbb86f0; guess: name (maps a single nav attribute bit to its string name)
const char* NavAttributeBitToString(uint64_t nBit);

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...); // src: imp:tier0.dll!V_snprintf
}

// src: server.dll:0xbaf077 (`0xff3232fa` RGBA color32 struct)
struct NavColor32_t {
    uint8_t r, g, b, a;
};
static_assert(sizeof(NavColor32_t) == 4, "NavColor32_t size");

// src: server.dll:0xbad902 (CNavVolumeSphere copies global vec3_origin component-wise)
struct NavVector3 {
    float x, y, z;
    NavVector3() {}
    NavVector3(const NavVector3& other) : x(other.x), y(other.y), z(other.z) {}
    NavVector3& operator=(const NavVector3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
static_assert(sizeof(NavVector3) == 12, "NavVector3 size");

// src: server.dll:0x12557a0 (.data global origin vector for navlib)
extern NavVector3 g_vNavVec3Origin;

// src: public Source 2 SDK mathlib AABB_t (box read as mins +0x00 / maxs +0x0c by server.dll:0xbadcd0)
struct AABB_t {
    Vector m_vMinBounds;
    Vector m_vMaxBounds;
};

class CNavMesh;
class CNavLadder;
class CNavArea;

enum { NAV_MESH_STAIRS = 0x1000 }; // public Source SDK nav.h NavAttributeType; server.dll:0x9f8fae
enum { TEAM_ANY = -1 };            // public Source SDK shareddefs.h

// public Source SDK nav.h
enum NavErrorType {
    NAV_OK = 0,
    NAV_CANT_ACCESS_FILE,
    NAV_INVALID_FILE,
    NAV_BAD_FILE_VERSION,
    NAV_FILE_OUT_OF_DATE,
    NAV_CORRUPT_DATA,
    NAV_OUT_OF_MEMORY,
};

// public Source SDK nav.h
enum NavDirType { NORTH = 0, EAST = 1, SOUTH = 2, WEST = 3, NUM_DIRECTIONS };
inline NavDirType OppositeDirection(NavDirType dir) { return static_cast<NavDirType>((dir + 2) % NUM_DIRECTIONS); } // server.dll:0x9e1d51; the SDK has a switch

// src: server.dll:0xbb0800 (polygon projection helper called by CNavPoly::ProjectPoint 0xbb43c0)
extern void NavPolyProjectHelper(int nVertCount, const Vector* pVerts, const void* pIn, int nZero, bool bFlag, void* pOut, void* pExtra);

struct Extent; // nav_extent.h

// src: RTTI CNavPoly (server.dll:0xbb12c0 ctor, 0xbb23a0 IsPointInside, 0xbb2400 ContainsPoly, 0xbb43c0 ProjectPoint)
class CNavPoly {
public:
    CNavPoly();
    void UpdateBounds(); // src: guess - recompute polygon geometry, server.dll:0xbb26f0
    void Build(const Vector& vNW, const Vector& vNE, const Vector& vSE, const Vector& vSW); // src: server.dll:0xbb5710; guess: name (sets m_nVertCount = 4 and m_aVerts[0..3])
    virtual void OnDestroy();                                       // slot 0 (+0x00): server.dll:0xbba260 on CNavArea
    virtual ~CNavPoly();                                            // slot 1 (+0x08): server.dll:0xbb87f0 on CNavArea
    virtual void RemapPlace(const CUtlVector<int>& placeMap);       // slot 2 (+0x10): server.dll:0xbbabe0; guess: name
    virtual void UpdateBlocked(bool bForce = false);                // slot 3 (+0x18): server.dll:0xbbbdc0; public Source SDK name
    virtual CNavAttrMask GetSerializableAttributeMask();            // slot 4 (+0x20): server.dll:0x9dcf50; guess: name

    bool Contains2D(const Vector& pos, float flTol) const; // src: server.dll:0xbb4880
    float GetZ(float x, float y) const;                    // src: server.dll:0xbb3d60

    float GetMaxVertexDistance() const;                    // src: server.dll:0xbb1520 (430 B, 4 chunks); guess: name
    float GetDistSqrToPoint(const Vector& pos) const;      // src: server.dll:0xbb1a50 (507 B, 3 chunks); guess: name
    void ComputeCenter();                                  // src: server.dll:0xbb1c50 (840 B, 3 chunks); guess: name
    void ComputePlane();                                   // src: server.dll:0xbb1fa0; guess: name
    int GetClosestCorner2D(const Vector2D& pos) const;     // src: server.dll:0xbb24b0 (572 B, 3 chunks); guess: name
    float GetMaxCornerDist2DSqr(const Vector& pos) const;  // src: server.dll:0xbb3450 (379 B, 1 chunk); guess: name
    bool Contains2DWithHullMask(const Vector& pos, const uint8_t* pMask, float flTol) const; // src: server.dll:0xbb49e0 (368 B, 1 chunk); guess: name

    bool IsPointInside(const Vector& pos) const;           // src: server.dll:0xbb23a0 (85 B)
    bool ContainsPoly(const CNavPoly* pOther) const;       // src: server.dll:0xbb2400 (161 B)
    void ProjectPoint(const void* pIn, bool bFlag, void* pOut) const; // src: server.dll:0xbb43c0 (50 B)
    void Save(CUtlBuffer& fileBuffer) const;               // src: server.dll:0xbb55f0 (288 B) guess: name
    float GetEdgeLength(int nEdge) const;                  // src: server.dll:0xbb3220 (131 B; the recorded row carries the stand-in name CNavPolyEdgeQueries::GetEdgeLength of navlib_p12.h)

    Vector GetClosestPoint(const Vector& pos) const; // src: server.dll:0xbb2d90; guess: name (SDK CNavArea::GetClosestPointOnArea)
    Vector GetCenter() const { return m_center; } // SDK name; by value (server.dll:0x9e05da, 0x9de620)

    Vector m_aVerts[4];  // +0x08
    Vector m_center;     // +0x38 SDK name
    Vector m_vUnknown44; // +0x44
    Vector m_vBoundsMin; // +0x50 FLT_MAX in the constructor. guess: name
    Vector m_vBoundsMax; // +0x5c -FLT_MAX in the constructor. guess: name
    float m_flArea;      // +0x68
    int8_t m_nVertCount; // +0x6c
    uint8_t m_nHull;     // +0x6d the hull size the area is for (server.dll:0x9f7333, command nav_delete_all_hull). guess: name
    int16_t m_nHullIndex; // +0x6e (server.dll:0xbb4210)
    uint16_t m_nHullFlags; // +0x70 (server.dll:0xbb12c0)
    bool m_bInGrid;        // +0x72 (server.dll:0xbab2d0)
    uint8_t m_nFlags;      // +0x73 (server.dll:0xbb4140)
    uint32_t m_nAreaFlags74; // +0x74
};
static_assert(offsetof(CNavPoly, m_bInGrid) == 0x72, "CNavPoly::m_bInGrid offset");
static_assert(offsetof(CNavPoly, m_nVertCount) == 0x6c, "CNavPoly::m_nVertCount offset");
static_assert(sizeof(CNavPoly) == 0x78, "CNavPoly size");

// src: server.dll:0xbb13c0 (ComputeCrossingPoint), 0xbb2290 (ComputeEdgeClosestPoints), 0xa37820 (CPathData::OptimizeSegment)
struct NavPortalSegment {
    Vector m_vStart;  // +0x00
    Vector m_vEnd;    // +0x0c
    float m_flDist2D; // +0x18

    Vector ComputeCrossingPoint(const Vector& vFrom, const Vector& vTo) const; // server.dll:0xbb13c0
};
static_assert(sizeof(NavPortalSegment) == 0x1c, "NavPortalSegment size");

// src: server.dll:0xa21800 (CNavObstacleRegistry::OnObstacleRemoved clears m_nBlocked at +0x09), 0xbba200 (adjacency list at CNavArea+0xb0)
struct NavConnect_t {
    union {
        CNavArea* m_pArea; // +0x00
        uint32_t m_nID;    // +0x00 (unresolved area ID before PostLoad; public Source SDK NavConnect)
    };
    int8_t m_nEdge;       // +0x08
    uint8_t m_nBlocked;   // +0x09; guess: name
};
static_assert(sizeof(NavConnect_t) == 0x10, "NavConnect_t size");

// src: server.dll:0xbba200, 0xa21800 (area directional adjacency list at CNavArea+0xb0)
struct NavConnectList_t {
    uint32_t m_nCount;
    uint32_t m_nReserved;
    union {
        CNavArea* m_aAreas[1];
        NavConnect_t m_aConnects[1];
    };

    NavConnect_t* begin() { return m_aConnects; }
    NavConnect_t* end() { return m_aConnects + (this ? static_cast<int>(m_nCount) : 0); }
    uint32_t Count() const { return this ? m_nCount : 0; }
};

// src: server.dll:0xbc2439 (unresolved ladder ID before PostLoad; public Source SDK NavLadderConnect)
union NavLadderConnect_t {
    CNavLadder* m_pLadder;
    uint32_t m_nID;
};
static_assert(sizeof(NavLadderConnect_t) == 8, "NavLadderConnect_t size");

// src: server.dll:0xbbab20 (area ladder connection list at CNavArea+0x90)
struct NavLadderList_t {
    uint32_t m_nCount;
    uint32_t m_nReserved;
    union {
        CNavLadder* m_aLadders[1];
        NavLadderConnect_t m_aConnects[1];
    };

    NavLadderConnect_t* begin() { return m_aConnects; }
    NavLadderConnect_t* end() { return m_aConnects + (this ? static_cast<int>(m_nCount) : 0); }
};

// src: server.dll:0xbbab20 (up/down ladder connection array pair at CNavArea+0x90)
struct NavLadderLists_t {
    NavLadderList_t* m_pLists[2];
};

// src: server.dll:0x113601c (.data next unique ID counter incremented by CNavArea::CNavArea 0xbb8730)
extern uint32_t g_nNavAreaNextID;

// src: RTTI CNavArea (server.dll:0xc794f8 vtable, 0xbb8730 ctor, 0xbb5100 OverlapsSphere, 0xbba0f0 DisconnectLadder, 0xbbab20 IsConnectedToLadder, 0xbc2360 PostLoad)
class CNavArea : public CNavPoly {
public:
    virtual void OnAreaPreSave();                                                                // +0x28 (slot 5, server.dll:0x095180); guess: name
    virtual bool HasCustomData() const;                                                          // +0x30 (slot 6, server.dll:0x095270); guess: name
    virtual void Save(CUtlBuffer& fileBuffer) const;                                             // +0x38 (slot 7, server.dll:0xbc3bf0); public Source SDK name
    virtual NavErrorType Load(CUtlBuffer& fileBuffer, uint32_t nVersion, uint32_t nSubVersion);  // +0x40 (slot 8, server.dll:0xbbffb0); public Source SDK name
    virtual NavErrorType PostLoad(CNavMesh* pNavMesh);                                           // +0x48 (slot 9, server.dll:0xbc2360); str "CNavArea::PostLoad"
    virtual void SaveAttributes(void* pUnused, void* pKV);                                       // +0x50 (slot 10, server.dll:0xbbade0)
    virtual void LoadAttributes(void* pUnused, void* pKV);                                       // +0x58 (slot 11, server.dll:0xbbad90)
    virtual void PrintDebugInfo() const;                                                         // +0x60 (slot 12, server.dll:0xbbf720)
    virtual void OnAreaAddedToGrid();                                                            // +0x68 (slot 13, noop); guess: name
    virtual void OnAreaRemovedFromGrid();                                                        // +0x70 (slot 14, noop); guess: name
    virtual void OnAreaSplit();                                                                  // +0x78 (slot 15, noop); guess: name
    virtual void OnAreaMerged();                                                                 // +0x80 (slot 16, noop); guess: name
    virtual void OnAreaShifted();                                                                // +0x88 (slot 17, noop); guess: name
    virtual void OnConnectionsChanged();                                                         // +0x90 (slot 18, noop); guess: name
    virtual void OnAttributesChanged();                                                          // +0x98 (slot 19, noop); guess: name
    virtual void RemoveInvalidConnections();                                                     // +0xa0 (slot 20, server.dll:0xbbac00); guess: name

    CNavArea();                                                           // src: server.dll:0xbb8730 (179 B)
    bool IsValid() const;                                                 // src: server.dll:0xbbabb0 (m_nBlockFlags != -1); guess: name
    NavLadderList_t** GetLadderList(int nDir) { return m_pLadders ? &m_pLadders->m_pLists[nDir] : nullptr; } // src: server.dll:0xbc23f0; guess: name
    void Reset();                                                         // src: server.dll:0xbbbbd0
    bool IsOverlapping(const Extent& extent) const;                       // src: server.dll:0xbb44f0 (910 B); public Source SDK name
    bool OverlapsSphere(const NavVector3& vCenter, float flRadius) const; // src: server.dll:0xbb5100
    void DisconnectLadder(CNavLadder* pLadder);                           // src: server.dll:0xbba0f0
    // SDK names, public Source SDK nav_area.h and nav_area.cpp
    bool IsBlocked(int teamID, bool ignoreNavBlockers = false) const;     // src: server.dll:0xbba840
    bool HasAvoidanceObstacle(float maxObstructionHeight) const { return m_avoidanceObstacleHeight > maxObstructionHeight; }
    uint64_t GetAttributes() const { return m_nAttributeFlags; }
    bool HasAttributes(uint64_t bits) const { return (m_nAttributeFlags & bits) != 0; }
    void SetAttributes(uint64_t bits) { m_nAttributeFlags = bits; }
    // Splits the area at a plane and returns the number of areas; ppNewAreas receives them if it is not null.
    // src: server.dll:0xbbaf30; guess: names of the function and the parameters
    int SplitByPlane(CNavMesh* pNavMesh, const Vector& normal, float distance, bool bDestroyOriginal, CNavArea** ppNewAreas, bool bUnknown);
    uint32_t GetID() const { return m_nID; }
    bool IsConnectedToLadder(const CNavLadder* pLadder, int nDir) const;  // src: server.dll:0xbbab20 (138 B, exact-refs)
    // src: guess - server.dll:0xbba500 (618 B, vtable slot 24; collects serializable nav attribute key/value pairs)
    void CollectAttributes(void* pUnused, CUtlVector<CUtlString>& vecKeys, CUtlVector<CUtlString>& vecVals);
    // src: server.dll:0xbb2290 (ComputeEdgeClosestPoints), called by server.dll:0xa37820 (CPathData::OptimizeSegment); guess: name
    void ComputePortal(const CNavArea* pOther, int nEdge, int nOtherEdge, NavPortalSegment* pOut) const;
    // src: server.dll:0xa21800 (inlined in CNavObstacleRegistry::OnObstacleRemoved); guess: name
    NavConnect_t* FindConnect(int nFromEdge, CNavArea* pToArea, int nToEdge) {
        NavConnect_t* pFound = nullptr;
        for (NavConnect_t& entry : *m_pConnect[nFromEdge]) {
            if (entry.m_pArea == pToArea && entry.m_nEdge == nToEdge) {
                pFound = &entry;
                break;
            }
        }
        if (!pFound) {
            for (NavConnect_t& entry : *m_pConnect[nFromEdge + 4]) {
                if (entry.m_pArea == pToArea && entry.m_nEdge == nToEdge) {
                    pFound = &entry;
                    break;
                }
            }
        }
        return pFound;
    }

    uint32_t m_nBlockFlags;          // +0x78 (-1 in ctor)
    uint32_t m_nID;                  // +0x7c (assigned from g_nNavAreaNextID++)
    uint32_t m_nPlace;               // +0x80 (-1 in ctor)
    uint32_t m_nAreaState84;         // +0x84 (0 in ctor)
    uint64_t m_nAttributeFlags;      // +0x88 (0 in ctor)
    NavLadderLists_t* m_pLadders;    // +0x90 (0 in ctor)
    void* m_pHidingSpots;            // +0x98 (0 in ctor)
    uint64_t m_nSearchStateA0;       // +0xa0
    uint32_t m_nSearchStateA8;       // +0xa8
    uint8_t m_nUnknownAC;            // +0xac (0 in ctor)
    uint8_t m_avoidanceObstacleHeight; // +0xad (0 in ctor) SDK name; compared with the step height in server.dll:0x9f8db0
    uint8_t m_nOpenListMarker;       // +0xae (0xff in ctor)
    uint8_t m_bInOpenList : 1;       // +0xaf bits 0..3 cleared in ctor
    uint8_t m_bBlocked : 1;
    uint8_t m_bDamaging : 1;
    uint8_t m_bMarked : 1;
    uint8_t m_nReservedBits : 4;
    NavConnectList_t* m_pConnect[8]; // +0xb0..+0xf0 (0 in ctor)
};
static_assert(offsetof(CNavArea, m_nID) == 0x7c, "CNavArea::m_nID offset");
static_assert(offsetof(CNavArea, m_pLadders) == 0x90, "CNavArea::m_pLadders offset");
static_assert(offsetof(CNavArea, m_pConnect) == 0xb0, "CNavArea::m_pConnect offset");
static_assert(sizeof(CNavArea) == 0xf0, "CNavArea size");

// src: server.dll:0x125a1c0 (navlib debug overlay interface, vfn +0x08 AddSphereOverlay, +0x10 AddBoxOverlay)
class INavDebugOverlay {
public:
    virtual ~INavDebugOverlay();
    virtual void AddSphereOverlay(const NavVector3& vCenter, float flRadius, int r, int g, int b, int a, bool bNoDepthTest, float flDuration); // +0x08
    virtual void AddBoxOverlay(const Vector& vMin, const Vector& vMax, int r, int g, int b, int a, bool bNoDepthTest, float flDuration);       // +0x10
};
extern INavDebugOverlay* g_pNavDebugOverlay; // src: server.dll:0x125a1c0

// src: server.dll:0x125a1c8 (navlib area debug draw interface, vfn +0x08 DrawArea)
class INavAreaDebugDraw {
public:
    virtual ~INavAreaDebugDraw();
    virtual void DrawArea(const CNavArea* pArea, NavColor32_t color, float flDuration, int nMode, const NavVector3* pvOffset, float flHeight); // +0x08
};
extern INavAreaDebugDraw* g_pNavAreaDebugDraw; // src: server.dll:0x125a1c8

// src: server.dll:0xbaf070 (85 B, called by CNavVolumeSphere/SphericalShell::ContainsArea)
void DrawNavAreaDebug(const CNavArea* pArea);

// src: server.dll:0xbadf80 (std::function<bool(const CNavArea*)> _Func_base interface, vfn +0x20 _Delete_this)
class INavAreaPredicateImpl {
public:
    virtual void Copy(void* pWhere);
    virtual void Move(void* pWhere);
    virtual bool DoCall(const CNavArea* pArea);
    virtual const void* GetTypeInfo();
    virtual void DeleteThis(bool bDealloc); // +0x20
};

// src: server.dll:0xbadf80 (MSVC 64B std::function small-buffer storage at CNavVolume+0x30)
struct NavAreaPredicateFunc_t {
    uint64_t m_aSmallStorage[7];
    INavAreaPredicateImpl* m_pImpl; // +0x38
};
static_assert(sizeof(NavAreaPredicateFunc_t) == 0x40, "NavAreaPredicateFunc_t size");

// src: server.dll:0xbaf5c0 (NavAreaFilter_t embedded at CNavVolume+0x20)
struct NavAreaFilter_t {
    uint64_t m_nIncludeMask;         // +0x00 (+0x20)
    uint64_t m_nExcludeMask;         // +0x08 (+0x28)
    NavAreaPredicateFunc_t m_fnPred; // +0x10 (+0x30..+0x70)
    bool m_bDebugDraw;               // +0x50 (+0x70)

    bool Passes(const CNavArea* pArea) const; // src: server.dll:0xbaf5c0
};
static_assert(sizeof(NavAreaFilter_t) == 0x58, "NavAreaFilter_t size");

// src: RTTI CNavVolume (server.dll:0xc791f8 vtable, 0xbade80 ctor, sizeof == 0x78)
class CNavVolume {
public:
    virtual ~CNavVolume();                  // +0x00
    virtual void Release();                 // +0x08
    virtual void Rebuild();                 // +0x10
    virtual void GetBounds(void* pBounds) const; // +0x18
    virtual bool ContainsPoint(const Vector& vPos) const; // +0x20
    virtual bool ContainsArea(const CNavArea* pArea) const; // +0x28
    virtual void CollectAreas(void* pOut) const; // +0x30
    virtual CNavArea* GetRandomArea() const; // +0x38
    virtual bool IntersectsBox(const AABB_t& box) const; // +0x40 guess: name (was the placeholder guess IsEmpty; no caller). CNavVolumeSphericalShell override server.dll:0xbadcd0 tests a mins / maxs box against the shell
    virtual void Reset();                   // +0x48
    virtual void Draw(float flDuration) const; // +0x50

    CNavVolume(CNavMesh* pMesh, uint32_t nFlags); // src: server.dll:0xbade80
    bool PassesFilter(const CNavArea* pArea) const; // src: server.dll:0xa55a60 (35 B); guess: name. True when the volume has no filter or the filter passes the area (callers 0xbafa76, 0xbafed9, CNavVolumeAll::GetRandomArea 0xbb0379)

    CNavMesh* m_pNavMesh;      // +0x08
    uint32_t m_nFlags;         // +0x10
    uint32_t m_nSearchLimit;   // +0x14 (= 0x1000)
    int m_nDebugLevel;         // +0x18
    bool m_bHasFilter;         // +0x1c
    NavAreaFilter_t m_Filter;  // +0x20..+0x78
};
static_assert(sizeof(CNavVolume) == 0x78, "CNavVolume size");

// src: RTTI CNavVolumeSphere (server.dll:0xc79258 vtable, 0xbaf1b0 Draw, sizeof == 0x88)
class CNavVolumeSphere : public CNavVolume {
public:
    CNavVolumeSphere(CNavMesh* pMesh, uint32_t nFlags)
        : CNavVolume(pMesh, nFlags)
    {
        SetSphere(g_vNavVec3Origin, 0.0f);
    }

    void SetSphere(const NavVector3& vCenter, float flRadius) {
        m_vCenter = vCenter;
        m_flRadius = flRadius;
        Rebuild();
    }

    void Draw(float flDuration) const override; // src: server.dll:0xbaf1b0 (84 B)

    NavVector3 m_vCenter; // +0x78
    float m_flRadius;     // +0x84
};
static_assert(sizeof(CNavVolumeSphere) == 0x88, "CNavVolumeSphere size");

// src: schema (work/schemas/server.dll.json CNavVolumeSphericalShell, size 144, field m_flRadiusInner@136);
//      RTTI CNavVolumeSphericalShell (server.dll:0xc792b8 vtable, 0xbad8e0 ctor, 0xbadb00 ContainsArea, 0xbaf210 Draw)
class CNavVolumeSphericalShell : public CNavVolumeSphere {
public:
    CNavVolumeSphericalShell(CNavMesh* pMesh, uint32_t nFlags, const NavVector3& vCenter, float flOuterRadius, float flInnerRadius); // src: server.dll:0xbad8e0 (173 B)

    void SetShell(const NavVector3& vCenter, float flOuterRadius, float flInnerRadius) {
        m_vCenter.x = vCenter.x;
        m_vCenter.y = vCenter.y;
        m_vCenter.z = vCenter.z;
        m_flRadius = flOuterRadius;
        m_flRadiusInner = flInnerRadius;
        Rebuild();
    }

    bool ContainsArea(const CNavArea* pArea) const override; // src: server.dll:0xbadb00 (162 B)
    void Draw(float flDuration) const override;              // src: server.dll:0xbaf210 (173 B, 2 chunks)
    bool IntersectsBox(const AABB_t& box) const override;   // src: server.dll:0xbadcd0 (394 B, vtable slot 8)

    float m_flRadiusInner; // +0x88 (schema offset 136)
};
static_assert(offsetof(CNavVolumeSphericalShell, m_flRadiusInner) == 136, "CNavVolumeSphericalShell::m_flRadiusInner");
static_assert(sizeof(CNavVolumeSphericalShell) == 0x90, "CNavVolumeSphericalShell size");

// ---- CNavPoly, CNavLadder, NavStepHeight, and CNavMesh utility types ----

// src: server.dll:0x1135ff8 (initialized by InitNavStepHeight 0xbb8400, read by CNavPoly::IsPointInside 0xbb23a0)
extern float g_flNavStepHeight;
extern bool g_bNavStepHeightInitialized;

// src: server.dll:0xbe03b0, 0xbe0910 (KeyValues lookup in InitNavStepHeight 0xbb8400)
class CNavConfigKV {
public:
    CNavConfigKV* FindKey(const char* pszKeyName, bool bCreate = false); // src: server.dll:0xbe03b0
    float GetFloat(const char* pszKeyName, float flDefault = 0.0f);      // src: server.dll:0xbe0910
};

// src: server.dll:0xbb8400 (81 B, str "NavSystem", "NavStepHeight")
void InitNavStepHeight(CNavConfigKV* pGameInfo);

// The interface of the nav mesh editor. src: RTTI .?AVINavEditor@@ (base of .?AVCNavEditor@@, vtable server.dll:0xfac5f8); the names of the
// slots are guesses, see CNavEditor in server_nav_editor.h
class __declspec(novtable) INavEditor {
public:
    virtual void Destroy();            // +0x00, server.dll:0x9ee1e0 (deletes the editor instance; guess: name)
    virtual void Update();             // +0x08
    virtual void RemoveInvalidAreas(); // +0x10
    virtual void EditorSlot3();        // +0x18
    virtual void EditorSlot4();        // +0x20
    virtual void ClearEditState();     // +0x28, called at server.dll:0xba7d30 and 0xbaba90 when areas or ladders go away
    virtual void ClearAreas();         // +0x30
    virtual void ClearLadders();       // +0x38
    virtual void ClearMarked();        // +0x40
};

// src: server.dll:0xbbdb00 (place provider at CNavMesh+0x40, vfn +0x18 GetLadderPlace)
class INavPlaceProvider {
public:
    virtual ~INavPlaceProvider();
    virtual void OnMeshLoaded();
    virtual void OnMeshReleased();
    virtual int GetLadderPlace(CNavLadder* pLadder); // +0x18
};

// src: RTTI (.?AVINavPhysicsInterface@@ / .?AVCNavPhysicsInterface@@); server.dll:0x9dd620..0x9ddb10, 0xbc237f
class INavPhysicsInterface {
public:
    virtual void TraceLine(const Vector& vStart, const Vector& vEnd, uint64_t nMask, void* pFilter, void* pTrace); // +0x00 (slot 0: 0x9dd620)
    virtual void TraceLineEx(const Vector& vStart, const Vector& vEnd, uint64_t nMask, void* pFilter, void* pTrace); // +0x08 (slot 1: 0x9dd480)
    virtual void TraceBox(const Vector& vStart, const Vector& vEnd, const Vector& vMins, const Vector& vMaxs, uint64_t nMask, void* pFilter, void* pTrace); // +0x10 (slot 2: 0x9dd970)
    virtual void TraceHull(const Vector& vStart, const Vector& vEnd, const Vector& vMins, const Vector& vMaxs, uint64_t nMask, void* pFilter, void* pTrace); // +0x18 (slot 3: 0x9dd6e0)
    virtual uint64_t GetPointContents(const Vector& vPos, uint64_t nMask) const; // +0x20 (slot 4: 0x9ddb10 -> 0x752740)
};

// src: server.dll:0xba6130, 0xbab760, 0xbaba90, 0xbab9e0 (mesh listener at CNavMesh+0x30; implemented by CNavObstructionManager)
class __declspec(novtable) INavMeshListener {
public:
    virtual void UpdateObstructions() = 0;                           // +0x00
    virtual void OnMeshReset() = 0;                                  // +0x08
    virtual void ResetAndAddObstacles() = 0;                         // +0x10
    virtual void ResetAndClear() = 0;                                // +0x18
    virtual void ResetObstructionTimer() = 0;                        // +0x20
    virtual void ResetLinksAndBlocks() = 0;                          // +0x28
    virtual void OnAreasRemoved(int nCount, CNavArea** ppAreas) = 0; // +0x30
    virtual void OnAreaIndexMoved(int nOldIndex, int nNewIndex) = 0; // +0x38
};

// src: server.dll:0xba6b30 (spatial grid subobject at CNavMesh+0xa0)
struct NavMeshSpatialGrid_t {
    int WorldToGridX(float wx) const { return ClampToGrid(static_cast<int>((wx - m_flMinX) / m_flCellSize), m_nGridSizeX - 1); }
    int WorldToGridY(float wy) const { return ClampToGrid(static_cast<int>((wy - m_flMinY) / m_flCellSize), m_nGridSizeY - 1); }
    // The cell of a grid position; positions outside give the nearest cell.
    const CUtlVector<CNavArea*>& GetCell(int x, int y) const {
        return m_grid[ClampToGrid(x, m_nGridSizeX - 1) + ClampToGrid(y, m_nGridSizeY - 1) * m_nGridSizeX];
    }

    CUtlVector<CUtlVector<CNavArea*> > m_grid; // +0x00
    float m_flCellSize;                        // +0x18
    int m_nGridSizeX;                          // +0x1c
    int m_nGridSizeY;                          // +0x20
    float m_flMinX;                            // +0x24
    float m_flMinY;                            // +0x28

private:
    static int ClampToGrid(int n, int nLast) {
        if (n < 0)
            return 0;
        return n > nLast ? nLast : n;
    }
};
static_assert(sizeof(NavMeshSpatialGrid_t) == 0x30, "NavMeshSpatialGrid_t size");

// src: server.dll:0xba6130 (ctor), 0xba6b30, 0xba9360 (area ID CUtlHashtable at CNavMesh+0xd0..+0xf0, sizeof == 0x20:
//      m_pEntries@0x00, m_nTableSize@0x08, m_nHashMask@0x0c, m_nUsedCount@0x10, m_nMinSize@0x14=0x20, m_bAllowDupes@0x18)
struct NavMeshAreaHashTable_t {
    void* m_pEntries;
    int m_nTableSize;
    int m_nHashMask;
    int m_nUsedCount;
    int m_nMinSize;
    bool m_bAllowDupes;
};
static_assert(sizeof(NavMeshAreaHashTable_t) == 0x20, "NavMeshAreaHashTable_t size");

// src: server.dll:0xbbf110 (place name slice passed from CNavMesh+0x80 into PlaceDirectory::Save); guess: name
struct NavPlaceNames_t {
    const char** m_ppNames; // +0x00
    uint32_t m_nCount;      // +0x08
};

// src: server.dll:0xbbf110 (459 B, 5 chunks); public Source SDK nav_mesh.h PlaceDirectory
class PlaceDirectory {
public:
    void Save(const NavPlaceNames_t* pPlaces, CUtlBuffer& fileBuffer) const;

    CUtlVector<int> m_directory; // +0x00
    bool m_hasUnnamedAreas;      // +0x18
};

// A set of areas without duplicates. src: public Source SDK 2013 nav_mesh.h NavAreaVector; guess: class name
// guess: name. The vector is a member and not the base: with a base the loop of server.dll:0x9dcf80 and 0x9dfda0 has one counter less.
class NavAreaSet {
public:
    void Add(CNavArea* pArea); // src: server.dll:0x9dcf80 (public Source SDK CNavMesh::AddToSelectedSet)
    bool IsInSet(CNavArea* pArea) const { return m_areas.Find(pArea) != m_areas.InvalidIndex(); } // public Source SDK CNavMesh::IsInSelectedSet; server.dll:0x9dfda0

    CUtlVector<CNavArea*> m_areas; // +0x00
};

// src: str "CNavGenParams"; server.dll:0xbbcad7..0xbbcdc7 reads the quoted keys of the KeyValues "NavSystem" into it
struct CNavGenParams {
    int32_t m_nVersion;                         // +0x00
    float m_flTileSize;                         // +0x04 ("NavTileSize")
    float m_flCellSize;                         // +0x08 ("NavCellSize")
    float m_flCellHeight;                       // +0x0c ("NavCellHeight")
    int32_t m_nMinRegionSize;                   // +0x10 ("NavRegionMinSize")
    int32_t m_nMergedRegionSize;                // +0x14 ("NavRegionMergeSize")
    float m_flDetailSampleDistance;             // +0x18 ("NavDetailSampleDistance")
    float m_flDetailSampleMaxError;             // +0x1c ("NavDetailSampleMaxError")
    int32_t m_nMaxEdgeLength;                   // +0x20 ("NavEdgeMaxLen")
    float m_flMaxEdgeError;                     // +0x24 ("NavEdgeMaxError")
    int32_t m_nVertsPerPoly;                    // +0x28 ("NavVertsPerPoly")
    float m_flSmallAreaOnEdgeRemovalSize;       // +0x2c ("NavSmallAreaOnEdgeRemovalSize")
    int32_t m_nHullCount;                       // +0x30 ("NavAgentNumHulls")
    float m_flHullRadius[3];                    // +0x34 ("NavAgentRadius_%d")
    float m_flHullHeight[3];                    // +0x40 ("NavAgentHeight_%d")
    float m_flHullMaxClimb[3];                  // +0x4c ("NavAgentMaxClimb_%d")
    int32_t m_nHullMaxSlope[3];                 // +0x58 ("NavAgentMaxSlope_%d")
    float m_flHullMaxJumpDownDist[3];           // +0x64 ("NavAgentMaxJumpDownDist_%d")
    float m_flHullMaxJumpHorizDistBase[3];      // +0x70 ("NavAgentMaxJumpHorizDistBase_%d")
    float m_flHullMaxJumpUpDist[3];             // +0x7c ("NavAgentMaxJumpUpDist_%d")
    int32_t m_nBorderErosion;                   // +0x88 guess: navgen border parameter
    int32_t m_nOptimizeDynamicObstacles;        // +0x8c guess: navgen dynamic-obstacle flag
};
static_assert(sizeof(CNavGenParams) == 0x90, "CNavGenParams size");

// src: RTTI CNavMesh (server.dll:0xbaa2e0, 0xba78b0, 0xba7d30, 0xbbdb00, 0xbbfd10; m_pPlaceProvider@0x40, m_nLadderCount@0xf8)
class CNavMesh {
public:
    virtual ~CNavMesh();                              // +0x00
    virtual void Reset();                             // +0x08
    virtual void Update();                            // +0x10
    virtual void Load();                              // +0x18
    virtual void DestroyArea(CNavArea* pArea);        // +0x20, server.dll:0xba7b90 (called for each area to remove at 0xa0b21d; public SDK name)
    virtual void DestroyLadder(CNavLadder* pLadder);  // +0x28
    virtual void OnAreaCreated();                     // +0x30
    virtual void OnAreaDestroyed();                   // +0x38
    virtual void OnActivate();                        // +0x40
    virtual void OnDeactivate();                      // +0x48
    virtual void NavMeshSlot10(); virtual void NavMeshSlot11(); virtual void NavMeshSlot12();
    virtual void OnPostSpawnGroupLoad();              // +0x68, server.dll:0xbaaea0 (called by CNavGameSystem::PostSpawnGroupLoad 0xa03f59) guess: name
    virtual void NavMeshSlot14(); virtual void NavMeshSlot15(); virtual void NavMeshSlot16(); virtual void NavMeshSlot17();
    virtual void NavMeshSlot18(); virtual void NavMeshSlot19(); virtual void NavMeshSlot20(); virtual void NavMeshSlot21();
    virtual void NavMeshSlot22(); virtual void NavMeshSlot23(); virtual void NavMeshSlot24(); virtual void NavMeshSlot25();
    virtual void NavMeshSlot26(); virtual void NavMeshSlot27();
    virtual void ClearAnalyzed();                     // +0xe0, server.dll:0xbac1e0: clears the byte at +0xf1. guess: name
    virtual void RegisterNavArea(CNavArea* pArea);    // +0xe8, server.dll:0xba6b30 (recorded on navlib_p12 CNavMeshRegistry::AddNavArea)
    virtual void NotifyAreasRemoved(int nCount, CNavArea** ppAreas); // +0xf0, server.dll:0xbaba90 (recorded on navlib_p16 CNavMeshBatchRemove::OnAreasRemoved)
    virtual void RemoveInvalidAreas();                // +0xf8, server.dll:0xbab760 (640 B); guess: name

    INavMeshListener* GetMeshListener() const { return static_cast<INavMeshListener*>(m_pMeshListener); }

    void DestroyLadders();                            // src: server.dll:0xba7d30 (82 B, exact-refs)
    bool IsNavFileWritable(const char* pszMapName) const; // src: server.dll:0xbc5080, str "Couldn't test if nav file was writable"; guess: name
    // src: server.dll:0xbaaeb0, 0xbaa3b0; SDK CNavArea::RaiseCorner and PlaceOnGround. nCorner is -1 for all corners
    void RaiseCorner(CNavArea* area, int nCorner, float amount, bool raiseAdjacentCorners = true);
    void PlaceOnGround(CNavArea* area, int nCorner, float inset = 0.0f);
    CNavArea* SpliceAreas(CNavArea* area1, CNavArea* area2); // src: server.dll:0xa07d30 guess: name (SDK CNavArea::SpliceEdit)
    // src: server.dll:0xba97c0; SDK CNavMesh::GetNearestNavArea. The defaults are the values passed at 0xa562ea; names of the parameters
    // after maxDist are guesses
    CNavArea* GetNearestNavArea(const Vector& pos, int nHull, int nFlags = 8, const void* pFilter = nullptr, float maxDist = 10000.0f, float flHeight = 71.0f + g_flNavStepHeight * 0.5f, float flStepHeight = g_flNavStepHeight, float flTolerance = 16.0f);
    CNavArea* GetNavAreaByID(uint32_t nID) const;     // src: server.dll:0xba9360 (291 B) guess: name (SDK GetNavAreaByID)
    CNavLadder* GetLadderByID(uint32_t nID) const;    // src: server.dll:0xba8fe0; public Source SDK CNavMesh::GetLadderByID
    int FindLadder(const CNavLadder* pLadder) const { // src: server.dll:0xbc2430 (inline CUtlVector::Find over m_ppLadders)
        for (int i = 0; i < m_nLadderCount; ++i) {
            if (m_ppLadders[i] == pLadder)
                return i;
        }
        return -1;
    }
    const char* GetFilename(const char* pszMapName) const; // src: server.dll:0xbbfd10 (217 B, str "maps\\%s.vpk", "GAME")

    CNavGenParams GetGenParams() const { return m_generationParams; } // expanded in server.dll:0x9e2f40, 0x9e2fc0; guess: name
    void RemoveFromSelectedSet(CNavArea* area) { m_selectedSet.m_areas.FindAndRemove(area); } // public Source SDK nav_edit.cpp

    CUtlVector<CNavArea*> m_areas;           // +0x08 public Source SDK: the global TheNavAreas
    int m_nGridAlloc;                        // +0x20
    int m_nGridGrow;                         // +0x24
    INavEditor* m_pNavEditor;                // +0x28 the CNavEditor (server.dll:0x9e03e0 calls 0x9efaf0 with it)
    void* m_pMeshListener;                   // +0x30
    void* m_pMeshAux;                        // +0x38
    INavPlaceProvider* m_pPlaceProvider;     // +0x40
    INavPhysicsInterface* m_pPhysicsInterface; // +0x48 (src: server.dll:0xba6130, 0xbc237f)
    uint64_t m_aReserved50[3];               // +0x50..+0x68
    NavAreaSet m_selectedSet;                // +0x68 SDK name (nav_edit.cpp; server.dll:0x9f7e20, 0x9f8a50)
    const char** m_placeName;                // +0x80 SDK name (server.dll:0xbbee00)
    uint32_t m_placeCount;                   // +0x88 SDK name
    uint32_t m_nReserved8c;                  // +0x8c
    uint64_t m_aReserved90[2];               // +0x90..+0xa0
    NavMeshSpatialGrid_t m_SpatialGrid;      // +0xa0..+0xd0
    NavMeshAreaHashTable_t m_AreaHashTable;  // +0xd0..+0xf0
    bool m_isLoaded;                         // +0xf0 SDK name (cleared in CNavMesh ctor/Reset 0xba63b8, 0xbabd05)
    bool m_isAnalyzed;                       // +0xf1 SDK name (1 in ctor/Reset, cleared by ClearAnalyzed 0xbac1e0, tested in Save 0xbc4a7d)
    mutable bool m_bNavFileWritable;         // +0xf2 (0 in ctor/Reset, cached to 1 in IsNavFileWritable 0xbc5080); guess: name
    uint32_t m_nReservedF4;                  // +0xf4 (0 in ctor 0xba6207)
    int m_nLadderCount;                      // +0xf8
    int m_nLadderReserve;                    // +0xfc
    CNavLadder** m_ppLadders;                // +0x100
    int m_nLadderAlloc;                      // +0x108
    int m_nLadderGrow;                       // +0x10c
    CUtlVector<void*> m_AuxEntries;          // +0x110
    CNavGenParams m_generationParams;        // +0x128
};
static_assert(offsetof(CNavMesh, m_generationParams) == 0x128, "CNavMesh::m_generationParams offset");
static_assert(sizeof(CNavMesh) == 0x1b8, "CNavMesh size");
static_assert(offsetof(CNavMesh, m_pPlaceProvider) == 0x40, "CNavMesh::m_pPlaceProvider offset");
static_assert(offsetof(CNavMesh, m_selectedSet) == 0x68, "CNavMesh::m_selectedSet offset");
static_assert(offsetof(CNavMesh, m_isLoaded) == 0xf0, "CNavMesh::m_isLoaded offset");
static_assert(offsetof(CNavMesh, m_isAnalyzed) == 0xf1, "CNavMesh::m_isAnalyzed offset");
static_assert(offsetof(CNavMesh, m_bNavFileWritable) == 0xf2, "CNavMesh::m_bNavFileWritable offset");
static_assert(offsetof(CNavMesh, m_nLadderCount) == 0xf8, "CNavMesh::m_nLadderCount offset");
static_assert(offsetof(CNavMesh, m_ppLadders) == 0x100, "CNavMesh::m_ppLadders offset");

// src: server.dll:0x1259f68 (.data active nav mesh pointer), 0xba78b0 (SetCurrentNavMesh, 60 B)
extern CNavMesh* g_pTheNavMesh;
void SetCurrentNavMesh(CNavMesh* pMesh);

// src: server.dll:0xbbd3c0 (DisconnectAll), 0xbbdb00 (UpdatePlace)
class CNavLadder {
public:
    void DisconnectAll(); // src: server.dll:0xbbd3c0 (131 B)
    void SetDir(NavDirType dir); // src: server.dll:0xbbddb0, SDK name
    NavDirType GetDir() const { return static_cast<NavDirType>(m_nDirection); }
    void UpdatePlace();   // src: server.dll:0xbbdb00 (53 B, exact-refs)
    void Save(CUtlBuffer& fileBuffer) const; // src: server.dll:0xbbdc90 (281 B), SDK name

    Vector m_vTop;                   // +0x00 SDK m_top (order of all members: public SDK nav_ladder.h, server.dll:0xbbdc90)
    Vector m_vBottom;                // +0x0c SDK m_bottom
    float m_flLength;                // +0x18
    float m_flWidth;                 // +0x1c
    CNavArea* m_pTopForwardArea;     // +0x20
    CNavArea* m_pTopLeftArea;        // +0x28
    CNavArea* m_pTopRightArea;       // +0x30
    CNavArea* m_pTopBehindArea;      // +0x38
    CNavArea* m_pBottomArea;         // +0x40
    int m_nPlace;                    // +0x48
    int m_nDirection;                // +0x4c SDK m_dir
    Vector m_vNormal;                // +0x50 SDK m_normal
    uint32_t m_nLadderID;            // +0x5c SDK m_id
    CNavMesh* m_pNavMesh;            // +0x60
};
static_assert(offsetof(CNavLadder, m_pTopForwardArea) == 0x20, "CNavLadder::m_pTopForwardArea offset");
static_assert(offsetof(CNavLadder, m_pBottomArea) == 0x40, "CNavLadder::m_pBottomArea offset");
static_assert(offsetof(CNavLadder, m_nPlace) == 0x48, "CNavLadder::m_nPlace offset");
static_assert(offsetof(CNavLadder, m_pNavMesh) == 0x60, "CNavLadder::m_pNavMesh offset");

// src: server.dll:0xbbe030 (25 B), 0xbbe5d0 (Reset)
class CNavHullContainer {
public:
    CNavHullContainer(); // src: server.dll:0xbbe030 (25 B)
    void Reset(bool bInit); // src: server.dll:0xbbe5d0
};

// src: server.dll:0x993490 (operator delete), 0xbbe050 (50 B)
extern void DeleteNavElement(void* pElement);

struct CNavObjArray {
    void** m_ppElements;
    uint32_t m_nCount;

    void PurgeAndDelete(); // src: server.dll:0xbbe050 (50 B)
};

// src: server.dll:0xbbfdf0 (94 B, str "maps\\%s.vpk")
const char* GetNavMapVpkFilename(const char* pszMapName);

// ---- CActivityDataOps (server.dll:0xba2b30 Save, 0xba2bd0 Restore) ----

class CStudioHdr;
struct HSequence; // source2/studio_sequence.h
class Vector;
class QAngle;

// src: server.dll:0x12542a8 (activity name registry, vfn +0x120 FindActivity, +0x128 GetName)
// NOTE (nm1, 2026-11-29): the interface table server.dll:0xc73228 fills 0x12542a8 from "AnimationSystemUtils_001"
//      (0x12542a0 from "AnimationSystem_001"), so this class is the animation system's utility interface, not an
//      activity list; class and global names are kept because recorded rows are bound to them.
class IActivityList {
public:
    virtual void Init();
    virtual void Shutdown();
    virtual void LevelInitPreEntity();
    virtual void LevelInitPostEntity();
    virtual void LevelShutdownPreEntity();
    virtual void LevelShutdownPostEntity();
    virtual void OnSave();
    virtual void OnRestore();
    virtual void SafeRemoveIfDesired();
    virtual bool IsPerFrame();
    virtual void PreRender();
    virtual void Update(float flFrametime);
    virtual void PostRender();
    virtual void ReserveSlot13();
    virtual void ReserveSlot14();
    virtual void ReserveSlot15();
    virtual void ReserveSlot16();
    virtual void ReserveSlot17();
    virtual void ReserveSlot18();
    virtual void ReserveSlot19();
    // slot 20 (+0xa0). guess: name and result type, after public SDK bone_setup.h Studio_SeqMovement; called by
    //      GetSequenceLinearMotion server.dll:0xba12e0 as (pstudiohdr, sequence, 0, 1.0f, poseParameter, *pVec, angles).
    virtual bool SeqMovement(const CStudioHdr* pStudioHdr, HSequence hSequence, float flCycleFrom, float flCycleTo,
                             const float poseParameter[], Vector& deltaPos, QAngle& deltaAngles);
    virtual void ReserveSlot21();
    virtual void ReserveSlot22();
    virtual void ReserveSlot23();
    virtual void ReserveSlot24();
    virtual void ReserveSlot25();
    virtual void ReserveSlot26();
    virtual void ReserveSlot27();
    virtual void ReserveSlot28();
    virtual void ReserveSlot29();
    virtual void ReserveSlot30();
    virtual void ReserveSlot31();
    virtual void ReserveSlot32();
    virtual void ReserveSlot33();
    virtual void ReserveSlot34();
    virtual void ReserveSlot35();
    virtual int FindActivity(const char* pszName); // +0x120 (slot 36)
    virtual const char* GetName(int nActivity);    // +0x128 (slot 37)
};
extern IActivityList* g_pActivityList; // src: server.dll:0x12542a8

// src: public/isaverestore.h ISave (vfn +0x78 WriteInt, +0x108 WriteString)
class ISave {
public:
    virtual void* GetGameSaveRestoreInfo();
    virtual bool IsAsync();
    virtual void WriteShort(const short* pValue, int nCount);
    virtual void WriteInt(const int* pValue, int nCount);
    virtual void WriteInt64(const int64_t* pValue, int nCount);
    virtual void WriteBool(const bool* pValue, int nCount);
    virtual void WriteFloat(const float* pValue, int nCount);
    virtual void WriteData(const char* pData, int nSize);
    virtual void WriteRawString(const char* pszString);
    virtual void WriteNamedShort(const char* pszName, const short* pValue, int nCount);
    virtual void WriteNamedInt(const char* pszName, const int* pValue, int nCount);
    virtual void WriteNamedInt64(const char* pszName, const int64_t* pValue, int nCount);
    virtual void WriteNamedBool(const char* pszName, const bool* pValue, int nCount);
    virtual void WriteNamedFloat(const char* pszName, const float* pValue, int nCount);
    virtual void WriteNamedData(const char* pszName, const char* pData, int nSize);
    virtual void WriteIntArray(const int* pValue, int nCount);       // +0x78 (slot 15)
    virtual void WriteTime(const float* pValue, int nCount);
    virtual void WriteTick(const int* pValue, int nCount);
    virtual void WritePositionVector(const Vector& v);
    virtual void WriteVector(const Vector& v);
    virtual void WriteQuaternion(const Quaternion& q);
    virtual void WriteNamedTime(const char* pszName, const float* pValue, int nCount);
    virtual void WriteNamedTick(const char* pszName, const int* pValue, int nCount);
    virtual void WriteNamedPositionVector(const char* pszName, const Vector& v);
    virtual void WriteNamedVector(const char* pszName, const Vector& v);
    virtual void WriteNamedQuaternion(const char* pszName, const Quaternion& q);
    virtual void WriteFunction(void* pDatamap, const char* pszName, const int* pValue, int nCount);
    virtual void WriteEntityPtr(void* pValue, int nCount);
    virtual void WriteEHandle(void* pValue, int nCount);
    virtual void WriteNamedEntityPtr(const char* pszName, void* pValue, int nCount);
    virtual void WriteNamedEHandle(const char* pszName, void* pValue, int nCount);
    virtual void WriteField(const char* pszName, const void* pData, int nType, int nCount);
    virtual void WriteAll(const void* pLeaf, void* pMap);
    virtual void WriteString(const char* pszString);                 // +0x108 (slot 33)
};

// src: public/isaverestore.h IRestore (vfn +0x98 ReadInt, +0x128 ReadString)
class IRestore {
public:
    virtual void* GetGameSaveRestoreInfo();
    virtual void PrecacheMode(bool bMode);
    virtual bool GetPrecacheMode();
    virtual void StartBlock(char* szName);
    virtual void EndBlock();
    virtual int ReadShort();
    virtual int ReadShortBuf(short* pValue, int nCount, int nBytes);
    virtual int ReadIntBuf(int* pValue, int nCount, int nBytes);
    virtual int64_t ReadInt64();
    virtual int ReadInt64Buf(int64_t* pValue, int nCount, int nBytes);
    virtual bool ReadBool();
    virtual int ReadBoolBuf(bool* pValue, int nCount, int nBytes);
    virtual float ReadFloat();
    virtual int ReadFloatBuf(float* pValue, int nCount, int nBytes);
    virtual int ReadData(char* pData, int nSize, int nBytes);
    virtual void ReadNamedShort(const char* pszName, short* pValue, int nCount);
    virtual void ReadNamedInt(const char* pszName, int* pValue, int nCount);
    virtual void ReadNamedInt64(const char* pszName, int64_t* pValue, int nCount);
    virtual void ReadNamedBool(const char* pszName, bool* pValue, int nCount);
    virtual int ReadInt();                                           // +0x98 (slot 19)
    virtual void ReadNamedFloat(const char* pszName, float* pValue, int nCount);
    virtual void ReadNamedData(const char* pszName, char* pData, int nSize);
    virtual void ReadTime(float* pValue, int nCount, int nBytes);
    virtual void ReadTick(int* pValue, int nCount, int nBytes);
    virtual void ReadPositionVector(Vector* pValue);
    virtual void ReadVector(Vector* pValue);
    virtual void ReadQuaternion(Quaternion* pValue);
    virtual void ReadNamedTime(const char* pszName, float* pValue, int nCount);
    virtual void ReadNamedTick(const char* pszName, int* pValue, int nCount);
    virtual void ReadNamedPositionVector(const char* pszName, Vector* pValue);
    virtual void ReadNamedVector(const char* pszName, Vector* pValue);
    virtual void ReadNamedQuaternion(const char* pszName, Quaternion* pValue);
    virtual void ReadFunction(void* pDatamap, void** ppValue, int nCount, int nBytes);
    virtual void ReadEntityPtr(void** ppValue, int nCount, int nBytes);
    virtual void ReadEHandle(void* pValue, int nCount, int nBytes);
    virtual void ReadNamedEntityPtr(const char* pszName, void** ppValue, int nCount);
    virtual void ReadNamedEHandle(const char* pszName, void* pValue, int nCount);
    virtual void ReadString(char* pOut, int nMaxLen, int nReadLen);  // +0x128 (slot 37)
};

// src: public/isaverestore.h SaveRestoreFieldInfo_t
struct SaveRestoreFieldInfo_t {
    int* m_pField;
};

// src: RTTI CActivityDataOps (server.dll:0xba2b30 Save, 0xba2bd0 Restore)
class CActivityDataOps {
public:
    virtual void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave);       // src: server.dll:0xba2b30 (159 B)
    virtual void Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore); // src: server.dll:0xba2bd0 (158 B)
};
