#pragma once
// The set-up of one view and the entry of the render view stacks (server.dll:0x11f4068, client.dll:0x10abac8).
// src: constructor client.dll:0x2aba80, expanded in CUtlStack::Push (server.dll:0x411fd0); member types from the implicit assignment
//      (server.dll:0x402730, client.dll:0x2c5690), which copies each member by its own type; CFrustum is the base (call of 0xb97400).
// Members named m_...Unk<offset> are only initialized and copied in the code read so far.
#include "mathlib/camera.h"
#include "render_attributes.h"
#include "tier1/utlstack.h"
#include "tier1/utlvector.h"

extern Vector vec3_origin; // src: public SDK; server.dll:0x12557a0 (loaded at 0x4121cd), client.dll:0x111d0b0

// guess: name (public SDK CViewSetup) and all members without another note
class CViewSetup : public CFrustum {
public:
    CViewSetup() : m_nUnk4ec(0) {
        m_flAspectRatio = 0.0f;
        m_flUnk454 = 20.0f;
        m_flUnk458 = 100.0f;
        m_flUnk45c = 250.0f;
        m_flUnk460 = 1000.0f;
        m_flUnk464 = 10.0f;
        m_flUnk468 = 5.0f;
        m_flUnk46c = 0.0f;
        m_nUnk470 = 2;
        m_bUnk4bc_0 = false;
        m_bUnk4bc_1 = false;
        m_bUnk4bc_2 = true;
        m_bUnk4bc_3 = false;
        m_bUnk4bc_4 = false;
        m_bUnk4bc_5 = false;
        m_bUnk4bc_6 = false;
        m_bUnk4bc_7 = false;
        m_bUnk4bd_0 = false;
        m_bUnk4bd_1 = false;
        m_bUnk4bd_2 = false;
        m_bUnk3b4 = false;
        m_vecUnk478.Init(0.0f, 0.0f, 0.0f);
        m_vecUnk490.Init(0.0f, 0.0f, 0.0f);
        m_vecUnk3f0.Init(0.0f, 0.0f, 0.0f);
        m_vecUnk414.Init(0.0f, 0.0f, 0.0f);
        m_vecUnk3fc.Init(0.0f, 0.0f, 0.0f);
        m_vecUnk408.Init(0.0f, 0.0f, 0.0f);
        m_vecUnk42c.Init(0.0f, 0.0f, 0.0f);
        m_vecUnk438.Init(0.0f, 0.0f, 0.0f);
        m_flUnk444 = 0.0f;
        m_pUnk390 = nullptr;
        m_pUnk398 = nullptr;
        m_nUnk4b8 = -1;
        m_bUnk4be = false;
        m_flUnk4c0 = 0.0f;
        m_flUnk4c4 = 0.0f;
        m_flUnk4d8 = 1.0f;
        m_flUnk4c8 = 0.0f;
        m_flUnk4cc = 0.0f;
        m_flUnk4d0 = 0.0f;
        m_flUnk4d4 = 0.0f;
        m_flUnk4dc = 1.0f;
        m_vecUnk4e0 = vec3_origin;
    }

