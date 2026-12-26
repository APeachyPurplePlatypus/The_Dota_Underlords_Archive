// src: str `C:\buildworker\dac_rel_win64\build\src\game\shared\gameeventmanager.cpp` (lines 0x1c2, 0x472, 0x49c);
//      RTTI (.?AVCGameEventManager@@, vslot 6 CreateEvent, vslot 10 FreeEvent, vslot 13 GetEventID);
//      server.dll:0x74b360 (329 B), 0x74d860 (146 B), 0x74da20 (354 B, 6ch)
//      client.dll:0x7099e0 (326 B), 0x70bee0 (146 B), 0x70c0a0 (354 B, 6ch)
// Canonical recipe: area=engine (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-`;
//   with `/DCLIENT_DLL` for client.dll CreateEvent splitscreenplayer=0).

#include "source2/gameeventmanager.h"

static const char* const kGameEventManagerFile = "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\gameeventmanager.cpp";

static inline int FindGameEventMap(const CUtlEventMap<const char*, int, int>& map, const char* name) {
    const char* key = name;
    int cur = map.m_Root;
    while (cur != -1) {
        if (map.m_LessFunc(key, map.m_Elements[cur].m_Data.key)) {
            cur = (cur != -1) ? map.m_Elements[cur].m_Left : -1;
        } else if (map.m_LessFunc(map.m_Elements[cur].m_Data.key, key)) {
            cur = (cur != -1) ? map.m_Elements[cur].m_Right : -1;
        } else {
            break;
        }
    }
    return cur;
}

IGameEvent* CGameEventManager::CreateEvent(const char* name, bool bForce, int* pCookie) { // src: RTTI vslot 6 (server.dll:0x74b360 329 B, client.dll:0x7099e0 326 B)
    CAutoLockT<CThreadFastMutex> lock(m_Mutex, kGameEventManagerFile, 0x1c2);
    if (name && name[0]) {
        CGameEventDescriptor* pDesc = GetEventDescriptor(name, pCookie);
        if (!pDesc) {
            DevMsg("CreateEvent: event '%s' not registered.\n", name);
        } else if (pDesc->m_Listeners.m_Size != 0 || bForce) {
            return new CGameEvent(pDesc, name);
        }
    }
    return nullptr;
}

void CGameEventManager::FreeEvent(IGameEvent* event) { // src: RTTI vslot 10 (server.dll:0x74d860, client.dll:0x70bee0, 146 B x2)
    CAutoLockT<CThreadFastMutex> lock(m_Mutex, kGameEventManagerFile, 0x472);
    delete event;
}

int CGameEventManager::GetEventID(const char* name) { // src: RTTI vslot 13 (server.dll:0x74da20, client.dll:0x70c0a0, 354 B x2, 6ch x2)
    if (!name || !name[0]) {
        return -1;
    }
    m_Mutex.Lock(kGameEventManagerFile, 0x49c);
    CGameEventDescriptor* pDesc = nullptr;
    if (name && name[0]) {
        int cur = FindGameEventMap(m_GameEventsMap, name);
        if (cur != -1) {
            pDesc = &m_GameEvents[m_GameEventsMap.Element(cur)];
        }
    }
    int nRet = pDesc ? pDesc->m_nEventID : -1;
    m_Mutex.Unlock();
    return nRet;
}
