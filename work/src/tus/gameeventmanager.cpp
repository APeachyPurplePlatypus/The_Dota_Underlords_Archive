// src: str `C:\buildworker\dac_rel_win64\build\src\game\shared\gameeventmanager.cpp`;
//      RTTI (CGameEventManager, CGameEvent, IGameEvent)
// Reconstructed Source 2 Translation Unit: game/shared/gameeventmanager.cpp
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, zero `/d2`).
// Build variants:
//   - server.dll: plain canonical `14.29.30037 --profile valve`
//   - client.dll: plain canonical `14.29.30037 --profile valve` with `/DCLIENT_DLL` (for CGameEvent splitscreenplayer=0)

#include "source2/gameeventmanager.h"

// ---- CGameEvent ----

CGameEvent::~CGameEvent() { // src: RTTI CGameEvent vslot 0 (server.dll:0x74a540, client.dll:0x7090b0, 76B)
    m_pDataKeys->deleteThis();
}

bool CGameEvent::GetBool(const char* keyName, bool defaultValue) const { // src: RTTI CGameEvent vslot 6 (server.dll:0x74a590, client.dll:0x709100, 27B)
    return m_pDataKeys->GetInt(keyName, defaultValue ? 1 : 0) != 0;
}

const char* CGameEvent::GetString(const char* keyName, const char* defaultValue) const { // src: RTTI CGameEvent vslot 10 (server.dll:0x74a5e0, client.dll:0x709150, 30B)
    return m_pDataKeys->GetString(keyName, defaultValue);
}

// ---- CGameEventManager ----

CGameEventManager::~CGameEventManager() { // src: RTTI CGameEventManager vslot 0 (server.dll:0x74a700/0x74a6c0, client.dll:0x709270/0x709230, 406B+52B)
    CGameEventManager::Reset();
    if (g_pGameEventManager == this) {
        g_pGameEventManager = nullptr;
    }
}

IGameEvent* CGameEventManager::DuplicateEvent(IGameEvent* event) { // src: RTTI CGameEventManager vslot 9 (server.dll:0x74b910 256B, client.dll:0x709f90 253B)
    CGameEvent* pGameEvent = dynamic_cast<CGameEvent*>(event);
    if (!pGameEvent) {
        return nullptr;
    }
    const char* pszName = m_GameEventsMap.Key(pGameEvent->m_pDescriptor->m_nMapIndex);
    CGameEvent* pNewEvent = new CGameEvent(pGameEvent->m_pDescriptor, pszName);
    pNewEvent->m_pDataKeys->deleteThis();
    pNewEvent->m_pDataKeys = pGameEvent->m_pDataKeys->MakeCopy();
    return pNewEvent;
}

void CGameEventManager::DebugMsg(IGameEvent* event) { // src: server.dll:0x74ba10, client.dll:0x70a090 (315B, 5-chunk CHAININFO)
    CGameEvent* pGameEvent = dynamic_cast<CGameEvent*>(event);
    if (!pGameEvent || !pGameEvent->m_pDescriptor) {
        return;
    }
    KeyValues* key = pGameEvent->m_pDescriptor->m_pKeys->GetFirstSubKey();
    while (key) {
        const char* keyName = key->GetName();
        int type = key->GetInt();
        switch (type) {
        case CGameEventDescriptor::TYPE_LOCAL:
            ConMsg("- \"%s\" = \"%s\" (local)\n", keyName, event->GetString(keyName));
            break;
        case CGameEventDescriptor::TYPE_STRING:
            ConMsg("- \"%s\" = \"%s\"\n", keyName, event->GetString(keyName));
            break;
        case CGameEventDescriptor::TYPE_FLOAT:
            ConMsg("- \"%s\" = \"%.2f\"\n", keyName, event->GetFloat(keyName));
            break;
        case CGameEventDescriptor::TYPE_UINT64:
            ConMsg("- \"%s\" = \"%llu\"\n", keyName, event->GetUint64(keyName));
            break;
        default:
            ConMsg("- \"%s\" = \"%i\"\n", keyName, event->GetInt(keyName));
            break;
        }
        key = key->GetNextKey();
    }
}

CGameEventDescriptor* CGameEventManager::GetEventDescriptor(const char* name, int* pCookie) { // src: server.dll:0x74d900, client.dll:0x70bf80 (287B)
    if (!name || !name[0]) {
        return nullptr;
    }
    if (pCookie && *pCookie != 0) {
        int cachedIdx = *pCookie & ~0x80000000;
        CGameEventDescriptor* desc = &m_GameEvents[cachedIdx];
        if (V_stricmp_fast(m_GameEventsMap.Key(desc->m_nMapIndex), name) == 0) {
            return desc;
        }
    }
    const char* key = name;
    int cur = m_GameEventsMap.m_Root;
    while (cur != -1) {
        if (m_GameEventsMap.m_LessFunc(key, m_GameEventsMap.m_Elements[cur].m_Data.key)) {
            cur = (cur != -1) ? m_GameEventsMap.m_Elements[cur].m_Left : -1;
        } else if (m_GameEventsMap.m_LessFunc(m_GameEventsMap.m_Elements[cur].m_Data.key, key)) {
            cur = (cur != -1) ? m_GameEventsMap.m_Elements[cur].m_Right : -1;
        } else {
            break;
        }
    }
    if (cur == -1) {
        return nullptr;
    }
    int eventIdx = m_GameEventsMap.Element(cur);
    if (pCookie) {
        *pCookie = eventIdx | 0x80000000;
    }
    return &m_GameEvents[eventIdx];
}

bool CGameEventManager::HasEvent(const char* name) { // src: RTTI CGameEventManager vslot 15 (server.dll:0x74a460, client.dll:0x708fd0, 216B)
    return GetEventDescriptor(name, nullptr) != nullptr;
}
