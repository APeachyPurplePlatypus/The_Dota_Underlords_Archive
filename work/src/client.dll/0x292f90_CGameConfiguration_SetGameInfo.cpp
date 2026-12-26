// src: RTTI (.?AVCGameConfiguration@@ in client.dll); client.dll:0x292f90 (CGameConfiguration::SetGameInfo, 462 B)
//      str "Base_CmdKeyValues" @ 0xd6e020; imp:tier0.dll!g_pMemAlloc
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string>

#include "source2/game_config_dac.h"
#include "source2/tier1/utlbuffer.h"

struct CGameConfigEntitySystem {
    void ClearEntityWorld(); // src: client.dll:0xa4f320
};
extern CGameConfigEntitySystem* g_pGameConfigEntitySystem; // src: client.dll:0x111b040

class CKeyValuesTier1 {
public:
    CKeyValuesTier1(const char* pszName); // src: client.dll:0xbfc780
    ~CKeyValuesTier1();                   // src: client.dll:0xbfc840
    bool ReadAsBinary(CUtlBuffer& buf);   // src: client.dll:0xc01c40
    CKeyValuesTier1* MakeCopy() const;    // src: client.dll:0xc00690

    static void* operator new(size_t nSize); // src: client.dll:0xbfc8e0
    static void operator delete(void* pMem); // src: client.dll:0xbfc900

    uint32_t m_iKeyName;       // +0x00
    uint32_t m_nValueLo;       // +0x04 (packed 0x14-byte Source 2 KeyValues node)
    uint32_t m_nSubField08;    // +0x08
    uint32_t m_nSubField0C;    // +0x0c
    uint32_t m_nSubField10;    // +0x10
};
static_assert(sizeof(CKeyValuesTier1) == 0x14, "CKeyValuesTier1 size");

// src: guess - CCSVCMsg_ServerInfo / CGameInfo wrapper carrying protobuf binary KeyValues payload (+0x40) and cached KeyValues (+0x70)
struct CGameInfoMessage {
    void* m_pVTable;                    // +0x00
    void* m_pInternalMetadata;          // +0x08
    uint64_t m_nHasBits;                // +0x10
    uint64_t m_nCachedSize;             // +0x18
    void* m_pField20;                   // +0x20
    void* m_pField28;                   // +0x28
    void* m_pField30;                   // +0x30
    void* m_pField38;                   // +0x38
    std::string* m_pBinaryKeyValues;    // +0x40
    void* m_pField48;                   // +0x48
    void* m_pField50;                   // +0x50
    void* m_pField58;                   // +0x58
    void* m_pField60;                   // +0x60
    void* m_pField68;                   // +0x68
    CKeyValuesTier1* m_pCachedKV;       // +0x70

    CKeyValuesTier1* GetKeyValues() {
        if (!m_pCachedKV) {
            CUtlBuffer buf(0, 0, 0);
            buf.Put(m_pBinaryKeyValues->data(), static_cast<int>(m_pBinaryKeyValues->size()));
            m_pCachedKV = new CKeyValuesTier1("Base_CmdKeyValues");
            m_pCachedKV->ReadAsBinary(buf);
            return m_pCachedKV;
        }
        return m_pCachedKV;
    }
};
static_assert(offsetof(CGameInfoMessage, m_pBinaryKeyValues) == 0x40, "CGameInfoMessage::m_pBinaryKeyValues");
static_assert(offsetof(CGameInfoMessage, m_pCachedKV) == 0x70, "CGameInfoMessage::m_pCachedKV");

class CGameConfiguration : public CBaseConfiguration {
public:
    bool SetGameInfo(CGameInfoMessage* pInfo); // src: client.dll:0x292f90 (462 B)

    float m_flTickInterval;             // +0x30
    uint32_t m_nConfigFlags;            // +0x34
    CKeyValuesTier1* m_pGameInfoKV;     // +0x38
};
static_assert(offsetof(CGameConfiguration, m_pGameInfoKV) == 0x38, "CGameConfiguration::m_pGameInfoKV");

bool CGameConfiguration::SetGameInfo(CGameInfoMessage* pInfo) {
    g_pGameConfigEntitySystem->ClearEntityWorld();
    if (m_pGameInfoKV) {
        delete m_pGameInfoKV;
    }
    if (!pInfo->GetKeyValues()) {
        m_pGameInfoKV = new CKeyValuesTier1("");
    } else {
        m_pGameInfoKV = pInfo->GetKeyValues()->MakeCopy();
    }
    return true;
}
