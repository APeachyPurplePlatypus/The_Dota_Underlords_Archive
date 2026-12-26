#pragma once
#include "source2/entity_common.h"
#include "source2/entity_class_init.h"

class CEntityComponent;
struct EntityComponentClassInfo_t;

// src: RTTI - CEntityComponentHelperT; prefix from the singleton initializers
// in 0xa7070_CEntityComponentHelperT_Instance.cpp and RegisterComponentType.
class CEntityComponentHelper {
public:
    virtual ~CEntityComponentHelper(); // src: guess - vtable slot 0
    int m_nReserved08;
    EntityComponentClassInfo_t* m_pClassInfo;
};
static_assert(offsetof(CEntityComponentHelper, m_pClassInfo) == 0x10, "helper class info");

// g_pEntitySystem: server 0x12538a0, client 0x111b040.
// src: guess - count and indexed lookup in CEntitySystem::m_entityComponentHelpers.
int GetComponentCount(CEntitySystem* system); // server 0xb2a7c0, client 0xa583f0
CEntityComponentHelper* GetComponentHelper(CEntitySystem* system, int index); // server 0xb26430, client 0xa53fa0
extern bool* g_pComponentContained; // server 0x1253968, client 0x111b108
