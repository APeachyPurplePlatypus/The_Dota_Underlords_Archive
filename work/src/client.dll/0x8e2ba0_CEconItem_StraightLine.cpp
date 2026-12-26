// src: RTTI (.?AVCEconItem@@ in client.dll & server.dll; str "Steam" @ 0xeaf42c,
//      str "CEconItem::BAddToMessage::std::string" @ 0xeaf438;
//      imp:tier0.dll!g_VProfCurrentProfile, ?EnterScope@CVProfile@@QEAAXPEBDH0_NH@Z, ?ExitScope@CVProfile@@QEAAXXZ)
// Reconstructed Source 2 CEconItem straight-line methods (2 RVAs in client.dll + 2 exact 1:1 twins in server.dll):
//   GetQuality (0x8e2ba0 / 0x996840, 71 B), BAddToMessage (0x8e3c60 / 0x9977e0, 192 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

class CVProfile {
public:
    __declspec(dllimport) void EnterScope(const char* pszName, int detailLevel, const char* pBudgetGroupName, bool bAssertAccounted, int budgetFlags);
    __declspec(dllimport) void ExitScope();

    uint8_t m_OpaqueVProfHeader[0x1020]; // RULE-EXCEPTION: filler-member, opaque tier0 CVProfile layout before m_enabled (+0x1020)
    int32_t m_enabled;                   // +0x1020
};
static_assert(offsetof(CVProfile, m_enabled) == 0x1020, "CVProfile::m_enabled offset");

extern "C" __declspec(dllimport) CVProfile g_VProfCurrentProfile;

struct CSOEconItemMsg {
    void Clear();                       // src: client.dll:0x33ec30
    bool SerializeToString(void* pOut); // src: client.dll:0x9999d0
};
extern CSOEconItemMsg g_SharedEconItemMsg; // src: client.dll:0x10c9650

class CSharedObject {
public:
    virtual ~CSharedObject();
};

class IEconItemInterface {
public:
    virtual int32_t GetQuality();
};

class CEconItem : public CSharedObject, public IEconItemInterface {
public:
    virtual int32_t GetQuality() override;
    bool BAddToMessage(void* pOutString);

    void SerializeToProtoBufItem(CSOEconItemMsg& msg); // src: client.dll:0x8e3f40

    uint64_t m_ulID;           // +0x10 (+0x08 from IEconItemInterface)
    uint64_t m_ulOriginalID;   // +0x18 (+0x10)
    void* m_pCustomData;       // +0x20 (+0x18)
    uint32_t m_unAccountID;    // +0x28 (+0x20)
    uint8_t m_unInventory;     // +0x2c (+0x24)
    uint8_t m_unQuality;       // +0x2d (+0x25 from IEconItemInterface)
    uint8_t m_unLevel;         // +0x2e (+0x26)
    uint8_t m_unFlags;         // +0x2f (+0x27)
};
static_assert(offsetof(CEconItem, m_unQuality) == 0x2d, "CEconItem::m_unQuality offset");

struct CEconItemHelpers {
    static int32_t ResolveOverrideQuality(const IEconItemInterface* pItem, int32_t nQuality); // src: client.dll:0x918930
};

static inline bool BIsEventOrStrangeQuality(int32_t nQuality) {
    switch (nQuality) {
    case 9:
    case 14:
    case 15:
    case 19:
        return true;
    default:
        return false;
    }
}

// client.dll:0x8e2ba0 (71 B), server.dll:0x996840 (71 B)
int32_t CEconItem::GetQuality() {
    int32_t nQuality = m_unQuality;
    if (BIsEventOrStrangeQuality(nQuality) || nQuality == 4) {
        int32_t nOverride = CEconItemHelpers::ResolveOverrideQuality(this, nQuality);
        if (nOverride != -1) {
            nQuality = nOverride;
        }
    }
    return nQuality;
}

// client.dll:0x8e3c60 (192 B), server.dll:0x9977e0 (192 B)
bool CEconItem::BAddToMessage(void* pOutString) {
    if (g_VProfCurrentProfile.m_enabled) {
        g_VProfCurrentProfile.EnterScope("CEconItem::BAddToMessage::std::string", 0, "Steam", false, 4);
        g_SharedEconItemMsg.Clear();
        SerializeToProtoBufItem(g_SharedEconItemMsg);
        bool bRes = g_SharedEconItemMsg.SerializeToString(pOutString);
        g_VProfCurrentProfile.ExitScope();
        return bRes;
    }
    g_SharedEconItemMsg.Clear();
    SerializeToProtoBufItem(g_SharedEconItemMsg);
    return g_SharedEconItemMsg.SerializeToString(pOutString);
}
