// src: str "Jobs/Coroutines", "GetMessage", "Unknown", "Unknown MsgType - Not Found"
//      imp:tier0.dll!g_VProfCurrentProfile, CVProfile::EnterScope, CVProfile::ExitScope
//      (server.dll:0xb51140, client.dll:0xaa1270, 242 B, 2-DLL twin)
#include <stdint.h>

class CVProfile {
public:
    __declspec(dllimport) void EnterScope(const char* pName, int detailLevel, const char* pBudgetGroupName, bool bAssertAccounted, int budgetFlags);
    __declspec(dllimport) void ExitScope();

    uint8_t m_VProfData[0x1020];
    int32_t m_enabled; // +0x1020
};

extern "C" __declspec(dllimport) CVProfile g_VProfCurrentProfile;

class CVProfScopeGuard {
public:
    CVProfScopeGuard(const char* pName, int detailLevel, const char* pBudgetGroupName, bool bAssertAccounted, int budgetFlags)
        : m_enabled(g_VProfCurrentProfile.m_enabled != 0) {
        if (m_enabled) {
            g_VProfCurrentProfile.EnterScope(pName, detailLevel, pBudgetGroupName, bAssertAccounted, budgetFlags);
        }
    }
    ~CVProfScopeGuard() {
        if (m_enabled) {
            g_VProfCurrentProfile.ExitScope();
        }
    }

private:
    bool m_enabled;
};

struct MsgInfo_t {
    uint32_t m_eMsg;      // +0x00
    uint32_t m_unFlags;   // +0x04
    const char* m_pszName; // +0x08
    uint64_t m_reserved[48]; // total size 0x190
};

static_assert(sizeof(MsgInfo_t) == 0x190, "MsgInfo_t must be 0x190 bytes");

class CMsgHandlerTable {
public:
    bool BGetMsgInfo(uint32_t eMsg, const char** ppName, uint32_t unFlags) const;

    uint64_t m_header[6];     // +0x00..+0x2f
    int32_t m_nBuckets;       // +0x30
    int16_t** m_ppBuckets;    // +0x38
    uint64_t m_reserved40[2]; // +0x40..+0x4f
    MsgInfo_t* m_pEntries;    // +0x50
};

bool CMsgHandlerTable::BGetMsgInfo(uint32_t eMsg, const char** ppName, uint32_t unFlags) const {
    CVProfScopeGuard scope("GetMessage", 0, "Jobs/Coroutines", false, 4);
    if (ppName) {
        *ppName = "Unknown";
    }

    int32_t nBucket = static_cast<int32_t>(eMsg >> 4);
    if (nBucket < m_nBuckets) {
        int16_t* pBucket = m_ppBuckets[nBucket];
        if (pBucket) {
            int16_t nIndex = pBucket[eMsg & 0x0f];
            if (nIndex != -1) {
                const MsgInfo_t& info = m_pEntries[nIndex];
                if (ppName) {
                    *ppName = info.m_pszName;
                }
                return (info.m_unFlags & unFlags) != 0;
            }
        }
    }

    if (ppName) {
        *ppName = "Unknown MsgType - Not Found";
    }
    return false;
}
