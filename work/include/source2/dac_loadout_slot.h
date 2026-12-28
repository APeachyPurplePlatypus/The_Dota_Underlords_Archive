#pragma once
// EDACGlobalLoadoutSlot, the values of the item key "global_loadout_slot".
// src: RTTI .?AW4EDACGlobalLoadoutSlot@@; the numbers belong to the strings of client.dll:0x6a7600. guess: enumerator names (from the strings)
#include "client_dac_ui_quick_equip_button.h" // DACEquipSubSlot_t

enum EDACGlobalLoadoutSlot : int {
    k_eDACGlobalLoadoutSlot_None = 0,
    k_eDACGlobalLoadoutSlot_MapProp = 18,
    k_eDACGlobalLoadoutSlot_WantedPoster = 20,      // one subslot for each underlord (client.dll:0xccf38)
    k_eDACGlobalLoadoutSlot_UnderlordCosmetic = 22, // subslot: 100 * underlord + "underlord_equip_slot" (client.dll:0xccfed)
    k_eDACGlobalLoadoutSlot_WantedPosterTitle = 23,
};

const uint16_t k_unSubSlotsPerUnderlord = 100;

EDACGlobalLoadoutSlot ParseLoadoutSlotName(const char* pszName);      // src: client.dll:0x6a7300; guess: name
const char* GetLoadoutSlotName(EDACGlobalLoadoutSlot eLoadoutSlot);   // src: client.dll:0x6a7600; guess: name
