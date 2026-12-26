// src: RTTI (.?AVCGlowOverlay@@), str "CGlowSprite", public Source SDK game/client/glow_overlay.h,
//      schema CGlowOverlay (sizeof 0xd0, 15 fields); client.dll:0x30f130 (1,080 B, 3 chunks)
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/mathlib_types.h"
#include "source2/resource_strong_handle.h"
#include "source2/schemasystem/schema_class_binding.h"

// src: Source 2 Vector copy-assignment copies x, y, z individually (client.dll:0x30f1a6..0x30f1e0, 0x30f210..0x30f235)
struct GlowVector {
    float x, y, z;
    GlowVector& operator=(const GlowVector& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
};
static_assert(sizeof(GlowVector) == 12, "GlowVector size");

// src: Source 2 CStrongHandle<InfoForResourceTypeIMaterial2> copy-assignment (Release first, then assign & AddRef;
//      client.dll:0x30f238..0x30f2c0)
class CMaterialStrongHandle : public CStrongHandle<InfoForResourceTypeIMaterial2> {
public:
    CMaterialStrongHandle() = default;
    CMaterialStrongHandle& operator=(const CMaterialStrongHandle& other) {
        Release();
        m_pBinding = other.m_pBinding;
        if (m_pBinding) {
            if (m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
                g_pResourceHandleUtils->ResourceReferenceLeakTracking_AddRef(m_pBinding, RLTG_STRONGHANDLE, (uintptr_t)this);
            ++m_pBinding->m_nRefCount;
        }
        return *this;
    }
};

// src: public Source SDK glow_overlay.h; schema CGlowSprite (sizeof 0x20)
class CGlowSprite {
public:
    GlowVector m_vColor;               // +0x00
    float m_flHorzSize;                // +0x0c
    float m_flVertSize;                // +0x10
    CMaterialStrongHandle m_hMaterial; // +0x18
};
static_assert(sizeof(CGlowSprite) == 0x20, "CGlowSprite size");

typedef int32_t pixelvis_handle_t;

class CGlowOverlay {
public:
    enum { MAX_SPRITES = 4 };

    CGlowOverlay() {
        m_bActivated = 0;
        m_ListIndex = 0xFFFF;
        m_nSprites = 0;
        m_flHDRColorScale = 1.0f;
        m_flGlowObstructionScale = 0.0f;
        m_bDirectional = false;
        m_bInSky = false;
        m_skyObstructionScale = 1.0f;
        m_flProxyRadius = 2.0f;
        m_queryHandle = 0;
        for (int i = 0; i < MAX_SPRITES; ++i) {
            m_Sprites[i].m_vColor.x = 0.0f;
            m_Sprites[i].m_vColor.y = 0.0f;
            m_Sprites[i].m_vColor.z = 0.0f;
            m_Sprites[i].m_flHorzSize = 1.0f;
            m_Sprites[i].m_flVertSize = 1.0f;
        }
    }

    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0
    virtual ~CGlowOverlay();                              // slot 1

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pSprite = pScope->FindType_DeclaredClass("CGlowSprite");
        SchemaClassFieldStorage<CGlowOverlay>::s_Fields[5].m_pSchemaType =
            pScope->FindType_FixedArray(pSprite, MAX_SPRITES, sizeof(CGlowSprite), alignof(CGlowSprite));
    }

    GlowVector m_vPos;                   // +0x08
    bool m_bDirectional;                 // +0x14
    GlowVector m_vDirection;             // +0x18
    bool m_bInSky;                       // +0x24
    float m_skyObstructionScale;         // +0x28
    CGlowSprite m_Sprites[MAX_SPRITES];  // +0x30
    int32_t m_nSprites;                  // +0xb0
    float m_flProxyRadius;               // +0xb4
    float m_flHDRColorScale;             // +0xb8
    float m_flGlowObstructionScale;      // +0xbc
    bool m_bCacheGlowObstruction;        // +0xc0
    bool m_bCacheSkyObstruction;         // +0xc1
    uint16_t m_bActivated;               // +0xc2
    uint16_t m_ListIndex;                // +0xc4
    pixelvis_handle_t m_queryHandle;     // +0xc8
};
static_assert(offsetof(CGlowOverlay, m_Sprites) == 0x30, "CGlowOverlay::m_Sprites");
static_assert(offsetof(CGlowOverlay, m_nSprites) == 0xb0, "CGlowOverlay::m_nSprites");
static_assert(offsetof(CGlowOverlay, m_bActivated) == 0xc2, "CGlowOverlay::m_bActivated");
static_assert(offsetof(CGlowOverlay, m_ListIndex) == 0xc4, "CGlowOverlay::m_ListIndex");
static_assert(offsetof(CGlowOverlay, m_queryHandle) == 0xc8, "CGlowOverlay::m_queryHandle");
static_assert(sizeof(CGlowOverlay) == 0xd0, "CGlowOverlay size");

template void* SchemaVirtualValueClassDeleteOpsWithFieldTypes<CGlowOverlay>(int, void*, const void*);
