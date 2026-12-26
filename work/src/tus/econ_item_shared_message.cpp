// server.dll:0x882e0, client.dll:0x5da60 (172 B): the dynamic initializer of the CSOEconItem that CEconItem::BAddToMessage and its neighbours reuse
// src: CEconItem::BAddToMessage (server.dll:0x9977e0, recorded) clears and fills the object at server.dll:0x11fa9e0, client.dll:0x10c9650;
//      base_gcmessages.proto (defaults quantity 1, level 1, quality 4). guess: the name, as in econ_item_straightline.h
#include "base_gcmessages.pb.cc"

CSOEconItem g_SharedEconItemMsg;
