#include "source2/vscript_binding_g15.h"

using VectorGetter = Vector (CScriptBoundObject::*)();

// src: guess - VScript binding for a no-argument member returning a Vector (server.dll:0x4323f0)
bool ScriptBind_ReturnVector(VectorGetter getter, CScriptBoundObject* pContext,
                             CScriptVariant*, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 0 || !pReturn || !pContext) {
        return false;
    }

    ScriptVariant_CommitReturn((pContext->*getter)(), pReturn);
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
