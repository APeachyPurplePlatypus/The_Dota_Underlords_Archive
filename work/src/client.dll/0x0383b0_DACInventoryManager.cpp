// src: RTTI - CDACInventoryManager (client.dll:0xe40e00) and CInventoryManager (0xe40c20).
// 0x32d570 initializes CMsgSetItemPositions at 0x11323a8 via 0x344c90.
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_NEW
#include <new>
#include "base_gcmessages.pb.h"
#include "source2/client_inventory_manager.h"

static_assert(sizeof(CMsgSetItemPositions) == sizeof(InvSubMemberA8::m_ItemPositionMessage), "item position message size");
static_assert(alignof(CMsgSetItemPositions) == alignof(InvSubMemberA8), "item position message alignment");

InvSubMemberA8::InvSubMemberA8() {
    ::new (m_ItemPositionMessage) CMsgSetItemPositions;
}

InvSubMemberA8::~InvSubMemberA8() {
    reinterpret_cast<CMsgSetItemPositions*>(m_ItemPositionMessage)->~CMsgSetItemPositions();
}

CInventoryManager::CInventoryManager() {
    m_pkvItemClientAckFile = nullptr;
    m_bClientAckDirty = false;
    m_nPendingRequests = 0;
    m_SubA8.m_bBatchingPositions = false;
}

CDACInventoryManager g_InventoryManager;
