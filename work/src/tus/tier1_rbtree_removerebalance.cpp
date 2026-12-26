// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`; public Source SDK tier1/utlrbtree.h
// CUtlRBTree<T, I, L, M>::RemoveRebalance(I elem): out-of-line instantiations in game code. The body is the shared
// header's (work/include/source2/tier1/utlrbtree.h); nothing is re-typed here. The code depends only on the index
// type I and on sizeof(UtlRBTreeNode_t<T, I>), so the linker folded every tree of one shape into one address.
// Each instantiation below names a tree type that the SAME module spells in the __FUNCTION__ string of its
// CUtlRBTree<...>::NewNode ("CUtlRBTree overflow with %u elements!" path); the NewNode address and why this tree was
// chosen for the address is stated per line.
// Binding per address (ct2): the linker folded every tree of one index type and node size into one body, so an address
// is named by a tree that provably uses it: a caller of the Unlink in front of it (Unlink is the only caller of
// RemoveRebalance) removes from the SAME member that another function of the same class inserts into through the
// NewNode / Insert whose __FUNCTION__ string spells the type. Evidence per line; method and listing in
// work/cal/ct2/rr10_evidence.txt (sameobj.py / clsobj.py).
// Recipe: game area, 14.29.30148, /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlrbtree.h"
#include "source2/server_gamemodes.h" // IDACGameManager::IChangeHandler
#include "include/ct1_utlmap_shell.h"
#include "source2/tier1_containers.h" // CHandle
#include "source2/response_criteria_set.h"

class CBaseEntity;
class CPlayerAchievementState;
class IGameMessageBufferHandler;
class CMapSpawnGroup;
class C_GlobalLight;
class IServerMessageBufferHandler;
enum EDACGameMessages : int;

