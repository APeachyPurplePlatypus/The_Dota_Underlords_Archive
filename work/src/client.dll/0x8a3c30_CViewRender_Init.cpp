// src: RTTI .?AVCViewRender@@ (client.dll vtable 0xe436a0); public Source SDK 2013 game/client/view.cpp
//   CViewRender::Init 0x8a3c30 (318 B; slot 0)
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "../../include/source2/client_viewrender.h"
#include "../../include/source2/mathlib_types.h"
#include "../../include/source2/mathlib_vector_inlines.h"
#include "../../include/source2/mathlib_vmatrix.h"

// src: public Source SDK tempent.h (C_TempEntsSystem, client.dll vtable 0xea55a8)
class ITempEnts {
public:
    virtual ~ITempEnts();
    virtual void Init();     // slot 1 (+0x08)
    virtual void Shutdown(); // slot 2 (+0x10): client.dll:0x8a3ebe
};
extern ITempEnts g_TempEnts; // src: client.dll:0x10c8060
static inline ITempEnts* TempEnts() { return &g_TempEnts; }

// The view of the current frame (names and order: public Source SDK view.cpp)
extern Vector g_vecRenderOrigin;     // src: client.dll:0x1179d78
extern QAngle g_vecRenderAngles;     // src: client.dll:0x1179d88
extern Vector g_vecPrevRenderOrigin; // src: client.dll:0x1179d98
extern QAngle g_vecPrevRenderAngles; // src: client.dll:0x1179da8
extern Vector g_vecVForward;         // src: client.dll:0x1179db8
extern Vector g_vecVRight;           // src: client.dll:0x1179dc8
extern Vector g_vecVUp;              // src: client.dll:0x1179dd8
extern VMatrix g_matCamInverse;      // src: client.dll:0x1179df0

// src: public Source SDK vmatrix.h (out of line in this build), client.dll:0xadef30
void MatrixSetIdentity(VMatrix& dst);

// client.dll:0x8a3c30 (318 B)
void CViewRender::Init() {
    TempEnts()->Init();

    g_vecRenderOrigin.Init();
    g_vecRenderAngles.Init();
    g_vecPrevRenderOrigin.Init();
    g_vecPrevRenderAngles.Init();
    g_vecVForward.Init();
    g_vecVRight.Init();
    g_vecVUp.Init();
    MatrixSetIdentity(g_matCamInverse);

    m_ResetState.Reset();
}
