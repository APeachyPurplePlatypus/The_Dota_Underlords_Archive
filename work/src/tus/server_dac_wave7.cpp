// src: server.dll DAC gameplay & schema Wave 7 (4 canonical 14.29.30148 funcs = 1,767 B):
//      0x18ee90 CDACChatWheelMessage::LoadFromKV3 (627 B)
//      0x21ed10 SchemaVirtualClassOps<CDAC_GM_Turbo> (381 B)
//      0x1d7620 SchemaVirtualClassOps<CDAC_GM_Classic> (381 B)
//      0x31e7a0 CDACServerGCSystem::CheckServerVersion (378 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>

#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlhashmaplarge.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast
__declspec(dllimport) void Msg(const char* pszFmt, ...);                  // src: imp:tier0.dll!Msg
__declspec(dllimport) void Warning(const char* pszFmt, ...);              // src: imp:tier0.dll!Warning
int _mkdir(const char* pszPath);                                          // src: server.dll:0xc18ec8
}

// ============================================================================
// 1. server.dll:0x18ee90 (627 B) — CDACChatWheelMessage::LoadFromKV3
// ============================================================================
struct CKV3MemberName {
    uint32_t m_nHash;
    const char* m_pszName;

    CKV3MemberName(uint32_t nHash, const char* pszName) : m_nHash(nHash), m_pszName(pszName) {}
};
static_assert(sizeof(CKV3MemberName) == 0x10, "CKV3MemberName size");

struct KeyValues3 {
    const char* GetMemberStringPtr(const CKV3MemberName& name, const char* pszDefault) const; // src: server.dll:0xb5ea80
    int GetMemberInt(const CKV3MemberName& name, int nDefault) const;                         // src: server.dll:0xb5e7a0
    uint64_t GetMemberUInt64(const CKV3MemberName& name, uint64_t nDefault) const;            // src: server.dll:0xb5eb50
};

struct CDACChatWheelMessage {
    int32_t m_nSlot;              // +0x00
    uint32_t m_nPriority;         // +0x04
    uint32_t m_nSortOrder;        // +0x08
    uint32_t m_nItemDef;          // +0x0c
    CUtlString m_strWheelLocToken;// +0x10
    CUtlString m_strLocToken;     // +0x18
    CUtlString m_strUnderlord;    // +0x20
    CUtlString m_strPhase;        // +0x28
    CUtlString m_strDevOperation; // +0x30
    int32_t m_nFlags;             // +0x38
    int32_t m_ePhase;             // +0x3c
    uint32_t m_nBoardSpraySlot;   // +0x40

    bool LoadFromKV3(const KeyValues3* pKV, CUtlString* pError);
};
static_assert(offsetof(CDACChatWheelMessage, m_nBoardSpraySlot) == 0x40, "CDACChatWheelMessage layout");

bool CDACChatWheelMessage::LoadFromKV3(const KeyValues3* pKV, CUtlString* pError)
{
    m_strLocToken = pKV->GetMemberStringPtr(CKV3MemberName(0x1c06b170u, "loc_token"), "");
    m_strWheelLocToken = pKV->GetMemberStringPtr(CKV3MemberName(0x3aa1ba2cu, "wheel_loc_token"), "");
    m_strDevOperation = pKV->GetMemberStringPtr(CKV3MemberName(0x753c64e4u, "dev_operation"), "");
    m_strUnderlord = pKV->GetMemberStringPtr(CKV3MemberName(0x54024ffeu, "underlord"), "");
    m_strPhase = pKV->GetMemberStringPtr(CKV3MemberName(0x4d962115u, "phase"), "");

    m_ePhase = (V_stricmp_fast(m_strPhase.Get(), "combat") == 0) ? 2 : 0;

    if (m_strLocToken.IsEmpty()) {
        *pError = "Encountered an empty or missing localization token";
        return false;
    }
    if (m_strLocToken.Get()[0] != '#') {
        pError->Format("Localization tokens must begin with # - Found %s", m_strLocToken.Get());
        return false;
    }

    if (!m_strWheelLocToken.IsEmpty() && m_strWheelLocToken.Get()[0] != '#') {
        pError->Format("Localization tokens must begin with # - Found %s", m_strWheelLocToken.Get());
        return false;
    }

    int nSlot = pKV->GetMemberInt(CKV3MemberName(0x80ba03d5u, "slot"), -1);
    if (nSlot < 0 || static_cast<uint32_t>(nSlot) >= 13u) {
        pError->Format("Encountered invalid slot (may have been missing slot specifier): %d", nSlot);
        return false;
    }
    m_nSlot = nSlot;
    m_nPriority = static_cast<uint32_t>(pKV->GetMemberUInt64(CKV3MemberName(0x33631172u, "priority"), 0));
    m_nItemDef = static_cast<uint32_t>(pKV->GetMemberUInt64(CKV3MemberName(0x6fe1780au, "item_def"), 0));
    m_nBoardSpraySlot = static_cast<uint32_t>(pKV->GetMemberUInt64(CKV3MemberName(0x330779dbu, "board_spray_slot"), 0));
    return true;
}

