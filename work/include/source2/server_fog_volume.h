#pragma once
// src: RTTI .?AVCFogVolume@@; schema CFogVolume (server.dll.json: sizeof 0x660, base CServerOnlyModelEntity 0x638); data description
//      server.dll:0x44ea50. The deleting destructor (0x44ee50) and the disable pair (0x3b87d0) have their own declarations.
#include "source2/server_entities.h"
#include "source2/tier1/utlvector.h"

struct inputdata_t; // source2/variant.h

class CFogVolume : public CBaseModelEntity {
public:
    void Activate(int nActivateType);          // server.dll:0x44f250, slot 9
    void AddToFogVolumes();                    // src: server.dll:0x44f080; guess: name
    void InputDisable(inputdata_t& inputdata); // server.dll:0x44f1b0

    // guess: name
    void RemoveFromFogVolumes() {
        if (m_bInFogVolumesList) {
            s_FogVolumes.FindAndRemove(this);
            m_bInFogVolumesList = false;
        }
    }

    static CUtlVector<CFogVolume*> s_FogVolumes; // src: server.dll:0x127a920; guess: name

    CUtlSymbolLarge m_fogName;             // +0x638
    CUtlSymbolLarge m_postProcessName;     // +0x640
    CUtlSymbolLarge m_colorCorrectionName; // +0x648
    CBaseHandle m_hFogController;          // +0x650 not in the schema; guess: names (the class each handle is cast to: 0x44f250)
    CBaseHandle m_hPostProcessController;  // +0x654
    CBaseHandle m_hColorCorrection;        // +0x658
    bool m_bDisabled;                      // +0x65c
    bool m_bInFogVolumesList;              // +0x65d
};
static_assert(offsetof(CFogVolume, m_bDisabled) == 0x65c, "CFogVolume::m_bDisabled");
static_assert(sizeof(CFogVolume) == 0x660, "CFogVolume size");
