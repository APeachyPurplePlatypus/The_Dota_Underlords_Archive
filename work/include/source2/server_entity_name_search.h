#pragma once
// Finding entities by name, as the shipped code expands it: a matcher object is built from the name and the entities it may refer
// to ("!self", "!activator" ...), then asked for the first or the next entity.
// src: public Source SDK game/server/entitylist.h CGlobalEntityList::FindEntityByName(pStart, name, pSearchingEntity, pActivator,
//      pCaller); server.dll:0x96906e..0x9690a0 (a pooled name), 0x94f53e..0x94f567 (a string).
// server_trigger_proximity.h, server_path_keyframe.h, server_trigger_soundscape.h and server_tonemap_trigger.h each declare the
// same object under their own name.
#include "source2/server_entities.h"

class CEntityNameSearch { // guess: name
public:
    CEntityNameSearch(CBaseEntity* pStart, const CUtlSymbolLarge& iszName, CBaseEntity* pSearchingEntity, CBaseEntity* pActivator,
                      CBaseEntity* pCaller, void* pFilter, int nFlags); // src: server.dll:0xb1ca70
    CEntityNameSearch(CBaseEntity* pStart, const char* pszName, CBaseEntity* pSearchingEntity, CBaseEntity* pActivator,
                      CBaseEntity* pCaller, void* pFilter, int nFlags); // src: server.dll:0xb1c9d0
    CEntityNameSearch(const char* pszName, CBaseEntity* pSearchingEntity, CBaseEntity* pActivator, CBaseEntity* pCaller,
                      void* pFilter, int nFlags); // src: server.dll:0xb1cb10

    CBaseEntity* First() {
        m_nFound = 0;
        return FindFirst();
    }
    CBaseEntity* Next();      // src: server.dll:0xb2a500
    CBaseEntity* FindFirst(); // src: server.dll:0xb26d30

private:
    CEntityIdentity* m_pCurrent; // +0x00
    void* m_pFilter;             // +0x08
    int m_nFlags;                // +0x10
    int m_nFound;                // +0x14 guess: name; the constructors and First() zero it
    uint64_t m_Matcher[4];       // +0x18..+0x38 the parsed name and the entity a special name stands for
};
static_assert(sizeof(CEntityNameSearch) == 0x38, "CEntityNameSearch size");

// guess: the overload with a string asks for the first entity only
inline CBaseEntity* FindEntityByName(CBaseEntity* pStart, CUtlSymbolLarge iszName, CBaseEntity* pSearchingEntity = nullptr,
                                     CBaseEntity* pActivator = nullptr, CBaseEntity* pCaller = nullptr) {
    CEntityNameSearch search(pStart, iszName, pSearchingEntity, pActivator, pCaller, nullptr, 0);
    return search.Next();
}
inline CBaseEntity* FindEntityByName(CBaseEntity* pStart, const char* pszName, CBaseEntity* pSearchingEntity = nullptr,
                                     CBaseEntity* pActivator = nullptr, CBaseEntity* pCaller = nullptr) {
    if (!pszName)
        return nullptr;
    CEntityNameSearch search(pStart, pszName, pSearchingEntity, pActivator, pCaller, nullptr, 0);
    return search.Next();
}
inline CBaseEntity* FindFirstEntityByName(const char* pszName, CBaseEntity* pSearchingEntity = nullptr,
                                          CBaseEntity* pActivator = nullptr, CBaseEntity* pCaller = nullptr) {
    if (!pszName || !pszName[0])
        return nullptr;
    CEntityNameSearch search(pszName, pSearchingEntity, pActivator, pCaller, nullptr, 0);
    return search.First();
}
