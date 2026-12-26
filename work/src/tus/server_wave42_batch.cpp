// src: server.dll Wave 42 Pure VScript & Save Helpers (canonical 14.29.30148):
//      0x933c60 CallScriptTwoHandleArgs (255 B)
//      0x81bc10 CDebugHistory::Save (301 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <malloc.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

// ============================================================================
// Shared minimal VScript definitions for 0x933c60
// ============================================================================
struct HSCRIPT__;
typedef HSCRIPT__* HSCRIPT;

struct CWave42ScriptVariant {
    CWave42ScriptVariant() {
        m_type = 0;
        m_flags = 0;
        m_pVal = nullptr;
    }
    CWave42ScriptVariant(HSCRIPT h) {
        m_pVal = h;
        m_type = 0x1f;
        m_flags = 0;
    }
    CWave42ScriptVariant(const char* psz) {
        m_type = 0x1e;
        m_flags = 0;
        m_pVal = const_cast<char*>(psz);
    }

    ~CWave42ScriptVariant() {
        Free();
    }

    void Free() {
        if (m_flags & 1) {
            g_pMemAlloc->Free(m_pVal);
            m_flags &= static_cast<uint16_t>(~1u);
        }
        m_pVal = nullptr;
        m_type = 0;
    }

    void* m_pVal;     // +0x00
    uint16_t m_type;  // +0x08
    uint16_t m_flags; // +0x0a
    uint32_t m_nPad;  // +0x0c
};
static_assert(sizeof(CWave42ScriptVariant) == 0x10, "CWave42ScriptVariant");

class IWave42ScriptVM {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual HSCRIPT LookupFunction(const char* pszFunction, HSCRIPT hScope, bool bRaw) = 0; // +0x90 (18)
    virtual void ReleaseFunction(HSCRIPT hScript) = 0;                                       // +0x98 (19)
    virtual int ExecuteFunction(HSCRIPT hFunction, CWave42ScriptVariant* pArgs, int nArgs,
                                CWave42ScriptVariant* pReturn, HSCRIPT hScope, bool bWait) = 0; // +0xa0 (20)
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual bool GetValue(HSCRIPT hScope, const char* pszKey, CWave42ScriptVariant* pValue) = 0; // +0x140 (40)
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void ReleaseValue(CWave42ScriptVariant& value) = 0;                                   // +0x158 (43)
};
extern IWave42ScriptVM* g_pWave42ScriptVM; // src: server.dll:0x125e668

// ============================================================================
// 1. server.dll:0x933c60 (255 B) — CallScriptTwoHandleArgs
// ============================================================================
int CallScriptTwoHandleArgs(HSCRIPT* pScope, const char* pszFunction, void* /*pUnused*/, HSCRIPT hArg0, HSCRIPT hArg1) {
    CWave42ScriptVariant args[2];
    args[0].m_pVal = hArg0;
    args[0].m_type = 0x1f;
    args[0].m_flags = 0;
    args[1].m_type = 0x1f;
    args[1].m_flags = 0;
    args[1].m_pVal = hArg1;
    HSCRIPT hFunc = g_pWave42ScriptVM->LookupFunction(pszFunction, *pScope, true);
    if (!hFunc) {
        return -1;
    }
    int nStatus = g_pWave42ScriptVM->ExecuteFunction(hFunc, args, 2, nullptr, nullptr, true);
    g_pWave42ScriptVM->ReleaseFunction(hFunc);
    return nStatus;
}

// ============================================================================
// 2. server.dll:0x81bc10 (301 B) — CDebugHistory::Save
// ============================================================================
struct CDebugHistoryIdentity {
    void* m_pInstance;
    void* m_pClass;
    uint32_t m_EHandle;      // +0x10
    uint32_t m_nIdentField14;
    uint64_t m_nIdentField18;
    uint64_t m_nIdentField20;
    uint64_t m_nIdentField28;
    uint32_t m_flags;        // +0x30
};

