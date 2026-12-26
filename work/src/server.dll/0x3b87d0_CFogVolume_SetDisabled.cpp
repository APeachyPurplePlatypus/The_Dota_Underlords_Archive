// src: schema CFogVolume (server.dll.json: sizeof 0x660, base CServerOnlyModelEntity -> CBaseModelEntity), field m_bDisabled +0x65c
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- (area recipe flag)
// Real CBaseModelEntity/ChangeAccessorFieldPathIndex_t from work/include/source2/server_entities.h.
// guess: function name; the shipped code clears the networked bool and notifies when it changes.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_entities.h"

class CServerOnlyModelEntity : public CBaseModelEntity {}; // src: schema CServerOnlyModelEntity (0x638)

class CFogVolume : public CServerOnlyModelEntity {
public:
    void SetDisabled();
    void ClearDisabled();

    uint64_t m_fogName;                // src: schema +0x638
    void* m_postProcessName;           // src: schema +0x640
    uint8_t m_colorCorrectionName[20]; // src: schema +0x648
    bool m_bDisabled;                  // src: schema +0x65c
    bool m_bInFogVolumesList;          // src: schema +0x65d
};
static_assert(offsetof(CFogVolume, m_bDisabled) == 0x65c, "CFogVolume::m_bDisabled");

// server.dll:0x3b8790 (57 B)
void CFogVolume::SetDisabled() {
    if (m_bDisabled != true) {
        NetworkStateChanged(offsetof(CFogVolume, m_bDisabled), -1, ChangeAccessorFieldPathIndex_t());
        m_bDisabled = true;
    }
}

// server.dll:0x3b87d0 (57 B)
void CFogVolume::ClearDisabled() {
    if (m_bDisabled != false) {
        NetworkStateChanged(offsetof(CFogVolume, m_bDisabled), -1, ChangeAccessorFieldPathIndex_t());
        m_bDisabled = false;
    }
}