// ============================================================================
// 2. server.dll:0x31e7a0 (378 B) — CDACServerGCSystem::CheckServerVersion
// ============================================================================
class IEngineServerVersion {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34();
    virtual void ServerCommand(const char* pszCmd); // slot 35 (+0x118)
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55();
    virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59();
    virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63();
    virtual void Slot64(); virtual void Slot65(); virtual void Slot66(); virtual void Slot67();
    virtual void Slot68(); virtual void Slot69(); virtual void Slot70(); virtual void Slot71();
    virtual void Slot72(); virtual void Slot73(); virtual void Slot74(); virtual void Slot75();
    virtual void Slot76(); virtual void Slot77(); virtual void Slot78(); virtual void Slot79();
    virtual void Slot80(); virtual void Slot81(); virtual void Slot82(); virtual void Slot83();
    virtual void Slot84(); virtual void Slot85(); virtual void Slot86(); virtual void Slot87();
    virtual uint32_t GetServerVersion(); // slot 88 (+0x2c0)
};

extern IEngineServerVersion* g_pEngineServerGC; // src: server.dll:0x12b5fb8

struct CServerHibernationState {
    uint64_t m_aStateFields[8];
    bool m_bIsHibernating; // +0x40
};
static_assert(offsetof(CServerHibernationState, m_bIsHibernating) == 0x40, "CServerHibernationState::m_bIsHibernating");

extern CServerHibernationState* g_pServerHibernation; // src: server.dll:0x11a4580
extern CUtlString g_GCServerLogPath;                  // src: server.dll:0x11eff58
extern bool GetIsMode2();                             // src: server.dll:0xbfefc0

class CDACServerGCSystem {
public:
    uint64_t m_aSystemFields[0x410 / 8];
    int32_t m_eServerState;      // +0x410
    uint64_t m_aExtraFields[2];  // +0x418..+0x428
    uint32_t m_unGCExpectedVer;  // +0x428

    bool CheckServerVersion(uint32_t unExpectedVersion);
};
static_assert(offsetof(CDACServerGCSystem, m_eServerState) == 0x410, "m_eServerState");
static_assert(offsetof(CDACServerGCSystem, m_unGCExpectedVer) == 0x428, "m_unGCExpectedVer");

