#include "source2/gameeventmanager.h"
#include "gameevents.pb.h"

extern CGameEventManager s_GameEventManager; // src: client.dll:0x10b3050, direct references throughout 0x709760

static constexpr const char* kGameEventManagerFile = "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\gameeventmanager.cpp";
static constexpr int kParseEventListLockLine = 347;
static constexpr int kInvalidEventID = -1;

static CGameEventDescriptor* FindEventByName(CGameEventManager& manager, const char* name) {
    if (!name || !*name)
        return nullptr;

    const auto& eventMap = manager.m_GameEventsMap;
    const char* key = name;
    const int index = eventMap.Find(key);
    if (index == eventMap.InvalidIndex())
        return nullptr;
    return &manager.m_GameEvents[eventMap.Element(index)];
}

static void ApplyEventDescriptor(CGameEventDescriptor& event, const CMsgSource1LegacyGameEventList::descriptor_t& descriptor) {
    event.m_nEventID = descriptor.eventid();
    if (event.m_pKeys)
        event.m_pKeys->deleteThis();
    event.m_pKeys = new KeyValues("descriptor");

    const int keyCount = descriptor.keys_size();
    for (int i = 0; i < keyCount; ++i) {
        const auto& key = descriptor.keys(i);
        event.m_pKeys->SetInt(key.name().c_str(), key.type());
    }
}

// src: guess - client.dll:0x709760, registered message handler at 0x70cce0.
bool CGameEventManager::ParseEventList(const CMsgSource1LegacyGameEventList& message) {
    CAutoLockT<CThreadFastMutex> lock(s_GameEventManager.m_Mutex, kGameEventManagerFile, kParseEventListLockLine);
    for (int i = 0; i < s_GameEventManager.m_GameEvents.Count(); ++i)
        s_GameEventManager.m_GameEvents[i].m_nEventID = kInvalidEventID;

    const int eventCount = message.descriptors_size();
    for (int i = 0; i < eventCount; ++i) {
        const auto& descriptor = message.descriptors(i);
        if (auto* event = FindEventByName(s_GameEventManager, descriptor.name().c_str()))
            ApplyEventDescriptor(*event, descriptor);
    }
    s_GameEventManager.m_bClientListenersChanged = true;
    return true;
}
