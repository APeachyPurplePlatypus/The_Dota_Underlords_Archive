// src: str `public/ordered_constructor.h`, "Intentionally vague touch behavior for %p\n", "Release", "host";
//      imp:tier0.dll!Plat_DebugPrint;
//      host.dll:0x1edc80 (312B), 0x1edea0 (62B), server.dll:0x992db0/0x992fd0, client.dll:0x8d8a10/0x8d8c30 (3-DLL shared).
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).

#include <intrin.h>
#include "source2/tier1/tier1_ordered_constructor.h"

static char s_szModuleTag[16];
// volatile: interlocked atomic flag (lock cmpxchg bts bit 30 in host.dll:0x1edc80)
static volatile long s_nModuleInitFlag = 0;

template <typename TModuleTag>
int QueryModuleBuildProperty(int nProp, ModuleBuildPropertyValue* pOut) {
    long old = _InterlockedOr(&s_nModuleInitFlag, 0x40000000);
    if (old == static_cast<long>(0xbfffffffu)) {
        Plat_DebugPrint("Intentionally vague touch behavior for %p\n", s_szModuleTag);
    }
    switch (nProp) {
    case 0:
        pOut->m_nType = 0;
        pOut->m_pszVal = "Release";
        return 1;
    case 3:
    case 4:
        pOut->m_nType = 0;
        pOut->m_pszVal = TModuleTag::Name();
        return 1;
    case 1:
    case 5:
        pOut->m_nType = 1;
        pOut->m_nVal = 0;
        return 1;
    case 2:
    case 6:
        pOut->m_nType = 1;
        pOut->m_nVal = 1;
        return 1;
    case 7:
        pOut->m_nType = 1;
        pOut->m_nVal = 2;
        return 1;
    case 8:
        return 0;
    default:
        return 0;
    }
}

template int QueryModuleBuildProperty<HostModuleBuildTag>(int nProp, ModuleBuildPropertyValue* pOut);
template int QueryModuleBuildProperty<ServerModuleBuildTag>(int nProp, ModuleBuildPropertyValue* pOut);
template int QueryModuleBuildProperty<ClientModuleBuildTag>(int nProp, ModuleBuildPropertyValue* pOut);

void OrderedConstructor_InstallCrtHandlers(COrderedConstructorState* pState) {
    if ((pState->m_nFlags & 0x22000000) == 0x20000000) {
        _set_purecall_handler(&OrderedConstructor_PurecallHandler);
        _set_invalid_parameter_handler(&OrderedConstructor_InvalidParamHandler);
        _InterlockedAnd(&pState->m_nFlags, static_cast<long>(0xdfffffffu));
    }
}
