// src: RTTI .?AVCNavVolumeMarkupVolume@@, .?AVCNavVolumeBreadthFirstSearch@@, .?AVCNavVolumeCalculatedVector@@, .?AVCNavVolume@@;
//      schema CNavVolumeMarkupVolume (0xe0, 0x1172260), CNavVolumeBreadthFirstSearch (0xc0, 0x1172120);
//      server.dll:0x44d320 (676 B), 0x44d5d0 (170 B), 0x44d680 (924 B), 0x44da20 (296 B)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <functional>

#include "source2/mathlib_types.h"
#include "source2/tier1_containers.h"
#include "source2/schemasystem/schema_class_binding.h"

class CNavMesh;
class CNavArea;
class CMarkupVolume;

extern Vector vec3_origin; // src: server.dll:0x1134bf0

template <> void CUtlVector<CNavArea*>::SetCountNonDestructively(int nCount); // src: server.dll:0x44dbc0
template <> void std::_Func_class<bool, const CNavArea*>::_Swap(std::_Func_class<bool, const CNavArea*>& _Right) noexcept; // src: server.dll:0x44da20

struct NavAreaFilter_t {
    uint64_t m_nIncludeMask;                       // +0x00
    uint64_t m_nExcludeMask;                       // +0x08
    std::function<bool(const CNavArea*)> m_fnPred; // +0x10..+0x50
    bool m_bDebugDraw;                             // +0x50
};
static_assert(sizeof(NavAreaFilter_t) == 0x58, "NavAreaFilter_t size");

class CNavVolume {
public:
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0
    virtual ~CNavVolume();                                // slot 1
    virtual void Rebuild();                               // slot 2

    CNavVolume(CNavMesh* pMesh, uint32_t nFlags); // src: server.dll:0xbade80

    CNavMesh* m_pNavMesh;      // +0x08
    uint32_t m_nFlags;         // +0x10
    uint32_t m_nSearchLimit;   // +0x14
    int32_t m_nDebugLevel;     // +0x18
    bool m_bHasFilter;         // +0x1c
    NavAreaFilter_t m_Filter;  // +0x20..+0x78
};
static_assert(sizeof(CNavVolume) == 0x78, "CNavVolume size");

struct NavVolumeVector3 {
    float x;
    float y;
    float z;
    NavVolumeVector3& operator=(const NavVolumeVector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
    NavVolumeVector3& operator=(const Vector& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};

class CNavVolumeMarkupVolume : public CNavVolume {
public:
    CNavVolumeMarkupVolume()
        : CNavVolume(nullptr, 7)
    {
        SetMarkupVolume(nullptr);
    }

    void SetMarkupVolume(CMarkupVolume* pVolume) {
        m_pMarkupVolume = pVolume;
        Rebuild();
    }

    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    ~CNavVolumeMarkupVolume() override;                    // slot 1

    CMarkupVolume* m_pMarkupVolume;  // +0x78
    NavVolumeVector3 m_vWorldMins;   // +0x80
    NavVolumeVector3 m_vWorldMaxs;   // +0x8c
    NavVolumeVector3 m_vLocalMins;   // +0x98
    NavVolumeVector3 m_vLocalMaxs;   // +0xa4
    matrix3x4_t m_matEntityToWorld;  // +0xb0
};
static_assert(offsetof(CNavVolumeMarkupVolume, m_pMarkupVolume) == 0x78, "m_pMarkupVolume");
static_assert(offsetof(CNavVolumeMarkupVolume, m_matEntityToWorld) == 0xb0, "m_matEntityToWorld");
static_assert(sizeof(CNavVolumeMarkupVolume) == 0xe0, "CNavVolumeMarkupVolume size");

class CNavVolumeCalculatedVector : public CNavVolume {
public:
    CNavVolumeCalculatedVector(CNavMesh* pMesh, uint32_t nFlags)
        : CNavVolume(pMesh, nFlags), m_bCalculated(false), m_pCalculateCallback(nullptr)
    {
    }

    bool m_bCalculated;                 // +0x78
    CUtlVector<CNavArea*> m_vecAreas;   // +0x80
    void* m_pCalculateCallback;         // +0x98
};
static_assert(offsetof(CNavVolumeCalculatedVector, m_vecAreas) == 0x80, "m_vecAreas");
static_assert(sizeof(CNavVolumeCalculatedVector) == 0xa0, "CNavVolumeCalculatedVector size");

class CNavVolumeBreadthFirstSearch : public CNavVolumeCalculatedVector {
public:
    CNavVolumeBreadthFirstSearch()
        : CNavVolumeCalculatedVector(nullptr, 7)
    {
        SetSearch(vec3_origin, 0.0f);
    }

    void SetSearch(const Vector& vStartPos, float flSearchDist) {
        m_flSearchDist = flSearchDist;
        m_vStartPos = vStartPos;
        m_pStartArea = nullptr;
        FindStartArea();
        m_pFilterContext = nullptr;
        Rebuild();
    }

    void FindStartArea(); // src: server.dll:0xa56270

    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    ~CNavVolumeBreadthFirstSearch() override;              // slot 1

    void* m_pFilterContext;        // +0xa0
    NavVolumeVector3 m_vStartPos;  // +0xa8
    float m_flSearchDist;          // +0xb4
    CNavArea* m_pStartArea;        // +0xb8
};
static_assert(offsetof(CNavVolumeBreadthFirstSearch, m_vStartPos) == 0xa8, "m_vStartPos");
static_assert(offsetof(CNavVolumeBreadthFirstSearch, m_flSearchDist) == 0xb4, "m_flSearchDist");
static_assert(offsetof(CNavVolumeBreadthFirstSearch, m_pStartArea) == 0xb8, "m_pStartArea");
static_assert(sizeof(CNavVolumeBreadthFirstSearch) == 0xc0, "CNavVolumeBreadthFirstSearch size");

template void* SchemaVirtualValueClassDeleteOps<CNavVolumeMarkupVolume>(int, void*, const void*);
template void* SchemaVirtualValueClassDeleteOps<CNavVolumeBreadthFirstSearch>(int, void*, const void*);
