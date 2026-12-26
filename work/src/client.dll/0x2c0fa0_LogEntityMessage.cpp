// src: str "%s - %s %s\n", "" / imp tier0.dll!LoggingSystem_IsChannelEnabled, LoggingSystem_Log (client.dll:0x2c0fa0)
#include <stdint.h>
#include <string.h>

extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int nChannelID, int nSeverity);
extern "C" __declspec(dllimport) void LoggingSystem_Log(int nChannelID, int nSeverity, const char* pszFmt, ...);

extern int LOG_ENTITY_SYSTEM;
extern int g_nEntityClassOffset;

struct CEntityClassInfo {
    uint8_t m_aHead[0x58];
    const uint16_t* m_pLookupTable;
};

struct CEntityWorldRef {
    void* m_pVTable;
    struct IEntityModelProvider* m_pProvider;
};

struct IEntityModelProvider {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual struct CModelInfo* GetModelInfo() = 0;
};

struct CModelInfo {
    uint8_t m_aHead[0x218];
    const char* m_pszModelName;
};

struct CEntityIdentityLog {
    CEntityWorldRef** m_ppWorldList;
    CEntityClassInfo* m_pClassInfo;
    uint64_t m_hHandle;
    const char* m_pszName;
    const char* m_pszDesignerName;

    const char* GetName() const {
        return m_pszName ? m_pszName : "";
    }
    const char* GetDesignerName() const {
        return m_pszDesignerName ? m_pszDesignerName : "";
    }
    CEntityWorldRef* ResolveOwner() const {
        if (m_ppWorldList) {
            uint16_t idx = m_pClassInfo->m_pLookupTable[g_nEntityClassOffset];
            if (idx != 0xffffu) {
                return *reinterpret_cast<CEntityWorldRef**>(reinterpret_cast<uint8_t*>(m_ppWorldList) + idx);
            }
        }
        return nullptr;
    }
};

struct CLogMessage {
    const char* m_pszMessage;
    const char* Get() const {
        return m_pszMessage ? m_pszMessage : "";
    }
};

class CEntityLogHelper {
public:
    void LogEntityMessage(const CLogMessage* pMsg) const;

    void* m_pVTable;
    void* m_pScript;
    CEntityIdentityLog* m_pEntity;
};

void CEntityLogHelper::LogEntityMessage(const CLogMessage* pMsg) const {
    const char* pszName = m_pEntity->GetName();
    if (static_cast<int>(strlen(pszName)) == 0) {
        CModelInfo* pModel = m_pEntity->ResolveOwner()->m_pProvider->GetModelInfo();
        pszName = (pModel && pModel->m_pszModelName) ? pModel->m_pszModelName : "";
    }

    if (LoggingSystem_IsChannelEnabled(LOG_ENTITY_SYSTEM, 1)) {
        LoggingSystem_Log(LOG_ENTITY_SYSTEM, 1, "%s - %s %s\n", m_pEntity->GetDesignerName(), pszName, pMsg->Get());
    }
}