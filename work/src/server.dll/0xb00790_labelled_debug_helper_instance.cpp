// src: str "C:\buildworker\dac_rel_win64\build\src\bonesetup\clabelleddebughelper.cpp" lines 0x5e and 0x71;
//      server.dll:0xb00790, 0xb01390 / client.dll:0xa35730, 0xa36330
// Canonical recipe: area=tier1 (`14.29.30148`, `--profile valve`, `/Ob3 /fp:fast`).

#include <stdlib.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/debug_visualizer_abstime.h"
#include "source2/tier0_fastmutex.h"

// guess: names. A registry of module objects by 32-bit id behind slot 29 of the interface at server.dll:0x12545d8
class ISharedObjectRegistry {
public:
    virtual void v00() = 0;
    virtual void Register(uint32_t nObjectId, void* pObject, int nFlags) = 0; // slot 1
    virtual void Unregister(uint32_t nObjectId) = 0;                          // slot 2
    virtual void* Find(uint32_t nObjectId) = 0;                               // slot 3
};

class ISharedObjectRegistryOwner {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual ISharedObjectRegistry* GetObjectRegistry(); // slot 29 (+0xe8)
};
extern ISharedObjectRegistryOwner* g_pSharedObjectRegistryOwner; // src: server.dll:0x12545d8

static const uint32_t k_nLabelledDebugHelperId = 0xac5a8d9e;

#define CLABELLEDDEBUGHELPER_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\bonesetup\\clabelleddebughelper.cpp"

extern CThreadFastMutex g_LabelledDebugHelperMutex;  // src: server.dll:0x1250308
extern CLabelledDebugHelper* g_pLabelledDebugHelper; // src: server.dll:0x124ff80

void ReleaseLabelledDebugHelper() { // src: server.dll:0xb01390, client.dll:0xa36330 (188 B x2)
    CAutoLockT<CThreadFastMutex> lock(g_LabelledDebugHelperMutex, CLABELLEDDEBUGHELPER_FILE, 0x71);
    if (g_pLabelledDebugHelper) {
        if (g_pSharedObjectRegistryOwner) {
            g_pSharedObjectRegistryOwner->GetObjectRegistry()->Unregister(k_nLabelledDebugHelperId);
        }
        g_pLabelledDebugHelper = nullptr;
    }
}

CLabelledDebugHelper* GetLabelledDebugHelper() { // src: server.dll:0xb00790, client.dll:0xa35730 (354 B x2)
    CAutoLockT<CThreadFastMutex> lock(g_LabelledDebugHelperMutex, CLABELLEDDEBUGHELPER_FILE, 0x5e);
    if (!g_pLabelledDebugHelper) {
        g_pLabelledDebugHelper = static_cast<CLabelledDebugHelper*>(g_pSharedObjectRegistryOwner->GetObjectRegistry()->Find(k_nLabelledDebugHelperId));
        if (!g_pLabelledDebugHelper) {
            g_pLabelledDebugHelper = new CLabelledDebugHelper;
            g_pSharedObjectRegistryOwner->GetObjectRegistry()->Register(k_nLabelledDebugHelperId, g_pLabelledDebugHelper, 0);
            atexit(ReleaseLabelledDebugHelper);
        }
    }
    return g_pLabelledDebugHelper;
}
