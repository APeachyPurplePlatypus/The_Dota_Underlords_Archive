// src: RTTI (.?AVC_GameRules@@ vtable client.dll:0xe8bea8, .?AVC_MultiplayRules@@ vtable client.dll:0xe8b908),
//      str ("%s:  CGameRules::CGameRules constructed\n" @ 0xe89eb0, "CL" @ 0xd6d9f4),
//      schema (work/schemas/client.dll.json: C_MultiplayRules sizeof 32)
// Build scope: /GL LTCG TU. g_pGameRules (client.dll:0x118eac0) and g_nLogChannelGameRules (0x115ac8c)
// are module-internal globals whose address is not taken, so vtable stores do not alias them.
// client.dll:0x29ae20 (424 B): SchemaClassBindingOpsPolyVirtualDtor<C_MultiplayRules>.

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_multiplay_rules.h"
#include "source2/schemasystem/schema_class_binding.h"

struct LoggingChannelColor {
    unsigned char r, g, b, a;
    LoggingChannelColor(int red, int green, int blue, int alpha)
        : r(static_cast<unsigned char>(red))
        , g(static_cast<unsigned char>(green))
        , b(static_cast<unsigned char>(blue))
        , a(static_cast<unsigned char>(alpha)) {}
};

extern "C" __declspec(dllimport) int LoggingSystem_RegisterLoggingChannel(
    const char* pName, void (*pfnRegisterTags)(int), int nFlags, int nSeverity, LoggingChannelColor color);

int g_nLogChannelGameRules = LoggingSystem_RegisterLoggingChannel(
    "Client", nullptr, 0, 2, LoggingChannelColor(0xb4, 0xff, 0x00, 0xff));

C_GameRules* g_pGameRules = nullptr;

C_GameRules* GetClientGameRules() {
    return g_pGameRules;
}

C_GameRules::C_GameRules() {
    g_pGameRules = this;
    if (LoggingSystem_IsChannelEnabled(g_nLogChannelGameRules, LS_MESSAGE)) {
        LoggingSystem_Log(g_nLogChannelGameRules, LS_MESSAGE, "%s:  CGameRules::CGameRules constructed\n", "CL");
    }
}

void* SchemaClassBindingOps_C_MultiplayRules(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 1:
        *static_cast<C_MultiplayRules*>(pDst) = *static_cast<const C_MultiplayRules*>(pSrc);
        return pDst;
    case 2:
        return SchemaClassNew<C_MultiplayRules>();
    case 3:
        delete static_cast<C_MultiplayRules*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstruct<C_MultiplayRules>(pDst);
    case 5:
        static_cast<C_MultiplayRules*>(pDst)->~C_MultiplayRules();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<C_MultiplayRules*>(pDst)->Unk_00();
    }
    return nullptr;
}
