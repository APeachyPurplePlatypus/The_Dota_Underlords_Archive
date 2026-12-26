#pragma once
// src: RTTI (.?AVC_PropHMDAvatar@@, .?AVCTrackedControllerManager@@, .?AVCGameJobSystem@@,
//            .?AVCGameEntitySystem@@, .?AV?$CEntityOutputTemplate@M@@,
//            .?AVCDACDialogVariableHandlers@@ in client.dll)
//      disasm client.dll:0x88d330, 0x8a1410, 0x6e7650, 0x705b10, 0x286460, 0x0e6600 (6 unchained fns, 175 B)
// Canonical Source 2 client game systems and schema binding helpers
// (reads frozen headers 100% read-only; 0 shadow structs, 0 ODR).

#include <stddef.h>
#include <stdint.h>

#include "source2/client_prop_hmd_avatar.h"
#include "source2/game_job_system.h"
#include "source2/panorama_event.h"
#include "source2/tracked_controller_manager.h"

struct CPropAvatarTransformOut;
extern void PropHMDAvatar_MatrixToTransform(const VRMatrix3x4_t* pMat, CPropAvatarTransformOut* pOut); // src: client.dll:0xad9950

class C_PropHMDAvatarOps : public C_PropHMDAvatar {
public:
    CPropAvatarTransformOut* GetClientTransform(CPropAvatarTransformOut* pOut); // src: client.dll:0x88d330 (30 B)
};

class CTrackedControllerManagerOps : public CTrackedControllerManager {
public:
    void UpdateTrackedSystem(); // src: client.dll:0x8a1410 (49 B)
};

extern void GameJobScheduler_FlushJobs(CGameJobScheduler* pScheduler); // src: client.dll:0xc0ff10

class CGameJobSystemOps : public CGameJobSystem {
public:
    void FlushScheduler(); // src: client.dll:0x6e7650 (21 B)
};

extern void GameEntitySystem_QueryName(void* pSys, void* pOut); // src: client.dll:0x2caba0

class CGameEntitySystemNameOps {
public:
    void* QuerySystemName(void* pOut); // src: client.dll:0x705b10 (23 B)
};

extern void SchemaBinding_EnsureInit();              // src: client.dll:0x074100
extern void* SchemaBinding_Lookup(void* pTypeScope); // src: client.dll:0xbf59d0
extern void* g_pFloatEntityOutputSchemaScope;        // src: client.dll:0x102d740

template <typename T>
class CClientEntityOutputTemplate {
public:
    void* GetSchemaBinding(); // src: client.dll:0x286460 (25 B)
};

// 16-byte argument that 0x0e6600 copies whole (movups / movaps) into the by-value slot of slot 0: it is trivially
// copyable, so it is not panorama::CUtlAbstractDelegate (user copy constructor, copied member by member; p2).
// guess: struct and member names (object + handler pair of the dialog-variable dispatch).
struct DACDialogVarHandler_t {
    void* m_pObject;
    void* m_pfnHandler;
};

class IDACDialogVarDispatch {
public:
    virtual void InvokeHandler(DACDialogVarHandler_t handler); // slot 0 (+0x00)

    void DispatchDialogDelegate(const DACDialogVarHandler_t& handler); // src: client.dll:0x0e6600 (27 B, exact-refs)
};
