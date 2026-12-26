// src: str "CAI_Expresser" (0xefa608), "CUtlVector" (0xc8d8c8)
#include <cstdint>

class ISchemaSystemTypeScope_7b26a0
{
public:
    virtual void Slot00() = 0;
    virtual void Slot08() = 0;
    virtual void Slot10() = 0;
    virtual void Slot18() = 0;
    virtual void Slot20() = 0;
    virtual void Slot28() = 0;
    virtual void* FindOrCreatePointerType(void* pPointee) = 0;
    virtual void Slot38() = 0;
    virtual void Slot40() = 0;
    virtual void* FindOrCreateGenericType(
        const char* pszName,
        uint32_t nSize,
        uint8_t nAlign,
        uint16_t nFlags,
        void* pElementType,
        void* pManipulator) = 0;
    virtual void Slot50() = 0;
    virtual void Slot58() = 0;
    virtual void* FindDeclaredClass(const char* pszName) = 0;
};

struct CSchemaRegistrationContext_7b26a0
{
    void* (*const* m_pVTable)(CSchemaRegistrationContext_7b26a0*);
    uint8_t m_aReserved[0x48];
    ISchemaSystemTypeScope_7b26a0* m_pTypeScope;
};

extern uint8_t g_UtlVectorExpresserManipulator[];
extern void* g_pUtlVectorExpresserSchemaType;

void* SchemaRegisterUtlVectorCAIExpresser(int32_t nOp, CSchemaRegistrationContext_7b26a0* pContext)
{
    switch (nOp)
    {
    case 0:
    {
        ISchemaSystemTypeScope_7b26a0* pScope = pContext->m_pTypeScope;
        void* pClass = pScope->FindDeclaredClass("CAI_Expresser");
        void* pPtr = pScope->FindOrCreatePointerType(pClass);
        g_pUtlVectorExpresserSchemaType = pScope->FindOrCreateGenericType(
            "CUtlVector",
            0x18u,
            8u,
            8u,
            pPtr,
            g_UtlVectorExpresserManipulator);
        return pContext;
    }
    case 6:
        return pContext->m_pVTable[0](pContext);
    default:
        return nullptr;
    }
}
