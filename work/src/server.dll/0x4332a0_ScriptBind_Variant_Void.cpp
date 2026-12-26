// src: disasm server.dll:0x4332a0 (196 B); VScript ScriptBindingFunc wrapper returning CScriptVariant by value,
//      sibling of server.dll:0x432200, 0x4322f0, 0x433420, 0x433650
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/vscript_binding_g15.h"

struct CScriptVariantCopy : public CScriptVariant {
    CScriptVariantCopy() : CScriptVariant() {}
    CScriptVariantCopy(const CScriptVariant& rhs) : CScriptVariant() {
        rhs.AssignTo(this);
    }
};

typedef CScriptVariant (CScriptBoundObject::*Fn_RVariant)();

// src: guess - VScript member-function binding wrapper returning CScriptVariant by value (server.dll:0x4332a0)
bool ScriptBind_Variant_Void(Fn_RVariant pfn, CScriptBoundObject* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 0 || !pReturn || !pContext) {
        return false;
    }
    ScriptVariant_CommitReturn(CScriptVariantCopy((pContext->*pfn)()), pReturn);
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
