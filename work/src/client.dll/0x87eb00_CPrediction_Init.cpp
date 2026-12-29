// src: RTTI (.?AVCPrediction@@ in client.dll, vtable 0xe8e738 slot 3);
//      public Source SDK game/client/prediction.cpp CPrediction::Init (client.dll:0x87eb00, 249 B).
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-`).

#include <stddef.h>
#include <stdint.h>

#include "source2/client_prediction.h"
#include "source2/interfaces/ivconcomm.h"
#include "source2/tier0_memalloc.h"
#include "source2/tier1/convar.h"
#include "source2/tier1/tier1_string_less.h"
#include "source2/tier1/utldict.h"

class CGlobalConfigValueRegistry {
public:
    static void HookUpConfigValues(); // src: client.dll:0xc061f0
};

extern void* g_pConfigSystem; // src: client.dll:0x111bbd0; guess: name
void ConVar_RegisterTier1(uint64_t nCVarFlag, IConCommandBaseAccessor* pAccessor); // src: client.dll:0xbf9d30

// public Source SDK ConVar_ServerBounded (cl_predict overrides GetIntVirtualized at client.dll:0x8182f0)
class CBoundedCvar_Predict : public ConVar {
public:
    float GetFloatVirtualized() const override; // slot 13, client.dll:0x87e7e0
    int GetIntVirtualized() const override;     // slot 14, client.dll:0x8182f0
};
extern CBoundedCvar_Predict cl_predict; // src: client.dll:0x1175a70

// src: guess - prediction copy symbol/field state allocated by CPrediction::Init (client.dll:0x87eb87, sizeof 0x48)
struct CPredictionCopyState {
    int32_t m_nSymbolCount;                // +0x00
    int32_t m_nTableFlags;                 // +0x04
    void* m_pStringList;                   // +0x08
    int32_t m_nStringAlloc;                // +0x10
    int32_t m_nStringGrow;                 // +0x14
    CUtlDict<int, int> m_dictSymbols;      // +0x18

    CPredictionCopyState()
        : m_nSymbolCount(0)
        , m_nTableFlags(0)
        , m_pStringList(nullptr)
        , m_nStringAlloc(0)
        , m_nStringGrow(0) {
        m_dictSymbols.m_Elements.SetLessFunc(CaseInsensitiveStringLessFunc);
    }
};
static_assert(sizeof(CPredictionCopyState) == 0x48, "CPredictionCopyState size");

// client.dll:0x87eb00 (249 B, slot 3)
int CPrediction::Init() {
    if (g_pConfigSystem) {
        CGlobalConfigValueRegistry::HookUpConfigValues();
    }
    if (g_pCVar) {
        ConVar_RegisterTier1(0, nullptr);
    }

    const ConVar* pPredict = &cl_predict;
    m_bOldCLPredictValue = pPredict->GetIntVirtualized() != 0;
    m_bCLPredictValue = m_bOldCLPredictValue;

    for (int i = 0; i < (sizeof(m_Split) / sizeof(m_Split[0])); ++i) {
        m_Split[i].m_nSplitSlot = i;
    }

    m_pCopyState = new CPredictionCopyState();

    if (g_pVConComm) {
        g_pVConComm->RegisterDataReceived('PRDC', 1, this);
    }

    return 1;
}
