// Deleting destructors of CConCommandMemberAccessor<T>, one per owner class.
// src: RTTI .?AV?$CConCommandMemberAccessor@V...@@@@ at each vtable. The size given to operator delete follows from the owner:
//      its member function pointers take 16 bytes when the class has several bases and 8 when it has one. The RTTI class
//      hierarchy descriptor of each owner states which (attribute bit 0), and that is what the declarations below repeat.
#define SOURCE2_NO_GLOBAL_DELETE // the shipped functions call the sized operator delete of the module
#include "source2/tier1/concommand_member_accessor.h"

class __multiple_inheritance CLoopModeGame;            // CLoopModeBase, ILoopModeGameSharedState
class __multiple_inheritance CEntityDebugGameSystem;   // CAutoGameSystem, CUtlSlot
class __multiple_inheritance CDecalGameSystem;         // CAutoGameSystem, CUtlSlot
class __multiple_inheritance CSpawnGroupMgrGameSystem; // IGameSpawnGroupMgr, CAutoGameSystem
class __multiple_inheritance CDAC_UI_Hud_Tutorial;     // CUI_Root, CGameEventListener
class __single_inheritance CDAC_UI_MatchOverScreen;    // panorama::CPanel2D

template class CConCommandMemberAccessor<CLoopModeGame>;            // client.dll:0x778810, server.dll:0x76b310
template class CConCommandMemberAccessor<CEntityDebugGameSystem>;   // client.dll:0x2cfe50, server.dll:0x423020
template class CConCommandMemberAccessor<CDecalGameSystem>;         // client.dll:0x851410
template class CConCommandMemberAccessor<CSpawnGroupMgrGameSystem>; // server.dll:0x4108d0
template class CConCommandMemberAccessor<CDAC_UI_Hud_Tutorial>;     // client.dll:0x18be60
template class CConCommandMemberAccessor<CDAC_UI_MatchOverScreen>;  // client.dll:0x18bec0
