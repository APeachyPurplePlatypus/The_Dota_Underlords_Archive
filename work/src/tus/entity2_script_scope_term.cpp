// CScriptScope::Term
// src: server.dll:0x3c0dd0, client.dll:0x27f300; public Source SDK 2013 ivscript.h CScriptScopeT::Term
#include "source2/vscript/script_scope.h"

void CScriptScope::Term() {
    if (m_hScope) {
        IScriptVM* pVM = g_pScriptVM;
        if (pVM) {
            for (int i = 0; i < m_FuncHandles.Count(); ++i) {
                pVM->ReleaseFunction(*m_FuncHandles[i]);
                *m_FuncHandles[i] = nullptr;
            }
        }
        m_FuncHandles.Purge();
        if (m_hScope && pVM && !(m_flags & EXTERNAL)) {
            pVM->ReleaseScope(m_hScope);
        }
        m_hScope = nullptr;
    }
    m_flags = 0;
}
