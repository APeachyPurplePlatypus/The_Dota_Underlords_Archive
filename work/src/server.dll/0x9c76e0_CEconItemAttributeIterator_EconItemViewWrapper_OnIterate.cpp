// Compiler: MSVC 14.16 (--toolset 14.16)
// src: RTTI CEconItemAttributeIterator_EconItemViewWrapper (server.dll:0x9c76e0..0x9c7980, 7 virtual OnIterateAttributeValue overloads; client.dll twins 0x932100..0x9323a0)
#include <stdint.h>
#include <stddef.h>
class CEconItemAttributeDefinition {
public:
    virtual uint16_t GetDefinitionIndex() const;
};
struct CAttributeSet {
    void* Find(uint16_t nIndex) const;
};
class Vector { public: float x, y, z; };
struct CStringAttr;
struct CDynamicRecipeAttr;
struct CSocketAttr;
struct CQuatAttr;
class IEconItemAttributeIterator {
public:
    virtual ~IEconItemAttributeIterator();
    virtual bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pDef, uint32_t unValue) = 0;
    virtual bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pDef, float flValue) = 0;
    virtual bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pDef, const CDynamicRecipeAttr* pValue) = 0;
    virtual bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pDef, const CStringAttr* pValue) = 0;
    virtual bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pDef, const Vector* pValue) = 0;
    virtual bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pDef, const CQuatAttr* pValue) = 0;
    virtual bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pDef, const CSocketAttr* pValue) = 0;
};
class CEconItemAttributeIterator_EconItemViewWrapper : public IEconItemAttributeIterator {
public:
    template <class V>
    bool Forward(const CEconItemAttributeDefinition* pDef, V value)
    {
        if (m_pHandled->Find(pDef->GetDefinitionIndex()))
            return true;
        return m_pNext->OnIterateAttributeValue(pDef, value);
    }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pDef, uint32_t unValue) override { return Forward(pDef, unValue); }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pDef, float flValue) override { return Forward(pDef, flValue); }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pDef, const CDynamicRecipeAttr* pValue) override { return Forward(pDef, pValue); }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pDef, const CStringAttr* pValue) override { return Forward(pDef, pValue); }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pDef, const Vector* pValue) override { return Forward(pDef, pValue); }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pDef, const CQuatAttr* pValue) override { return Forward(pDef, pValue); }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pDef, const CSocketAttr* pValue) override { return Forward(pDef, pValue); }
    const CAttributeSet* m_pHandled;
    IEconItemAttributeIterator* m_pNext;
};
CEconItemAttributeIterator_EconItemViewWrapper g_Wrapper;
