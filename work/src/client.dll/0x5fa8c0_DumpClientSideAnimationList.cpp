// src: str "Ents Registered for Client Side Animation: %i\n", "-------------------\n", "%i: %s - %s - %i\n";
//      client.dll:0x5fa8c0 (239 B, 3 chunks)
#include "source2/client_base_animating_controller.h"
#include "source2/tier1/utlvector.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);
extern const char* EntityIdentity_GetClassname(const CEntityIdentity* pIdentity); // src: client.dll:0xa6a7c0

// src: guess - entry of g_ClientSideAnimationList (stride 0x10 at client.dll:0x5fa980)
struct ClientSideAnimationEntry_t {
    C_BaseAnimatingController* m_pController; // +0x00
    uint32_t m_nFlags;                        // +0x08
};
static_assert(sizeof(ClientSideAnimationEntry_t) == 0x10, "ClientSideAnimationEntry_t size");

extern CUtlVector<ClientSideAnimationEntry_t> g_ClientSideAnimationList; // src: client.dll:0x1151ef8

// src: guess - dumps entities registered for client-side animation (Source 2 ConCommand callback)
struct CCommandContext;
class CCommand;
void DumpClientSideAnimationList(const CCommandContext& context, const CCommand& args) {
    int nCount = g_ClientSideAnimationList.Count();
    Msg("Ents Registered for Client Side Animation: %i\n", nCount);
    Msg("-------------------\n");
    for (int i = 0; i < nCount; ++i) {
        C_BaseEntity* pEnt = g_ClientSideAnimationList[i].m_pController->GetOwner();
        if (pEnt->ShouldDraw()) {
            CEntityIdentity* pIdentity = pEnt->m_pEntity;
            const char* pszDesignerName = pIdentity->m_designerName ? pIdentity->m_designerName : "";
            const char* pszClassname = EntityIdentity_GetClassname(pIdentity);
            Msg("%i: %s - %s - %i\n", i, pszClassname, pszDesignerName, pEnt->GetEntityIndex().m_nValue);
        }
    }
    Msg("-------------------\n");
}
