#pragma once
// Server-side player network structs (public Source SDK 2013 playernet_vars.h). The client classes of the same shape
// (C_fogplayerparams_t ...) and the structs shared by both modules (audioparams_t) are in client_entities.h.
// src: RTTI .?AUfogplayerparams_t@@; schema fogplayerparams_t (server.dll, sizeof 0x40); vtable server.dll:0xe2bd20
//      (binding getter + three empty stubs); schema class ops server.dll:0x3dd940 (op 0 registers CHandle<CFogController>
//      for m_hCtrl, op 1 reports offset 8 and copies the rest plainly).
// A source that includes this header defines GAME_DLL first (networkvar.h).
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class ISchemaSystemTypeScope;
class CFogController;

struct fogplayerparams_t {
    typedef fogplayerparams_t ThisClass;
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    virtual CSchemaClassBinding* Schema_DynamicBinding();                                                             // slot 0
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 1
    virtual void Unk_2(); // slot 2 (+0x10) shared empty stub
    virtual void Unk_3(); // slot 3 (+0x18) shared empty stub

    fogplayerparams_t() {
        m_hCtrl.Set(CHandle<CFogController>());
        m_flTransitionTime = -1.0f;
        m_OldColor.SetRawColor(0);
        m_flOldStart = 0.0f;
        m_flOldEnd = 0.0f;
        m_flOldMaxDensity = 1.0f;
        m_flOldHDRColorScale = 1.0f;
        m_flOldFarZ = 0;
        m_NewColor.SetRawColor(0);
        m_flNewStart = 0.0f;
        m_flNewEnd = 0.0f;
        m_flNewMaxDensity = 1.0f;
        m_flNewHDRColorScale = 1.0f;
        m_flNewFarZ = 0;
    }

    CNetworkHandle(CFogController, m_hCtrl); // +0x0008
    float m_flTransitionTime; // +0x000c
    Color m_OldColor; // +0x0010
    float m_flOldStart; // +0x0014
    float m_flOldEnd; // +0x0018
    float m_flOldMaxDensity; // +0x001c
    float m_flOldHDRColorScale; // +0x0020
    float m_flOldFarZ; // +0x0024
    Color m_NewColor; // +0x0028
    float m_flNewStart; // +0x002c
    float m_flNewEnd; // +0x0030
    float m_flNewMaxDensity; // +0x0034
    float m_flNewHDRColorScale; // +0x0038
    float m_flNewFarZ; // +0x003c
};
static_assert(sizeof(fogplayerparams_t) == 0x40, "fogplayerparams_t size");
