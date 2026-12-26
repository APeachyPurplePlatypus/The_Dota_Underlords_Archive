// src: RTTI (.?AVCSchemaRegistration_server@@ in server.dll, COL off=0x0);
//      str ("server.dll", "server");
//      disasm server.dll:0xa73ac0 (272 B).
// Reconstructed Source 2 server CSchemaRegistration_server method (1 RVA / 272 B):
//   RegisterSchema (0xa73ac0, 272 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_schema_registration.h"

// server.dll:0xa73ac0 (272 B)
bool CSchemaRegistration_server::RegisterSchema(IServerSchemaSystem* pSchemaSystem, int32_t nPass, void* pContext) {
    if (nPass == 0) {
        InitRegistration();
    } else if (nPass == 1) {
        pSchemaSystem->RegisterClasses("server.dll", "server", &g_ServerSchemaRegCookie, 0xbbu, &g_ServerSchemaClasses);
        pSchemaSystem->RegisterEnums("server.dll", "server", &g_ServerSchemaRegCookie, 0xbbu, &g_ServerSchemaEnums);
    } else if (nPass == 2) {
        if (!pSchemaSystem->InstallBindings("server.dll", "server", &g_ServerSchemaRegCookie, 0xbbu, &g_ServerSchemaBindings, pContext)) {
            return false;
        }
    } else if (nPass == 3) {
        pSchemaSystem->PostInstallBindings(&g_ServerSchemaBindings);
    }
    ++g_nServerSchemaRegPass;
    return true;
}