// server.dll:0x09b0b0 (1195 B; unsigned short index, 24 B nodes). Proven: CServerAchievementManager removes from its
// member at +0x10 through Unlink 0x09a940 (server.dll:0x099b2d) and inserts into the same member through Insert 0x09a480
// (server.dll:0x0997c0), whose NewNode 0x09ae40 carries this type string. (The CUtlMap<int, CBaseAchievement*> tree of
// the same translation unit, NewNode 0x09abd0, has the same shape and folds to the same body.)
template void CUtlRBTree<struct CUtlMap<int,class CPlayerAchievementState *,unsigned short,bool (__cdecl*)(int const &,int const &)>::Node_t,unsigned short,class CUtlMap<int,class CPlayerAchievementState *,unsigned short,bool (__cdecl*)(int const &,int const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<int,class CPlayerAchievementState *,unsigned short,bool (__cdecl*)(int const &,int const &)>::Node_t,unsigned short>,unsigned short> >::RemoveRebalance(unsigned short);

// client.dll:0x2eb460 (1195 B; unsigned short index, 24 B nodes). Proven: CSpawnGroupMgrGameSystem removes from its
// member at +0x20 through Unlink 0x2d76a0 (in client.dll:0x2c81c0) and inserts into the same member through Insert
// 0x2d26d0 (in client.dll:0x2c7f80), whose NewNode 0x2ec8b0 carries this type string.
template void CUtlRBTree<struct CUtlMap<unsigned int,class CMapSpawnGroup *,unsigned short,bool (__cdecl*)(unsigned int const &,unsigned int const &)>::Node_t,unsigned short,class CUtlMap<unsigned int,class CMapSpawnGroup *,unsigned short,bool (__cdecl*)(unsigned int const &,unsigned int const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<unsigned int,class CMapSpawnGroup *,unsigned short,bool (__cdecl*)(unsigned int const &,unsigned int const &)>::Node_t,unsigned short>,unsigned short> >::RemoveRebalance(unsigned short);

// server.dll:0x1ffea0 (1089 B; int index, 24 B nodes). Proven: server.dll:0x2aa1e0 calls Unlink 0x1fabf0 (0x2aa4c3) and
// the NewNode with this type string, 0x1ff280 (0x2aa69a, 0x2aa6e3), on the same tree pointer.
template void CUtlRBTree<struct CUtlMap<unsigned int,unsigned int,int,class CDefLess<unsigned int> >::Node_t,int,class CUtlMap<unsigned int,unsigned int,int,class CDefLess<unsigned int> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<unsigned int,unsigned int,int,class CDefLess<unsigned int> >::Node_t,int>,int> >::RemoveRebalance(int);

// client.dll:0xc08230 (1089 B; int index, 24 B nodes). NewNode with this type string: client.dll:0xc07f40 (0x2f0
// before the function), the only tree of this shape in the static-library block; its Unlink 0xc08680 has one caller
// (0xc07900, member at +0x10) next to the two functions that insert (0xc069e0, 0xc07b80).
template void CUtlRBTree<void *,int,bool (__cdecl*)(void * const &,void * const &),class CUtlMemory<struct UtlRBTreeNode_t<void *,int>,int> >::RemoveRebalance(int);

// server.dll:0x2dbfa0 (1095 B; int index, 32 B nodes). Proven: the message-handler map of the DAC server network
// object. The unregister function server.dll:0x2ac7d0 (called with a message id and `this` from the scalar deleting
// destructors of the CGameMsg_k_EMsg* handler objects, e.g. 0x1c93d0) calls Unlink 0x2db0d0; the register function next
// to it, 0x2ac660, calls the NewNode with this type string (0x2dae70).
template void CUtlRBTree<struct CUtlMap<enum EDACGameMessages,class IServerMessageBufferHandler *,int,class CDefLess<enum EDACGameMessages> >::Node_t,int,class CUtlMap<enum EDACGameMessages,class IServerMessageBufferHandler *,int,class CDefLess<enum EDACGameMessages> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<enum EDACGameMessages,class IServerMessageBufferHandler *,int,class CDefLess<enum EDACGameMessages> >::Node_t,int>,int> >::RemoveRebalance(int);

// client.dll:0x615320 (1095 B; int index, 32 B nodes). Proven: the message-handler map of the DAC client network
// object. The unregister function client.dll:0x6bf530 (called from the scalar deleting destructors of the client
// CGameMsg_k_EMsg* handler objects, e.g. 0x654cd0) calls Unlink 0x614180; the register function next to it, 0x6bf3c0,
// calls the NewNode with this type string (0x6d7cf0). (CUtlMap<EDACNetBuffer, IGameNetBufferHandler*, int, ...>,
// register 0x6bf740 / unregister 0x6bf8b0, has the same shape and folds to the same body.)
template void CUtlRBTree<struct CUtlMap<enum EDACGameMessages,class IGameMessageBufferHandler *,int,class CDefLess<enum EDACGameMessages> >::Node_t,int,class CUtlMap<enum EDACGameMessages,class IGameMessageBufferHandler *,int,class CDefLess<enum EDACGameMessages> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<enum EDACGameMessages,class IGameMessageBufferHandler *,int,class CDefLess<enum EDACGameMessages> >::Node_t,int>,int> >::RemoveRebalance(int);

// server.dll:0x9093a0 (1195 B; unsigned short index, 12 B nodes). Proven: CLagCompensationManager removes from its
// member at +0x60 through Unlink 0x908850 (in server.dll:0x8f75e0) and inserts into the same member through Insert
// 0x907170 (in server.dll:0x8f74f0), whose NewNode 0x9085f0 carries this type string; NewNode, Unlink and this function
// are one block of tree code.
template void CUtlRBTree<class CHandle<class CBaseEntity>,unsigned short,bool (__cdecl*)(class CHandle<class CBaseEntity> const &,class CHandle<class CBaseEntity> const &),class CUtlMemory<struct UtlRBTreeNode_t<class CHandle<class CBaseEntity>,unsigned short>,unsigned short> >::RemoveRebalance(unsigned short);

// server.dll:0xa52cf0 (1084 B; unsigned int index, 24 B nodes). NewNode with this type string: server.dll:0xa4e340,
// the only tree of this shape named in server.dll; the functions that remove (0x9e41a0, 0x9e46e0 through Unlink
// 0xa4e590) and the one that inserts (0x9e48f0, direct NewNode calls) are neighbours in the navigation code.
template void CUtlRBTree<unsigned __int64,unsigned int,class CDefLess<unsigned __int64>,class CUtlMemory<struct UtlRBTreeNode_t<unsigned __int64,unsigned int>,unsigned int> >::RemoveRebalance(unsigned int);

// client.dll:0x0c0820 (1129 B; unsigned short index, 16 B nodes). NewNode with this type string: client.dll:0x1925f0.
// guess: the choice of tree. Four trees of this shape are named in client.dll; the only user of this body
// (client.dll:0xab8a0, member at +0x68 of an unidentified class, through Unlink 0xbe580) could not be tied to any of
// them. The NewNode in the same block of tree code is CUtlMap<int, CEntityHandle, unsigned short> (0xbea80, inserted
// into members +0x290 / +0x2b8 by client.dll:0xac330): the likelier owner, not proven either.
template void CUtlRBTree<struct CUtlMap<int,int,unsigned short,bool (__cdecl*)(int const &,int const &)>::Node_t,unsigned short,class CUtlMap<int,int,unsigned short,bool (__cdecl*)(int const &,int const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<int,int,unsigned short,bool (__cdecl*)(int const &,int const &)>::Node_t,unsigned short>,unsigned short> >::RemoveRebalance(unsigned short);

// host.dll:0x1e0260 (1129 B; unsigned short index, 16 B nodes). Proven: CDACGameManager; host.dll:0x1c3800 calls the
// NewNode with this type string (0x1dc2e0) on the member at +0x28 and host.dll:0x1c3900 removes through Unlink 0x1dc540.
// The only tree of this shape named in host.dll.
template void CUtlRBTree<class IDACGameManager::IChangeHandler *,unsigned short,bool (__cdecl*)(class IDACGameManager::IChangeHandler * const &,class IDACGameManager::IChangeHandler * const &),class CUtlMemory<struct UtlRBTreeNode_t<class IDACGameManager::IChangeHandler *,unsigned short>,unsigned short> >::RemoveRebalance(unsigned short);

// server.dll:0xbd62d0 (1242 B; short index, 80 B nodes). The tree of CResponseCriteriaSet: NewNode with this type
// string is server.dll:0xbd5c60 (0x670 before the function, same block); the only caller of its Unlink 0xbd6ca0 is
// server.dll:0xbd61a0 (member at +8).
template void CUtlRBTree<struct CResponseCriteriaSet::CritEntry_t,short,bool (__cdecl*)(struct CResponseCriteriaSet::CritEntry_t const &,struct CResponseCriteriaSet::CritEntry_t const &),class CUtlMemory<struct UtlRBTreeNode_t<struct CResponseCriteriaSet::CritEntry_t,short>,short> >::RemoveRebalance(short);