bool CDACServerGCSystem::CheckServerVersion(uint32_t unExpectedVersion)
{
    uint32_t unMyVersion = g_pEngineServerGC->GetServerVersion();
    if (unExpectedVersion < unMyVersion) {
        Warning("**** TEMPORARY HACK ****: Ignoring GC expected version %u.  We are version %u.  Acting as if that's OK.\n",
                unExpectedVersion, unMyVersion);
        unExpectedVersion = unMyVersion;
    }
    m_unGCExpectedVer = unExpectedVersion;
    if (unMyVersion == 0 || unExpectedVersion == unMyVersion) {
        return true;
    }
    Msg("Version out of date (GC wants %d, we are %d). Current server state is %d.\n",
        unExpectedVersion, unMyVersion, m_eServerState);
    if (g_pServerHibernation->m_bIsHibernating) {
        Warning("Terminating immediately due to version change since server is hibernating\n");
        if (g_GCServerLogPath.m_pString && g_GCServerLogPath.m_pString[0] != '\0') {
            _mkdir(g_GCServerLogPath.m_pString);
            g_GCServerLogPath.Purge();
        }
        Warning("QuitServer called for reason \"%s\"\n", "Out of date server version");
        if (m_eServerState != 4) {
            if (GetIsMode2()) {
                Warning("QuitServer() executing \"quit\"\n");
                g_pEngineServerGC->ServerCommand("quit\n");
                m_eServerState = 4;
            } else {
                Warning("QuitServer() executing \"disconnect\"\n");
                g_pEngineServerGC->ServerCommand("disconnect\n");
            }
        } else {
            Warning("QuitServer() called while already terminating\n");
        }
    }
    return false;
}

// ============================================================================
// 3 & 4. server.dll:0x21ed10 & 0x1d7620 (381 B x 2 = 762 B)
//        SchemaVirtualClassOps<CDAC_GM_Turbo> & SchemaVirtualClassOps<CDAC_GM_Classic>
// ============================================================================
struct Wave7PlayerSlot {
    uint8_t m_nSlot;
    Wave7PlayerSlot() : m_nSlot(0) {}
};

class CDACGameMode {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual void SaveToKV3(void*) {}                          // slot 1
    virtual void LoadFromKV3(void*) {}                        // slot 2
    virtual ~CDACGameMode() {}                                // slot 3 (+0x18)

    int32_t m_nGameModeStateUpdateNumber; // +0x08
    bool m_bGameModeForceRewards;         // +0x0c

    CDACGameMode()
    {
        m_nGameModeStateUpdateNumber = 0;
        m_bGameModeForceRewards = false;
    }
};
static_assert(sizeof(CDACGameMode) == 0x10, "CDACGameMode size");

class CDAC_GM_Normal : public CDACGameMode {
public:
    Wave7PlayerSlot m_nLastOddPlayerSlot;                                             // +0x10
    CUtlVector<Wave7PlayerSlot> m_vecOddPlayerSlots;                                  // +0x18
    CUtlHashMapLarge<Wave7PlayerSlot, Wave7PlayerSlot> m_mapPlayerToPreviousOpponent; // +0x30
    int32_t m_nNextFinalPlace = 0;                                                    // +0x88
    uint32_t m_rtGameStartTime = 0;                                                   // +0x8c
    bool m_bRoundIsNeutralFight = false;                                              // +0x90
    int32_t m_nExtraRoundState = 0;                                                   // +0x94

    CDAC_GM_Normal() = default;
};
static_assert(sizeof(CDAC_GM_Normal) == 0x98, "CDAC_GM_Normal size");

class CDAC_GM_Turbo : public CDAC_GM_Normal {
public:
    ~CDAC_GM_Turbo() override {}
};
static_assert(sizeof(CDAC_GM_Turbo) == 0x98, "CDAC_GM_Turbo size");

class CDAC_GM_Classic : public CDAC_GM_Normal {
public:
    ~CDAC_GM_Classic() override {}
};
static_assert(sizeof(CDAC_GM_Classic) == 0x98, "CDAC_GM_Classic size");

template <typename T>
inline void* SchemaClassNewW7() { return new T; }

template <typename T>
inline void* SchemaClassConstructW7(void* pDst) { return ::new (pDst) T; }

template <typename T>
void* SchemaVirtualClassOpsW7(int nOp, void* pDst, const void* pSrc)
{
    (void)pSrc;
    switch (nOp) {
    case 2:
        return SchemaClassNewW7<T>();
    case 3:
        delete static_cast<T*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstructW7<T>(pDst);
    case 5:
        static_cast<T*>(pDst)->~T();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<T*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}

template void* SchemaVirtualClassOpsW7<CDAC_GM_Turbo>(int, void*, const void*);
template void* SchemaVirtualClassOpsW7<CDAC_GM_Classic>(int, void*, const void*);
