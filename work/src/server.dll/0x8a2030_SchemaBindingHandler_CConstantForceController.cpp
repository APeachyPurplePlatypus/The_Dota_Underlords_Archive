// src: str ("CConstantForceController"), server.dll:0x8a2030 (73 B)
#include <cstdint>

struct ISchemaSystem_8a2030 {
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

struct CSchemaBindContext_8a2030 {
    virtual void* InvokeDefault() { return nullptr; }
    uint8_t m_aPrefix[0x48];
    ISchemaSystem_8a2030* m_pSchemaSystem;
};

extern void* g_pSchemaBinding_CConstantForceController;

void* SchemaBindingHandler_CConstantForceController(int32_t nOp, CSchemaBindContext_8a2030* pCtx) {
    switch (nOp) {
    case 0:
        g_pSchemaBinding_CConstantForceController = pCtx->m_pSchemaSystem->FindBinding("CConstantForceController");
        return pCtx;
    case 6:
        return pCtx->InvokeDefault();
    default:
        return nullptr;
    }
}
