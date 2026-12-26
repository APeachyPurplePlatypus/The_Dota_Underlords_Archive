// src: public Source SDK game/client cl_showents ("Ent %3d: %s class %s name %s\n"); registered at client.dll:0x47126.
#include "../../include/source2/client_command_args.h"
#include "../../include/source2/client_entity_index_lookup.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int maxLen, const char* pFormat, ...); // src: imp:tier0.dll!V_snprintf
__declspec(dllimport) void ConMsg(const char* pMsg, ...);                                         // src: imp:tier0.dll!?ConMsg@@YAXPEBDZZ

inline const char* STRING(const char* psz) { return psz ? psz : ""; } // public SDK name (string_t)

// src: public SDK public/client_class.h; only the first member is used here
class ClientClass {
public:
    const char* m_pNetworkName; // +0x00
};

// client.dll:0x820310 (352 B)
void CC_CL_ShowEnts(const CCommandContext& context, const CCommand& args) {
    for (int i = 0; i < g_pClientEntitySystem->m_nMaxNetworkedIndex + 1; i++) {
        char entname[256], entclass[256];
        C_BaseEntity* pEnt = ClientEntityByIndex(CEntityIndex(i));
        if (pEnt) {
            entname[0] = '\0';
            V_snprintf(entclass, sizeof(entclass), "'%s'", pEnt->GetClientClass()->m_pNetworkName);
            ConMsg("Ent %3d: %s class %s name %s\n", i, entname, entclass, STRING(STRING(pEnt->m_pEntity->m_name)));
        } else {
            V_snprintf(entname, sizeof(entname), "(missing), ");
            V_snprintf(entclass, sizeof(entclass), "(missing)");
        }
    }
}
