// Atexit destructors of the function-local dictionaries behind the modifier and talent registration (server.dll:0x12d2300 and
// the talent twin): the members of CUtlStringMap in reverse order (symbol table, then the vector).
// src: RTTI .?AVCModifierFactoryDictionary@@, .?AVCTalentFactoryDictionary@@. The classes are those of
//      source2/modifier_factory_dictionary.h without its declared `= default` destructor: that declaration makes the compiler
//      restore the vtable first, which the shipped destructors do not do.
// Recipe: game area, 14.29.30148 valve /Ob3 /fp:fast (/d2OptimizeMagicStatics- omitted: .text$yd is outside link_domains).
#include "../../include/source2/tier1/utlstringmap.h"

class IModifierFactory;
class ITalentFactory;

class CModifierFactoryDictionary {
public:
    virtual void InstallFactory(IModifierFactory* pFactory, const char* pClassName); // server.dll:0x2a4dd0
    CUtlStringMap<IModifierFactory*> m_Factories; // +0x08
};
static_assert(sizeof(CModifierFactoryDictionary) == 0xa0, "CModifierFactoryDictionary size");

class CTalentFactoryDictionary {
public:
    virtual void InstallFactory(ITalentFactory* pFactory, const char* pClassName); // server.dll:0x34d3e0
    CUtlStringMap<ITalentFactory*> m_Factories; // +0x08
};
static_assert(sizeof(CTalentFactoryDictionary) == 0xa0, "CTalentFactoryDictionary size");

CModifierFactoryDictionary* GetModifierFactoryDictionary() {
    static CModifierFactoryDictionary s_Dictionary; // destructor server.dll:0xc3b9a0
    return &s_Dictionary;
}

CTalentFactoryDictionary* GetTalentFactoryDictionary() {
    static CTalentFactoryDictionary s_Dictionary; // destructor server.dll:0xc3c650
    return &s_Dictionary;
}