class IDebugHistorySave {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual int WriteAll(void* pLeafObject, void* pDataMap) = 0; // +0x28 (5)
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void WriteInt(const int* pValue, int nCount) = 0;    // +0x68 (13)
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void WriteData(const char* pData, int nBytes) = 0;   // +0xd8 (27)
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual void Slot58() = 0;
    virtual void Slot59() = 0;
    virtual void Slot60() = 0;
    virtual void Slot61() = 0;
    virtual void Slot62() = 0;
    virtual void Slot63() = 0;
    virtual void Slot64() = 0;
    virtual void Slot65() = 0;
    virtual void Slot66() = 0;
    virtual void Slot67() = 0;
    virtual void Slot68() = 0;
    virtual void Slot69() = 0;
    virtual void Slot70() = 0;
    virtual void Slot71() = 0;
    virtual void Slot72() = 0;
    virtual void Slot73() = 0;
    virtual void Slot74() = 0;
    virtual void Slot75() = 0;
    virtual void Slot76() = 0;
    virtual void Slot77() = 0;
    virtual void Slot78() = 0;
    virtual void Slot79() = 0;
    virtual void Slot80() = 0;
    virtual void Slot81() = 0;
    virtual void Slot82() = 0;
    virtual void Slot83() = 0;
    virtual void Slot84() = 0;
    virtual void Slot85() = 0;
    virtual void Slot86() = 0;
    virtual void Slot87() = 0;
    virtual void Slot88() = 0;
    virtual void Slot89() = 0;
    virtual void Slot90() = 0;
    virtual void SetIsNetworked(bool bNetworked) = 0;            // +0x2d8 (91)
};

struct CDebugHistorySaveHelper {
    static int SaveEntityIdentity(CDebugHistoryIdentity* pIdent, IDebugHistorySave* pSave); // src: server.dll:0xb15bb0
};

struct CDebugHistoryCategory {
    char m_szBuffer[0x3e800];
    char* m_pWritePos;
};
static_assert(sizeof(CDebugHistoryCategory) == 0x3e808, "CDebugHistoryCategory");

class CDebugHistory {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void* GetDataDescMap() = 0; // +0xc8 (25)

    uint32_t GetRefEHandleRaw() const {
        if (m_pEntity) {
            uint32_t h = m_pEntity->m_EHandle;
            uint32_t nEntry = (h == 0xFFFFFFFFu) ? 0x7FFFu : (h & 0x7FFFu);
            return (h & 0xFFFF8000u) | nEntry;
        }
        return 0xFFFFFFFFu;
    }

    int Save(IDebugHistorySave* pSave) {
        int nVersion = 6;
        pSave->WriteInt(&nVersion, 1);
        int nCategories = 7;
        pSave->WriteInt(&nCategories, 1);
        CDebugHistoryCategory* pCat = m_Categories;
        for (int i = 0; i < 7; ++i, ++pCat) {
            int nLen = static_cast<int>(pCat->m_pWritePos - pCat->m_szBuffer);
            pSave->WriteInt(&nLen, 1);
            pSave->WriteData(pCat->m_szBuffer, nLen);
        }
        void* pMap = GetDataDescMap();
        bool bNetworked;
        if (m_pEntity->m_flags & 0x800u) {
            bNetworked = ((m_pEntity->m_flags >> 6) & 1u) != 0;
        } else {
            bNetworked = (GetRefEHandleRaw() & 0x7FFFu) < 0x4000u;
        }
        pSave->SetIsNetworked(bNetworked);
        int nRes = CDebugHistorySaveHelper::SaveEntityIdentity(m_pEntity, pSave);
        if (nRes) {
            nRes = pSave->WriteAll(this, pMap);
        }
        pSave->SetIsNetworked(false);
        return nRes;
    }

    uint64_t m_nBaseField08;               // +0x08
    CDebugHistoryIdentity* m_pEntity;      // +0x10
    uint8_t m_aEntityRest[0x428];          // +0x18..+0x43f
    CDebugHistoryCategory m_Categories[7]; // +0x440
};
static_assert(offsetof(CDebugHistory, m_pEntity) == 0x10, "m_pEntity");
static_assert(offsetof(CDebugHistory, m_Categories) == 0x440, "m_Categories");

int ForceDebugHistorySave(CDebugHistory* pHist, IDebugHistorySave* pSave) {
    return pHist->Save(pSave);
}
