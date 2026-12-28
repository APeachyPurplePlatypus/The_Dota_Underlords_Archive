// src: game/host/dac/dac_gamedefinitions.cpp (`host.dll:0x1b4700` 462 B, `0x1bdbf0` 462 B, `0x1bc7c0` 1,232 B, `0x1bcc90` 1,323 B)
// Link-time (/GL) group with prebuilt `dac_gamemessages.pb.obj` (inlines `EUnitKeyword_descriptor()` from `dac_gamemessages.pb.cc`).
// Reconstructed Source 2 Translation Unit: puzzle available-content filter templates (`DAC_SynergyData_t` and `DACUnitDef`).
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, flags=["/GL", "/Ob3", "/d2OptimizeMagicStatics-", "/fp:fast", "/Iwork/include", "/Iwork/protos/gen", "/Iwork/vendor/protobuf-3.5.1/src"]).

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <initializer_list>
#include <utility>

#include "source2/tier0_memalloc.h"
#include "source2/dac_definitions.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/fmtstr.h"
#include "dac_gamemessages.pb.h"

extern "C" {
__declspec(dllimport) int _V_strncmp(const char* s1, const char* s2, int count); // src: imp:tier0.dll!_V_strncmp
__declspec(dllimport) int V_atoi(const char* str);                                // src: imp:tier0.dll!V_atoi
}

// guess: helper names; trait accessors shared by DAC_SynergyData_t and DACUnitDef filter templates
static inline const char* GetDefName(const DAC_SynergyData_t* pDef) {
    return pDef->m_strKeywordName.Get();
}
static inline const char* GetDefName(const DACUnitDef* pDef) {
    return pDef->m_strName.Get();
}

static inline bool HasDefKeyword(const DAC_SynergyData_t* pDef, EUnitKeyword eKeyword) {
    return pDef->m_nSynergyID == static_cast<int32_t>(eKeyword);
}
static inline bool HasDefKeyword(const DACUnitDef* pDef, EUnitKeyword eKeyword) {
    return pDef->m_vecKeywords.HasElement(static_cast<int32_t>(eKeyword));
}

static inline uint32_t GetDefTier(const DAC_SynergyData_t*) {
    return static_cast<uint32_t>(-1);
}
static inline uint32_t GetDefTier(const DACUnitDef* pDef) {
    return static_cast<uint32_t>(pDef->m_nDraftTier);
}

// guess: name; linear scan returning the first definition whose name matches pszName, or nullptr
// (proven inlined callee by register allocation in host.dll:0x1b4700 and host.dll:0x1bdbf0)
template <typename T>
static inline const T* FindDefByName(const char* pszName, const CUtlVector<const T*>& vecCandidates) {
    for (int i = 0; i < vecCandidates.Count(); ++i) {
        if (strcmp(GetDefName(vecCandidates[i]), pszName) == 0) {
            return vecCandidates[i];
        }
    }
    return nullptr;
}

// guess: name (host.dll:0x1b4700 DAC_SynergyData_t 462 B 4ch; host.dll:0x1bdbf0 DACUnitDef 462 B 4ch)
template <typename T>
CUtlVector<const T*> FilterByName(const char* pszName, CUtlVector<const T*> vecCandidates) {
    const T* pFound = FindDefByName(pszName, vecCandidates);
    std::initializer_list<const T*> il = { pFound };
    CUtlVector<const T*> vecResult;
    vecResult.EnsureCapacity(static_cast<int>(il.size()));
    for (const T* const* p = il.begin(); p != il.end(); ++p) {
        vecResult.AddToTail(*p);
    }
    return vecResult;
}

// guess: name (host.dll:0x1bc7c0 DAC_SynergyData_t 1,232 B 3ch; host.dll:0x1bcc90 DACUnitDef 1,323 B 3ch)
template <typename T>
CUtlVector<const T*> FilterByOperation(const char* pszFilter, CUtlVector<const T*> vecCandidates) {
    if (strcmp(pszFilter, "all") == 0) {
        return vecCandidates;
    }

    EUnitKeyword eKeyword = EUnitKeyword_Invalid;
    EUnitKeyword_Parse(CFmtStr("EUnitKeyword_%s", pszFilter).Get(), &eKeyword);

    if (eKeyword != EUnitKeyword_Invalid) {
        CUtlVector<const T*> vecResult(std::move(vecCandidates));
        for (int i = 0; i < vecResult.Count(); ++i) {
            if (!HasDefKeyword(vecResult[i], eKeyword)) {
                vecResult.Remove(i);
                --i;
            }
        }
        return vecResult;
    }

    if (_V_strncmp(pszFilter, "tier", 4) == 0) {
        uint32_t nTier = static_cast<uint32_t>(V_atoi(pszFilter + 5));
        CUtlVector<const T*> vecResult(std::move(vecCandidates));
        for (int i = 0; i < vecResult.Count(); ++i) {
            if (GetDefTier(vecResult[i]) != nTier) {
                vecResult.Remove(i);
                --i;
            }
        }
        return vecResult;
    }

    return FilterByName<T>(pszFilter, vecCandidates);
}

template CUtlVector<const DAC_SynergyData_t*> FilterByName<DAC_SynergyData_t>(const char*, CUtlVector<const DAC_SynergyData_t*>);
template CUtlVector<const DACUnitDef*> FilterByName<DACUnitDef>(const char*, CUtlVector<const DACUnitDef*>);
template CUtlVector<const DAC_SynergyData_t*> FilterByOperation<DAC_SynergyData_t>(const char*, CUtlVector<const DAC_SynergyData_t*>);
template CUtlVector<const DACUnitDef*> FilterByOperation<DACUnitDef>(const char*, CUtlVector<const DACUnitDef*>);
