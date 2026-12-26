// src: str "RunTimeOfDayCommand"
// server.dll:0x3bd1d0 (425 B; twin client.dll:0x27ceb0)
#include <malloc.h>

#include "source2/client_command_args.h" // before the entity headers: CCommand is a struct
#include "source2/server_env_time_of_day2.h"
#include "source2/vscript/script_scope.h"

// Hands a console command on to the script function of the same name.
void CEnvTimeOfDay2::RunTimeOfDayCommand(const CCommandContext& context, const CCommand& args) {
    CVariant function;
    if (g_pScriptVM->GetValue(m_DynamicState.m_hScriptScope, "RunTimeOfDayCommand", &function)) {
        int nArgs = args.ArgC() - 1;
        CVariant* pArgs = nullptr;
        if (nArgs > 0) {
            // SDK stackalloc: 16 byte aligned
            size_t nBytes = (static_cast<size_t>(nArgs) * sizeof(CVariant) + 0x1Fu) & ~static_cast<size_t>(0xFu);
            uintptr_t pRaw = reinterpret_cast<uintptr_t>(_alloca(nBytes));
            pArgs = reinterpret_cast<CVariant*>((pRaw + 0x10u) & ~static_cast<uintptr_t>(0xFu));
            for (int i = 0; i < nArgs; ++i) {
                const char* pszArg = args[i + 1];
                pArgs[i].m_flags = 0;
                pArgs[i].m_type = FIELD_CSTRING;
                pArgs[i].m_pszString = pszArg;
            }
        }
        g_pScriptVM->ExecuteFunction(static_cast<HSCRIPT>(function.m_pData), pArgs, nArgs, nullptr, m_DynamicState.m_hScriptScope, true);
        for (int i = 0; i < nArgs; ++i) {
            pArgs[i].Clear();
        }
    }
    g_pScriptVM->ReleaseValue(function);
}
