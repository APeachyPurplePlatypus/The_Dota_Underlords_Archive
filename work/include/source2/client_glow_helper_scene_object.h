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
    uint8_t m_OpaqueC8[0x1c];                // +0xc8..+0xe4 // RULE-EXCEPTION: filler-member, opaque glow parameters (read by client.dll:0x825200)
    bool m_bUnkE4;                   // +0xe4
};
static_assert(offsetof(CGlowHelperSceneObject, m_pGlowingObject) == 0xc0, "CGlowHelperSceneObject::m_pGlowingObject");
static_assert(offsetof(CGlowHelperSceneObject, m_bUnkE4) == 0xe4, "CGlowHelperSceneObject::m_bUnkE4");
static_assert(sizeof(CGlowHelperSceneObject) == 0xf0, "CGlowHelperSceneObject size");

class CGlowHelperSceneObjectDesc : public ISceneObjectDescBase<CGlowHelperSceneObject> {
public:
    const char* GetName() const override { return "CGlowHelperSceneObjectDesc"; }
};
