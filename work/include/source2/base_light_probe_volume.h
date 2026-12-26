#pragma once
// src: RTTI .?AVCBaseLightProbeVolume@@ (server and client). Members from the entity that fills them
//      (server.dll:0x3b2070 copies the schema fields of CEnvCombinedLightProbeVolume into the base at +0x520).

#include <stddef.h>
#include <stdint.h>

// Include color.h or an entity header first: kv3.h uses Color, and the entity headers define their own.
// Vector and QAngle come from mathlib, not from kv3.h (see the note there).
#include "mathlib/vector.h"
#ifndef SOURCE2_ENTITY_MATH_TYPES_DEFINED
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#endif

#include "ambient_cube.h"
#include "itoolobject.h"
#include "resource_name_info.h"
#include "resource_strong_handle.h"
#include "tier1/utlhashtable.h"
#include "tier1/utloctree.h"

struct matrix3x4_t;

class CBaseLightProbeVolume : public IToolObject {
public:
    void UpdateLightProbeObject(void* pObj, const matrix3x4_t& transform, bool bEnabled); // src: client.dll:0x2743e0
    void* CreateLightProbeSceneObject(const matrix3x4_t& transform, void* pWorld);

    // guess: the names of the two methods.
    // Reads "<light probe texture>_octree.dat": the octree and one ambient cube for each of its corners.
    bool LoadOctree(); // src: server.dll:0x3b6b30, client.dll:0x274020
    void GetAmbientCube(AmbientCube_t& ambientCube, const Vector& vPosition) const; // src: server.dll:0x3b6ef0, client.dll:0x275710

    void* m_pUnknown08;                                                                 // +0x008
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hLightProbeTexture;                    // +0x010
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hLightProbeDirectLightIndicesTexture;  // +0x018
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hLightProbeDirectLightScalarsTexture;  // +0x020
    Vector m_vBoxMins;             // +0x028
    Vector m_vBoxMaxs;             // +0x034
    uint64_t m_LightGroups;        // +0x040
    bool m_bMoveable;              // +0x048
    int m_nHandshake;              // +0x04c
    int m_nIndoorOutdoorLevel;     // +0x050
    int m_nHmdBrightnessLevel;     // +0x054
    bool m_bStartDisabled;         // +0x058
    int m_nUnknown5C;              // +0x05c (unused by the functions seen so far)
    Vector m_vLinearColor;         // +0x060 (color in linear space, times the brightness)
    int m_nEnvCubeMapArrayIndex;   // +0x06c (guess: packed from the binding of the entity's cubemap texture)
    CUtlOctree m_Octree;           // +0x070
    CUtlHashtable<int, AmbientCube_t> m_CornerAmbientCubes; // +0xfa0 (by corner index of the octree)
};
static_assert(offsetof(CBaseLightProbeVolume, m_bStartDisabled) == 0x58, "CBaseLightProbeVolume::m_bStartDisabled");
static_assert(offsetof(CBaseLightProbeVolume, m_vLinearColor) == 0x60, "CBaseLightProbeVolume::m_vLinearColor");
static_assert(offsetof(CBaseLightProbeVolume, m_CornerAmbientCubes) == 0xfa0, "CBaseLightProbeVolume::m_CornerAmbientCubes");
static_assert(sizeof(CBaseLightProbeVolume) == 0xfc0, "CBaseLightProbeVolume size");
