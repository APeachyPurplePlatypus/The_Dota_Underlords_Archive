// src: str ("CResponseCriteriaSet"), server.dll:0x7b2650 (73 B)
#include <cstdint>

struct ISchemaSystem_7b2650 {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void* FindBinding(const char* pszName) { return nullptr; }
};

struct CSchemaBindContext_7b2650 {
    virtual void* InvokeDefault() { return nullptr; }
    uint8_t m_aPrefix[0x48];
    ISchemaSystem_7b2650* m_pSchemaSystem;
};

extern void* g_pSchemaBinding_CResponseCriteriaSet;

void* SchemaBindingHandler_CResponseCriteriaSet(int32_t nOp, CSchemaBindContext_7b2650* pCtx) {
    switch (nOp) {
    case 0:
        g_pSchemaBinding_CResponseCriteriaSet = pCtx->m_pSchemaSystem->FindBinding("CResponseCriteriaSet");
        return pCtx;
    case 6:
        return pCtx->InvokeDefault();
    default:
        return nullptr;
    }
}
