#pragma once
// src: RTTI .?AVCSceneObject@@ (vtables client.dll:0xd080f8 and 0xe82780), .?AVIGenericInterface@@ (0xd080e8);
//      constructor expanded at client.dll:0x5c56d4 and 0x8250f7; scenesystem module: InitSceneObject 0x12a010
// THE single definition of the scene object for the client. guess: member names unless a source is given
// It replaces the invented CPropSceneObject of client_props.h.

#include <stddef.h>
#include <stdint.h>

#include "interfaces/iscenesystem.h"
#include "mathlib/vector.h"
#include "simd_token_map.h"
#include "tier1/utlvector.h"

struct Vector4D; // tier1/kv3.h

// A CSimdTokenMap of eight Vector4D values, four in each overflow block; its own class because Vector4D is defined in tier1/kv3.h only.
// guess: name
class alignas(16) CVector4DAttributeMap {
public:
    void Set(uint32_t nKey, const Vector4D& vValue); // client.dll:0x201a80

    uint8_t m_Opaque00[0xb0]; // RULE-EXCEPTION: filler-member, opaque keys and values, see above
};

// src: str "CSceneObjectExtraData_t" (scenesystem module); allocated by ISceneSystem::AllocateExtraData
struct CSceneObjectExtraData_t {
    // src: guess - libscenesystem 0x125590 and 0x125a20 look up two keys per binding.
    struct Binding {
        uint32_t key;
        uint32_t index;
        void* value;
    };

    // The attributes the object hands to its materials, by name and type. guess: names
    CVector4DAttributeMap m_Vector4DAttributes; // +0x000 client.dll:0x2789af
    uint8_t m_Opaque0B0[0x60];                  // +0x0b0..+0x110 // RULE-EXCEPTION: filler-member, opaque attributes of other types
    CSimdTokenMap<int, 12> m_IntAttributes;     // +0x110 client.dll:0x744203
    uint8_t m_Opaque180[0x248];    // +0x180..+0x3c8 // RULE-EXCEPTION: filler-member, opaque scene object extra data
    CUtlVectorFixedGrowable<Binding, 1> m_GlowBindings; // +0x3c8 client.dll:0x826363, libscenesystem:0x12b5d8
    CUtlVectorFixedGrowable<Binding, 1> m_ResourceBindings; // +0x3f0 libscenesystem:0x12b63b
    int32_t m_nChildren;           // +0x418 the objects attached to this one (DeleteSceneObject walks them)
    uint8_t m_Opaque41C[0x34];     // +0x41c..+0x450 // RULE-EXCEPTION: filler-member, opaque scene object extra data
    uint32_t m_nLightGroup;        // +0x450 (ISceneSystem slot 126)
    Vector m_vecLightingOrigin;    // +0x454..+0x460
    uint8_t m_OpaqueMid[0x0c];     // +0x460..+0x46c // RULE-EXCEPTION: filler-member, opaque scene object lighting flags gap
    bool m_bUseLightingOrigin;     // +0x46c

    void SetLightingOrigin(const Vector& vecOrigin) {
        m_vecLightingOrigin.x = vecOrigin.x;
        m_vecLightingOrigin.y = vecOrigin.y;
        m_vecLightingOrigin.z = vecOrigin.z;
    }
};
static_assert(offsetof(CSceneObjectExtraData_t, m_IntAttributes) == 0x110, "CSceneObjectExtraData_t::m_IntAttributes");
static_assert(offsetof(CSceneObjectExtraData_t, m_GlowBindings) == 0x3c8, "CSceneObjectExtraData_t::m_GlowBindings");
static_assert(offsetof(CSceneObjectExtraData_t, m_ResourceBindings) == 0x3f0, "CSceneObjectExtraData_t::m_ResourceBindings");
static_assert(offsetof(CSceneObjectExtraData_t, m_nLightGroup) == 0x450, "CSceneObjectExtraData_t::m_nLightGroup");
static_assert(offsetof(CSceneObjectExtraData_t, m_vecLightingOrigin) == 0x454, "CSceneObjectExtraData_t::m_vecLightingOrigin");
static_assert(offsetof(CSceneObjectExtraData_t, m_bUseLightingOrigin) == 0x46c, "CSceneObjectExtraData_t::m_bUseLightingOrigin");

// src: RTTI client.dll:0xd080e8 and 0xd080f8
class IGenericInterface {
public:
    virtual ~IGenericInterface() {}
};

