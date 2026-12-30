#pragma once
// src: RTTI .?AVCGlowHelperSceneObject@@ (vtable client.dll:0xe82780, size 0xf0 from the destructor 0x8251a0),
//      .?AVCGlowHelperSceneObjectDesc@@ (vtable client.dll:0xe826a0). guess: the member names

#include "scene_object_desc.h"

extern CSceneObjectType g_GlowHelperSceneObjectType; // src: client.dll:0x10bd1f8

class CGlowHelperSceneObject : public CSceneObject {
public:
    CGlowHelperSceneObject() {
        m_pGlowingObject = nullptr;
        m_bUnkE4 = false;
        g_pSceneSystem->SetSceneObjectTypeID(this, g_GlowHelperSceneObjectType.GetID());
    }

    float m_vecGlowColor[4];                 // +0xb0 read as one vector at client.dll:0x82526c
    CSceneObject* m_pGlowingObject; // +0xc0 the object that glows; client.dll:0x825212 reads its render flags
    float m_flBackfaceMult;       // +0xc8 client.dll:0x825f13
    Vector m_vecForward;          // +0xcc client.dll:0x82632b
    float m_flRangeMin;           // +0xd8 client.dll:0x825f27
    float m_flRange;              // +0xdc client.dll:0x825f32
    int32_t m_iGlowType;          // +0xe0 client.dll:0x8262c8
    bool m_bUnkE4;                   // +0xe4
};
static_assert(offsetof(CGlowHelperSceneObject, m_pGlowingObject) == 0xc0, "CGlowHelperSceneObject::m_pGlowingObject");
static_assert(offsetof(CGlowHelperSceneObject, m_bUnkE4) == 0xe4, "CGlowHelperSceneObject::m_bUnkE4");
static_assert(sizeof(CGlowHelperSceneObject) == 0xf0, "CGlowHelperSceneObject size");

class Vector4D;

// src: guess - client.dll:0x825bb0 updates the two overlays and their render flags.
void UpdateGlowHelpers(CSceneObject*& helper, CSceneObject*& overlay, CSceneObject* object,
                       Vector4D color, float minRange, float range, float backfaceMult);

class CGlowHelperSceneObjectDesc : public ISceneObjectDescBase<CGlowHelperSceneObject> {
public:
    const char* GetName() const override { return "CGlowHelperSceneObjectDesc"; }
};
