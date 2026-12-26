// game/client/movehelper_client.cpp
// src: RTTI (.?AVCMoveHelperClient@@ vtable client.dll:0xe8bb08, .?AVIMoveHelper@@ vtable client.dll:0xe8c0c0);
//      imp:tier0.dll!g_pMemAlloc; global singleton client.dll:0x118ea80;
//      public Source SDK 2013 CMoveHelperClient::~CMoveHelperClient (SetSingleton(nullptr)).
// Compiled with canonical /GL LTCG (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include)
// so MSVC schedules the m_TouchList.m_Memory.m_nGrowSize load ahead of the singleton clear (client.dll:0x866bfd..0x866c0a).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_move_helper.h"

// IMoveHelper::sm_pSingleton stays a declaration: this group holds none of its readers.

// client.dll:0x866be0 (174 B, scalar deleting dtor)
CMoveHelperClient::~CMoveHelperClient() {
    SetSingleton(nullptr);
}