// The id of a kind of scene object, asked for by name once. guess: name
struct CSceneObjectType {
    uint8_t GetID() {
        if (m_nID == 0xff)
            m_nID = static_cast<uint8_t>(g_pSceneSystem->GetSceneObjectTypeID(m_pszName));
        return m_nID;
    }

    uint8_t m_nID;         // +0x00 0xff: not known yet
    const char* m_pszName; // +0x08
};

class alignas(16) CSceneObject : public IGenericInterface {
public:
    CSceneObject() {
        m_pRenderAttributes = nullptr;
        m_nUnkA4 = 0;
        g_pSceneSystem->InitSceneObject(this);
    }
    ~CSceneObject() override { g_pSceneSystem->ShutdownSceneObject(this); }

    bool IsMesh() const { return (m_nTypeFlags & 4) != 0; }

    // The extra data, made on the first use (expanded at client.dll:0x7441d8). guess: name
    CSceneObjectExtraData_t* GetExtraData() {
        if (!m_pExtraData) {
            g_pSceneSystem->AllocateExtraData(this);
        }
        return m_pExtraData;
    }
    // Changes the flags and tells the scene system when they differ (expanded at client.dll:0x7440c7). guess: names
    void SetRenderFlags(uint64_t nFlags) {
        if (m_nRenderFlags != nFlags) {
            m_nRenderFlags = nFlags;
            g_pSceneSystem->UpdateSceneObjectFlags(this);
        }
    }
    void AddRenderFlags(uint64_t nFlags) { SetRenderFlags(m_nRenderFlags | nFlags); }
    void RemoveRenderFlags(uint64_t nFlags) { SetRenderFlags(m_nRenderFlags & ~nFlags); }
    bool HasRenderFlag(uint64_t nFlag) const { return (m_nRenderFlags & nFlag) != 0; }

    struct CPropMeshBinding* m_pMesh;     // +0x08
    ISceneObjectDesc* m_pDesc;            // +0x10 (CreateSceneObject stores the description here)
    void* m_pUnk18;                       // +0x18
    float m_flUnk20;                      // +0x20 starts as FLT_MAX
    float m_flUnk24;                      // +0x24 starts as FLT_MAX
    uint16_t m_nTypeFlags;                // +0x28 (bit 0 set at client.dll:0x079f29; bit 2: a mesh)
    uint16_t m_nUnk2A;                    // +0x2a
    uint8_t m_ColorTint[4];               // +0x2c (RGB tint read at client.dll:0x0795c6..0x0795db)
    uint8_t m_nUnk30;                     // +0x30
    uint8_t m_nUnk31;                     // +0x31
    uint8_t m_nUnk32;                     // +0x32 starts as 0xff
    uint8_t m_nTypeID;                    // +0x33 (ISceneSystem slot 89)
    uint32_t m_nUnk34;                    // +0x34
    uint64_t m_nUnk38;                    // +0x38
    float m_mTransform[3][4];             // +0x40..+0x70 the matrix of the object (client.dll:0x7c0393 passes it to VectorITransform)
    void* m_pRenderAttributes;            // +0x70 deleted by ShutdownSceneObject
    CSceneObjectExtraData_t* m_pExtraData; // +0x78
    void* m_pUnk80;                       // +0x80
    void* m_pUnk88;                       // +0x88
    uint64_t m_nRenderFlags;              // +0x90 (updated at client.dll:0x079f63..0x079f89)
    ISceneWorld* m_pWorld;                // +0x98 (scenesystem slot 85)
    int32_t m_nUnkA0;                     // +0xa0 starts as -1
    int32_t m_nUnkA4;                     // +0xa4
    uint64_t m_nUnkA8;                    // +0xa8
};
static_assert(offsetof(CSceneObject, m_nTypeFlags) == 0x28, "CSceneObject::m_nTypeFlags");
static_assert(offsetof(CSceneObject, m_ColorTint) == 0x2c, "CSceneObject::m_ColorTint");
static_assert(offsetof(CSceneObject, m_nTypeID) == 0x33, "CSceneObject::m_nTypeID");
static_assert(offsetof(CSceneObject, m_mTransform) == 0x40, "CSceneObject::m_mTransform");
static_assert(offsetof(CSceneObject, m_pExtraData) == 0x78, "CSceneObject::m_pExtraData");
static_assert(offsetof(CSceneObject, m_nRenderFlags) == 0x90, "CSceneObject::m_nRenderFlags");
static_assert(sizeof(CSceneObject) == 0xb0, "CSceneObject size");
