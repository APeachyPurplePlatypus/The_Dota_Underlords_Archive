// src: RTTI (6 client.dll game systems, schema helpers, and UI helpers < 0xa44650)
//      disasm client.dll:0x88d330, 0x8a1410, 0x6e7650, 0x705b10, 0x286460, 0x0e6600 (6 unchained fns, 175 B)
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_systems_factory_ops.h"

// client.dll:0x88d330 (30 B)
CPropAvatarTransformOut* C_PropHMDAvatarOps::GetClientTransform(CPropAvatarTransformOut* pOut) {
    PropHMDAvatar_MatrixToTransform(&m_mClientTransform, pOut);
    return pOut;
}

// client.dll:0x8a1410 (49 B)
void CTrackedControllerManagerOps::UpdateTrackedSystem() {
    if (g_pVRSystemB && g_pVRSystemB->IsActive()) {
        g_pVRSystemB->v15();
    }
}

// client.dll:0x6e7650 (21 B)
void CGameJobSystemOps::FlushScheduler() {
    GameJobScheduler_FlushJobs(GetGlobalGameJobScheduler());
}

// client.dll:0x705b10 (23 B)
void* CGameEntitySystemNameOps::QuerySystemName(void* pOut) {
    GameEntitySystem_QueryName(this, pOut);
    return pOut;
}

// client.dll:0x286460 (25 B)
template <>
void* CClientEntityOutputTemplate<float>::GetSchemaBinding() {
    SchemaBinding_EnsureInit();
    return SchemaBinding_Lookup(g_pFloatEntityOutputSchemaScope);
}

// client.dll:0x0e6600 (27 B, exact-refs)
void IDACDialogVarDispatch::DispatchDialogDelegate(const DACDialogVarHandler_t& handler) {
    InvokeHandler(handler);
}
