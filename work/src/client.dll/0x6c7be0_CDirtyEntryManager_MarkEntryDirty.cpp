// src: guess - marks looked-up friend record dirty and clamps next update deadline to Plat_FloatTime() + 0.25 (client.dll:0x6c7be0, 66 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) double Plat_FloatTime();

// src: guess - CFriendRegistry record layout matching client.dll:0x0fc120 and 0x6c7be0
struct FriendRecord_t {
    uint64_t m_unSteamID;   // +0x00
    uint64_t m_nFlags08;    // +0x08
    uint64_t m_nFlags10;    // +0x10
    int32_t m_nState;       // +0x18
    int32_t m_nReserved1c;  // +0x1c
    uint64_t m_nField20;    // +0x20
    uint64_t m_nField28;    // +0x28
    int32_t m_nField30;     // +0x30
    bool m_bField34;        // +0x34
    bool m_bDirty;          // +0x35
};
static_assert(offsetof(FriendRecord_t, m_bDirty) == 0x35, "m_bDirty");

// src: guess - friend registry scheduling deferred refresh within 0.25s of marking dirty
class CFriendRegistry {
public:
    uint64_t m_Slots[24];   // +0x00..0xbf
    double m_flNextUpdate;  // +0xc0

    FriendRecord_t* FindRecord(uint64_t unSteamID); // src: client.dll:0x6c6b20
    void MarkRecordDirty(const uint64_t* pSteamID);
};
static_assert(offsetof(CFriendRegistry, m_flNextUpdate) == 0xc0, "m_flNextUpdate");

void CFriendRegistry::MarkRecordDirty(const uint64_t* pSteamID) {
    FriendRecord_t* pRecord = FindRecord(*pSteamID);
    if (pRecord) {
        pRecord->m_bDirty = true;
        double flDeadline = Plat_FloatTime() + 0.25;
        m_flNextUpdate = (m_flNextUpdate < flDeadline) ? m_flNextUpdate : flDeadline;
    }
}
