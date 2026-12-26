// src: str "An RR_Concept couldn't find its string in the symbol table!\n" (server.dll:0xbd6fa0);
//      public counterpart: Source SDK 2013 responserules/runtime/rr_speechconcept.cpp.
// server.dll:0xbd6f20 CRR_Concept::CRR_Concept(const char*) (113 B), 0xbd6fa0 CRR_Concept::GetStringConcept (118 B).
#include "../../include/source2/tier1/utlsymbol.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning

// The shared header still spells the tier1 symbol table CUtlSymbolTable (it is the SDK's CUtlSymbolTable).
typedef CUtlSymbolTable CRR_ConceptSymbolTable;

// src: public SDK rr_speechconcept.h
class CRR_Concept {
public:
    CRR_Concept(const char* fromString);
    const char* GetStringConcept() const;

    CUtlSymbol m_iConcept; // +0x00
};

CRR_ConceptSymbolTable* g_pRRConceptTable = NULL; // src: server.dll .data 0x125a5b0

static void InitializeRRConceptTable() {
    if (g_pRRConceptTable == NULL) {
        g_pRRConceptTable = new CRR_ConceptSymbolTable(64, 64, true);
    }
}

CRR_Concept::CRR_Concept(const char* fromString) {
    InitializeRRConceptTable();
    m_iConcept = g_pRRConceptTable->AddString(fromString);
}

const char* CRR_Concept::GetStringConcept() const {
    InitializeRRConceptTable();
    const char* retval = g_pRRConceptTable->String(m_iConcept);
    if (retval == NULL) {
        Warning("An RR_Concept couldn't find its string in the symbol table!\n");
        retval = "";
    }
    return retval;
}
