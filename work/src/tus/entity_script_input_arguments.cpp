// The arguments of a script function that an entity input names: "function" or "function;key value ..."
// src: client.dll:0xa688a0, server.dll:0xb197a0 (1005 B); str "value { %s }", "Encountered malformed keys in call to CallScriptFunction : \"%s\"!\n"
#include <string.h>

#include "source2/engine_entityio_p23.h"
#include "source2/entity_script_scope.h"
#include "source2/tier1/keyvalues.h"

extern int LOG_VScript; // src: client.dll:0x112df14
template <int N> void FormatToBuffer(char* pDest, const char* pFormat, ...); // src: client.dll:0xa66750 (N = 1024)
void KeyValuesToScriptTable(KeyValues* pKeyValues, IScriptVM* pVM, HSCRIPT hTable); // src: client.dll:0x2f68b0 guess: name

// The argument of the script input handlers. guess: name; read at client.dll:0xa688a0. Unlike inputdata_t it starts with another
// pointer and has the value by pointer.
struct InputCallData {
    CEntityInstance* m_pUnk;
    CEntityInstance* pActivator; // +0x08
    CEntityInstance* pCaller;    // +0x10
    const CVariant* pValue;      // +0x18
    int nOutputID;               // +0x20
};

inline HSCRIPT GetScriptInstance(CEntityInstance* pEntity) { // as client.dll:0xa69410
    if (!pEntity->m_pEntity->m_nReserved28)
        reinterpret_cast<HSCRIPT&>(pEntity->m_pEntity->m_nReserved28) = g_EntityScriptScope.CreateScriptInstance(pEntity, nullptr);
    return reinterpret_cast<HSCRIPT&>(pEntity->m_pEntity->m_nReserved28);
}

inline HSCRIPT ToHScript(CEntityInstance* pEntity) { return pEntity ? GetScriptInstance(pEntity) : nullptr; } // public SDK

void CEntityScriptIO::ParseScriptInput(const void* pInputData, bool, CEntityScriptCallArgs* pOut) {
    const InputCallData* pInput = static_cast<const InputCallData*>(pInputData);
    IScriptVM* pVM = g_pScriptVM;
    pOut->m_pszFuncName = pInput->pValue->ToString();

    KeyValues* pKeyValues = nullptr;
    CVariant valueTable;
    HSCRIPT hValueTable = nullptr;
    if (const char* pszArguments = strchr(pOut->m_pszFuncName, ';')) {
        int nLength = static_cast<int>(pszArguments - pOut->m_pszFuncName);
        memcpy(pOut->m_szScratch, pOut->m_pszFuncName, nLength);
        pOut->m_szScratch[nLength] = 0;
        pOut->m_pszFuncName = pOut->m_szScratch;

        char szKeys[1024];
        FormatToBuffer<1024>(szKeys, "value { %s }", pszArguments + 1);
        pKeyValues = new KeyValues("");
        if (!pKeyValues->LoadFromBuffer("value", szKeys)) {
            if (LoggingSystem_IsChannelEnabled(LOG_VScript, static_cast<LoggingSeverity_t>(2)))
                LoggingSystem_Log(LOG_VScript, static_cast<LoggingSeverity_t>(2), "Encountered malformed keys in call to CallScriptFunction : \"%s\"!\n", pInput->pValue->ToString());
            pKeyValues->deleteThis();
            pKeyValues = nullptr;
        } else if (pKeyValues) {
            pVM->CreateTable(valueTable);
            hValueTable = static_cast<HSCRIPT>(valueTable.m_pData);
            if (hValueTable) {
                KeyValuesToScriptTable(pKeyValues, pVM, hValueTable);
                hValueTable = static_cast<HSCRIPT>(valueTable.m_pData);
            }
        }
    }

    CVariant argument;
    pVM->CreateTable(argument);
    HSCRIPT hArgument = static_cast<HSCRIPT>(argument.m_pData);
    pVM->SetValue(hArgument, "activator", CVariant(ToHScript(pInput->pActivator)));
    pVM->SetValue(hArgument, "caller", CVariant(ToHScript(pInput->pCaller)));
    pVM->SetValue(hArgument, "value", valueTable);
    pVM->SetValue(hArgument, "outputid", CVariant(pInput->nOutputID));

    pOut->m_hScope = hArgument;
    pOut->m_hArgTable = hValueTable;
    pOut->m_pKeyValues = reinterpret_cast<CKeyValuesDeleteOps*>(pKeyValues);
}
