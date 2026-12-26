// src: RTTI .?AVCWeaponList@@ : .?AVCAutoGameSystem@@ (vtable server.dll:0xefeb08); public Source SDK 2013
//      game/server/basecombatweapon.cpp CWeaponList. The destructor is the implicit one.
#include "source2/server_entities.h"
#include "source2/tier1/utllinkedlist.h"

class CBaseCombatWeapon;

class CWeaponList : public CAutoGameSystem {
public:
    CWeaponList();
    void GameShutdown(const EventGameShutdown_t& msg) override; // slot 4: server.dll:0x7cdb30

    void* m_pReserved10; // +0x10 zero in the static image (server.dll:0x11f82d0), no reader studied
    CUtlLinkedList<CBaseCombatWeapon*, unsigned short> m_list; // +0x18
};
static_assert(offsetof(CWeaponList, m_list) == 0x18, "CWeaponList::m_list");
static_assert(sizeof(CWeaponList) == 0x40, "CWeaponList size");

// Emits the vtable and with it the destructor server.dll:0x7cdc40 (203 B).
CWeaponList::CWeaponList() = default;
