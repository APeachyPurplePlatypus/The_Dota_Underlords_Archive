#pragma once
// The regions that nav obstacles block, as CNavMeshRegionIndex (server_nav_obstruction_manager.h) keeps them.
// src: server.dll:0xa1dc00 (constructor expanded), 0xa1d720 (destructor), 0xa1da80. guess: all names
#include <stddef.h>
#include <stdint.h>

#include <algorithm>
#include <functional>

#include "server_entities.h"
#include "tier1/utlvector.h"

extern const Vector vec3_invalid; // src: server.dll:0x1134bf0 (three times FLT_MAX)
extern Vector vec3_origin;        // src: server.dll:0x12557a0
extern QAngle vec3_angle;         // src: server.dll:0x12557b0

// What INavObstacle::GetObstacleBounds fills in.
struct NavObstacleBounds_t {
    NavObstacleBounds_t() : m_vecOrigin(vec3_invalid), m_vecMins(vec3_origin), m_vecMaxs(vec3_origin), m_angRotation(vec3_angle) {}
    NavObstacleBounds_t(const Vector& vecOrigin, const Vector& vecMins, const Vector& vecMaxs, const QAngle& angRotation)
        : m_vecOrigin(vecOrigin), m_vecMins(vecMins), m_vecMaxs(vecMaxs), m_angRotation(angRotation) {}

    Vector m_vecOrigin;   // +0x00
    Vector m_vecMins;     // +0x0c
    Vector m_vecMaxs;     // +0x18
    QAngle m_angRotation; // +0x24
};
static_assert(sizeof(NavObstacleBounds_t) == 0x30, "NavObstacleBounds_t size");

class CNavObstacleRegion {
public:
    CNavObstacleRegion(INavObstacle* pObstacle, const NavObstacleBounds_t& bounds, int nHull)
        : m_bChanged(false), m_bEnabled(false), m_nUnknown04(0), m_pObstacle(pObstacle),
          m_bounds(bounds.m_vecOrigin, bounds.m_vecMins, bounds.m_vecMaxs, bounds.m_angRotation), m_nHull(nHull) {}


    bool m_bChanged;                                  // +0x00
    bool m_bEnabled;                                  // +0x01
    int m_nUnknown04;                                 // +0x04
    INavObstacle* m_pObstacle;                        // +0x08
    NavObstacleBounds_t m_bounds;                     // +0x10
    NavObstacleBounds_t m_appliedBounds;              // +0x40
    int m_nHull;                                      // +0x70
    CUtlVectorFixed<int, 8> m_vecUnknown74;           // +0x74
    CUtlVectorFixedGrowable<int, 24> m_vecUnknown98;  // +0x98
    CUtlVectorFixedGrowable<uint64_t, 4> m_vecAreas;  // +0x110
};
static_assert(offsetof(CNavObstacleRegion, m_vecAreas) == 0x110, "CNavObstacleRegion::m_vecAreas");
static_assert(sizeof(CNavObstacleRegion) == 0x148, "CNavObstacleRegion size");

// A vector that is kept in order and holds each element once. Not the public SDK's CUtlSortVector: it has no less context and no flag,
// and it searches with std::lower_bound. src: server.dll:0xa46a30, 0xa1d527
template <class T, class Less = std::less<T> >
class CUtlOrderedVector : public CUtlVector<T> {
public:
    int Find(const T& src, Less less = {}) const {
        const T* pBegin = this->begin();
        const T* pEnd = this->end();
        const T* pFound = std::lower_bound(pBegin, pEnd, src, less);
        if (pFound == pEnd || less(src, *pFound) || less(*pFound, src))
            return -1;
        return static_cast<int>(pFound - pBegin);
    }

    bool Insert(T src) { return InsertInOrder(src, {}); }

    bool InsertInOrder(const T& src, Less less) {
        T* pEnd = this->end();
        T* pNext = std::lower_bound(this->begin(), pEnd, src, less);
        if (pNext == pEnd) {
            this->AddToTail(src);
            return true;
        }
        if (!less(src, *pNext) && !less(*pNext, src))
            return false;
        this->InsertBefore(static_cast<int>(pNext - this->begin()), src);
        return true;
    }
};
