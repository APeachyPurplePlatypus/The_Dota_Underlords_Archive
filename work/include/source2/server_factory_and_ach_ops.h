#pragma once
// src: RTTI (.?AVCModifierFactoryDictionary@@ in server.dll);
//      str ("Attempted to destroy unknown modifier type %s!\n");
//      imp (tier0.dll!Warning);
//      reads frozen modifier_factory_dictionary.h read-only.
// Standalone Source 2 server modifier factory dictionary operations header.

#include <stddef.h>
#include <stdint.h>

#include "source2/modifier_factory_dictionary.h"

extern "C" __declspec(dllimport) void Warning(const char* pszFmt, ...);

namespace ServerFactoryAchDetail {

struct CFactorySymId {
    uint16_t m_nId;
    CFactorySymId(uint16_t nId) : m_nId(nId) {}
};

class CUtlFactorySymTableOps : public CUtlFactorySymbolTable {
public:
    CFactorySymId Find(const char* pszName) const; // src: server.dll:0xbe9410
};
static_assert(sizeof(CUtlFactorySymTableOps) == sizeof(CUtlFactorySymbolTable), "CUtlFactorySymTableOps size");

class IModifierFactoryOps {
public:
    virtual void* Create();                 // slot 0 (+0x00)
    virtual void Destroy(void* pModifier);  // slot 1 (+0x08)
};

} // namespace ServerFactoryAchDetail

class CModifierFactoryDictionaryOps : public CModifierFactoryDictionary {
public:
    void DestroyModifier(const char* pszName, void* pModifier); // server.dll:0x2a4ef0 (124 B)
};
static_assert(sizeof(CModifierFactoryDictionaryOps) == sizeof(CModifierFactoryDictionary), "CModifierFactoryDictionaryOps size");
