// src: RTTI .?AVCDAC_UI_AchievementPanel@@ (client.dll vtable 0xd0d848).
// src: str "claimID", "description" in client.dll:0x09ff30, CPanel2D slot 26.
#include "source2/panorama/panel2d.h"
#include "source2/tier1/utlstring.h"

extern "C" __declspec(dllimport) int V_atoi(const char* value);

class CDAC_UI_AchievementPanel : public panorama::CPanel2D {
public:
    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* value) override;

    // Field widths from the factory at client.dll:0x09f200.
    uint32_t unk20;
    uint16_t unk24;
    uint64_t unk28;
    uint32_t unk30;
    uint8_t unk34;
    alignas(4) uint16_t m_nClaimID;
    CUtlString m_sDescription;
};
static_assert(offsetof(CDAC_UI_AchievementPanel, m_nClaimID) == 0x38, "claimID");
static_assert(offsetof(CDAC_UI_AchievementPanel, m_sDescription) == 0x40, "description");
static_assert(sizeof(CDAC_UI_AchievementPanel) == 0x48, "achievement panel size");

bool CDAC_UI_AchievementPanel::BSetProperty(panorama::CPanoramaSymbol symName, const char* value) {
    static panorama::CPanoramaSymbol s_claimID("claimID");
    static panorama::CPanoramaSymbol s_description("description");

    if (symName == s_claimID) {
        m_nClaimID = static_cast<uint16_t>(V_atoi(value));
        return true;
    }
    if (symName == s_description) {
        m_sDescription = value;
        return true;
    }
    return CPanel2D::BSetProperty(symName, value);
}
