#pragma once
// src: RTTI (.?AVCWorldTextSceneObjectDesc@@ in client.dll:0x87bc30, 0x87c700;
//      client.dll:0x111bd68 g_pSceneSystem)
// Canonical Source 2 CWorldTextSceneObjectDesc header (client.dll).

#include <stddef.h>
#include <stdint.h>
#include "client_worldpanel_scenedesc.h"
#include "tier1/utlvector.h"

typedef Vector WorldTextVec3_t;

using WorldTextMatrix3x4_t = CWpMatrix3x4;

class CWorldTextSceneObject;

extern void WorldTextTransformAABB(const WorldTextMatrix3x4_t& mat, const WorldTextVec3_t& vLocalMin,
                                   const WorldTextVec3_t& vLocalMax, WorldTextVec3_t& vOutMin,
                                   WorldTextVec3_t& vOutMax); // src: client.dll:0xadc9b0

// src: guess - nested vector destruction at client.dll:0x8e930 matches
// tier1_utlvector_nested_dtors.cpp. Text element type inferred.
struct WorldTextGlyph { unsigned int m_nGlyph; };
using WorldTextLine = CUtlVector<WorldTextGlyph>;
template <> CUtlVector<WorldTextLine>::~CUtlVector() noexcept;

class CWorldTextSceneObject : public CSceneObject {
public:
    CUtlVector<WorldTextLine> m_TextLines; // +0xb0
    uint64_t m_nReservedC8; // +0xc8
    float m_flBoundsMinX;   // +0xd0
    float m_flBoundsMinY;   // +0xd4
    float m_flBoundsWidth;  // +0xd8
    float m_flBoundsHeight; // +0xdc
    uint64_t m_nReservedE0; // +0xe0
    uint64_t m_nReservedE8; // +0xe8
};
static_assert(offsetof(CWorldTextSceneObject, m_TextLines) == 0xb0, "CWorldTextSceneObject::m_TextLines");
static_assert(offsetof(CWorldTextSceneObject, m_flBoundsMinX) == 0xd0, "CWorldTextSceneObject::m_flBoundsMinX");
static_assert(sizeof(CWorldTextSceneObject) == 0xf0, "CWorldTextSceneObject size");

class CWorldTextSceneObjectDesc {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual void DrawPass(bool bDepthOnly, void* pRenderContext, void* pList, int32_t nCount,
                          void* pView, void* pLayer, void* pExtra); // slot 15 (+0x78)

    void DrawArray(void* pRenderContext, void* pList, int32_t nCount, void* pView, void* pLayer, void* pExtra);
    void ComputeBounds(CWorldTextSceneObject* pObj);
};
