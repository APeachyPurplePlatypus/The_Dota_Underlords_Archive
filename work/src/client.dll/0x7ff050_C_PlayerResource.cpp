// src: RTTI (.?AVC_PlayerResource@@ in client.dll, vtable 0xe7b970 for IGameResources @ +0x4d8;
//      work/schemas/client.dll.json C_PlayerResource)
// Reconstructed Source 2 C_PlayerResource methods (2 RVAs in client.dll):
//   OnResourceCreated (0x7fea00, 27 B), IsLocalPlayer (0x7ff050, 51 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_entities.h"

class C_LocalPlayerEntity {
public:
    void GetEntityIndex(int32_t* pOutIndex); // src: client.dll:0xa67e20
};
extern C_LocalPlayerEntity* g_pLocalPlayerEntity; // src: client.dll:0x11622d8

// client.dll:0x7fea00 (27 B)
void C_PlayerResource::OnResourceCreated() {
    BaseResourceInit();
    ResetResource();
}

// client.dll:0x7ff050 (51 B)
bool C_PlayerResource::IsLocalPlayer(int iIndex) {
    if (!g_pLocalPlayerEntity) {
        return false;
    }
    int32_t nLocalIndex;
    g_pLocalPlayerEntity->GetEntityIndex(&nLocalIndex);
    return nLocalIndex == iIndex;
}
