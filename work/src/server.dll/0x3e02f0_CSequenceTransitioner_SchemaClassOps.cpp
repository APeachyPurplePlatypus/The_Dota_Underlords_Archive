// src: str "CSequenceTransitioner" (schema sizeof 0x28, rva 0x1161980); server.dll:0x3e02f0 (784 B, 3 chunks)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/server_animating_controller.h"
#include "source2/tier1_containers.h"
#include "source2/schemasystem/schema_class_binding.h"

template <> int CUtlVector<CAnimationLayer>::InsertMultipleBefore(int elem, int num); // src: server.dll:0x3e4d40

class CSequenceTransitioner {
public:
    CUtlVector<CAnimationLayer> m_animationQueue; // +0x00
    bool m_bIsInSimulation;                       // +0x18
    float m_flSimOrRenderTime;                    // +0x1c
    float m_flInterpolatedTime;                   // +0x20
};
static_assert(offsetof(CSequenceTransitioner, m_bIsInSimulation) == 0x18, "m_bIsInSimulation");
static_assert(offsetof(CSequenceTransitioner, m_flSimOrRenderTime) == 0x1c, "m_flSimOrRenderTime");
static_assert(offsetof(CSequenceTransitioner, m_flInterpolatedTime) == 0x20, "m_flInterpolatedTime");
static_assert(sizeof(CSequenceTransitioner) == 0x28, "CSequenceTransitioner size");

template void* SchemaClassBindingDeleteOps<CSequenceTransitioner>(int, void*, const void*);