    int32_t m_nX;          // +0x370
    int32_t m_nUnk374;     // +0x374
    int32_t m_nY;          // +0x378
    int32_t m_nUnk37c;     // +0x37c
    int32_t m_nWidth;      // +0x380; divided by the height when no aspect ratio is set (server.dll:0x4021b0)
    int32_t m_nUnk384;     // +0x384
    int32_t m_nHeight;     // +0x388
    int32_t m_nUnk38c;     // +0x38c
    void* m_pUnk390;       // +0x390; 8 bytes
    void* m_pUnk398;       // +0x398; 8 bytes
    bool m_bUnk3a0;        // +0x3a0
    float m_flUnk3a4;      // +0x3a4
    float m_flUnk3a8;      // +0x3a8
    float m_flUnk3ac;      // +0x3ac
    float m_flUnk3b0;      // +0x3b0
    bool m_bUnk3b4;        // +0x3b4
    matrix3x4_t m_matUnk3b8; // +0x3b8; copied as one block of 48 bytes
    float m_flUnk3e8;      // +0x3e8
    float m_flUnk3ec;      // +0x3ec
    Vector m_vecUnk3f0;    // +0x3f0
    Vector m_vecUnk3fc;    // +0x3fc
    Vector m_vecUnk408;    // +0x408
    Vector m_vecUnk414;    // +0x414
    Vector m_vecUnk420;    // +0x420
    Vector m_vecUnk42c;    // +0x42c
    Vector m_vecUnk438;    // +0x438
    float m_flUnk444;      // +0x444
    float m_flUnk448;      // +0x448
    float m_flUnk44c;      // +0x44c
    float m_flAspectRatio; // +0x450; 0: width / height
    float m_flUnk454;      // +0x454
    float m_flUnk458;      // +0x458
    float m_flUnk45c;      // +0x45c
    float m_flUnk460;      // +0x460
    float m_flUnk464;      // +0x464
    float m_flUnk468;      // +0x468
    float m_flUnk46c;      // +0x46c
    int32_t m_nUnk470;     // +0x470
    int32_t m_nUnk474;     // +0x474
    Vector m_vecUnk478;    // +0x478
    Vector m_vecUnk484;    // +0x484
    Vector m_vecUnk490;    // +0x490
    Vector m_vecUnk49c;    // +0x49c
    Vector m_vecUnk4a8;    // +0x4a8
    float m_flUnk4b4;      // +0x4b4
    int32_t m_nUnk4b8;     // +0x4b8
    bool m_bUnk4bc_0 : 1;  // +0x4bc
    bool m_bUnk4bc_1 : 1;
    bool m_bUnk4bc_2 : 1;
    bool m_bUnk4bc_3 : 1;
    bool m_bUnk4bc_4 : 1;
    bool m_bUnk4bc_5 : 1;
    bool m_bUnk4bc_6 : 1;
    bool m_bUnk4bc_7 : 1;
    bool m_bUnk4bd_0 : 1;  // +0x4bd
    bool m_bUnk4bd_1 : 1;
    bool m_bUnk4bd_2 : 1;
    bool m_bUnk4be;        // +0x4be
    float m_flUnk4c0;      // +0x4c0
    float m_flUnk4c4;      // +0x4c4
    float m_flUnk4c8;      // +0x4c8
    float m_flUnk4cc;      // +0x4cc
    float m_flUnk4d0;      // +0x4d0
    float m_flUnk4d4;      // +0x4d4
    float m_flUnk4d8;      // +0x4d8
    float m_flUnk4dc;      // +0x4dc
    Vector m_vecUnk4e0;    // +0x4e0
    int32_t m_nUnk4ec;     // +0x4ec
    CUtlVector<void*> m_vecUnk4f0;  // +0x4f0; plain elements of 8 bytes (server.dll:0x1f12c0 copies them), type unknown
    CRenderAttributes m_Attributes; // +0x510
};
static_assert(offsetof(CViewSetup, m_nWidth) == 0x380, "CViewSetup::m_nWidth");
static_assert(offsetof(CViewSetup, m_matUnk3b8) == 0x3b8, "CViewSetup::m_matUnk3b8");
static_assert(offsetof(CViewSetup, m_flAspectRatio) == 0x450, "CViewSetup::m_flAspectRatio");
static_assert(offsetof(CViewSetup, m_nUnk4b8) == 0x4b8, "CViewSetup::m_nUnk4b8");
static_assert(offsetof(CViewSetup, m_bUnk4be) == 0x4be, "CViewSetup::m_bUnk4be");
static_assert(offsetof(CViewSetup, m_vecUnk4f0) == 0x4f0, "CViewSetup::m_vecUnk4f0");
static_assert(offsetof(CViewSetup, m_Attributes) == 0x510, "CViewSetup::m_Attributes");
static_assert(sizeof(CViewSetup) == 0x8a0, "CViewSetup size");
