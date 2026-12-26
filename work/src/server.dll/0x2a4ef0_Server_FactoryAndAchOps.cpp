// src: RTTI (.?AVCModifierFactoryDictionary@@ in server.dll);
//      str ("Attempted to destroy unknown modifier type %s!\n");
//      imp (tier0.dll!Warning);
//      reads frozen modifier_factory_dictionary.h read-only.
// Reconstructed Source 2 server modifier factory dictionary method (1 RVA / 124 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, /Iwork/include, 0 /d2*).

#include "source2/server_factory_and_ach_ops.h"

using namespace ServerFactoryAchDetail;

// server.dll:0x2a4ef0 (124 B) - CModifierFactoryDictionary::DestroyModifier
void CModifierFactoryDictionaryOps::DestroyModifier(const char* pszName, void* pModifier) {
    const CUtlFactorySymTableOps* pTable = static_cast<const CUtlFactorySymTableOps*>(&m_Factories.m_SymbolTable);
    uint16_t nSym = pTable->Find(pszName).m_nId;
    if (nSym != 0xffffu) {
        IModifierFactory* pRaw = m_Factories.m_Vector.m_Memory.m_pMemory[nSym];
        IModifierFactoryOps* pFactory = static_cast<IModifierFactoryOps*>(static_cast<void*>(pRaw));
        if (pFactory) {
            pFactory->Destroy(pModifier);
            return;
        }
    }
    Warning("Attempted to destroy unknown modifier type %s!\n", pszName);
}
