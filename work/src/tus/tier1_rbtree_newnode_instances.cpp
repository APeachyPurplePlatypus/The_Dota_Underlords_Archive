// src: str (`C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`,
//            "CUtlRBTree overflow with %u elements!\n", and embedded MSVC __FUNCTION__ strings in .rdata);
//      verified across 70 CUtlRBTree::NewNode heads in server.dll + client.dll.
// Canonical recipe: 14.29.30037 --profile valve (/Iwork/include, 0 /d2, 0 /Ob3; read-only utlrbtree.h).

#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlrbtree.h"

template <typename T>
class CDefLess {
public:
    CDefLess() {}
    CDefLess(int) {}
    bool operator()(const T& lhs, const T& rhs) const { return lhs < rhs; }
};

template <typename K, typename T, typename I = unsigned short, typename LessFunc_t = bool (*)(K const&, K const&)>
class CUtlMap {
public:
    struct Node_t {
        K key;
        T elem;
    };

    class CKeyLess {
    public:
        CKeyLess(const LessFunc_t& lessFunc) : m_LessFunc(lessFunc) {}
        bool operator()(const Node_t& left, const Node_t& right) const { return m_LessFunc(left.key, right.key); }
        LessFunc_t m_LessFunc;
    };
};

template <typename T, typename A = CUtlMemory<T, int>>
class CUtlVector;

// ---- Forward declarations for pointer-only key/value types (zero ODR impact) ----
class CDAC_NPC;
class CDAC_NPC_History;
class CDACEventDefinition;
class CEconItemSetDefinition;
class CHudTexture;
class CItemLevelingDefinition;
class CMsgPuzzleLeaderboardHistogramList;
class CMsgRoundCombat;
class CNavArea;
class CRestoreLookupTable;
class ClientClass;
class GameFileWeaponInfo_t;
class IGameMessageBufferHandler;
class IGameNetBufferHandler;
class IServerMessageBufferHandler;
class KeyValues;
class ServerClass;
struct ChatWheelLine_t;
struct EventChallengeDef_t;
struct EventChallengeList_t;
struct EventChallengeSlot_t;
struct EventClaimRewards_t;
struct EventNoDupeList_t;
struct GameEventRegister_t;
struct datamap_t;
struct flexsettinghdr_t;
struct kbutton_t;

enum ECameraType : int;
enum EDACGameMessages : int;
enum EDACNetBuffer : int;
enum EUnitKeyword : int;

// ---- Forward-only nested container shells (pointer targets only) ----
struct CEventVariationsTracker {
    struct Variations_t;
};
struct CDACRichPresence {
    struct FriendData_t;
};
template <typename K, typename V>
struct CAsyncDataCache {
    struct DataContainer_t;
};

// ---- Exact value/key types for non-pointer NewNode instantiations (verified from shipped disasm) ----

// src: server.dll:0x891f10 (node stride 0x28 = 0x10 tree hdr + 0x18 POD)
class CHLTVGameEvent {
public:
    uint64_t m_nEventFields[3];
};
static_assert(sizeof(CHLTVGameEvent) == 0x18, "CHLTVGameEvent size");

// src: server.dll:0x7787c0 (mov dword ptr [rax+0x18], 0xffffffff)
class CEntityHandle {
public:
    CEntityHandle() : m_Index(0xffffffffu) {}
    uint32_t m_Index;
};
static_assert(sizeof(CEntityHandle) == 4, "CEntityHandle size");

// src: server.dll:0x200640 (mov [rcx+rax+0x10], r15d)
class ChatLineID_t {
public:
    ChatLineID_t() : m_nValue(0) {}
    uint32_t m_nValue;
};
static_assert(sizeof(ChatLineID_t) == 4, "ChatLineID_t size");

// src: server.dll:0x1fe530 (mov [rcx+rax+0x10], r15w)
class EventChallengeID_t {
public:
    EventChallengeID_t() : m_nValue(0) {}
    uint16_t m_nValue;
};
static_assert(sizeof(EventChallengeID_t) == 2, "EventChallengeID_t size");

// src: server.dll:0x2008a0 (mov [rcx+rax+0x10], r15w)
class EventID_t {
public:
    EventID_t() : m_nValue(0) {}
    uint16_t m_nValue;
};
static_assert(sizeof(EventID_t) == 2, "EventID_t size");

// src: server.dll:0x1fea20 (mov [rcx+rax+0x10], r15w)
class EventNoDupeListID_t {
public:
    EventNoDupeListID_t() : m_nValue(0) {}
    uint16_t m_nValue;
};
static_assert(sizeof(EventNoDupeListID_t) == 2, "EventNoDupeListID_t size");

// src: server.dll:0x9d3fe0 (mov [rcx+rax+0x10], r15d)
class item_definition_index_t {
public:
    item_definition_index_t() : m_nValue(0) {}
    uint32_t m_nValue;
};
static_assert(sizeof(item_definition_index_t) == 4, "item_definition_index_t size");

// src: server.dll:0x37a010 (node stride 0x20; mov byte [base+0x10], 0; mov byte [base+0x1c], 0)
class PlayerSlot_t {
public:
    PlayerSlot_t() : m_nSlot(0) {}
    uint8_t m_nSlot;
};
struct CServerSignout {
    struct ElimInfo_t {
        ElimInfo_t() : m_bEliminated(false) {}
        uint32_t m_nRound;
        uint32_t m_nDamage;
        bool m_bEliminated;
    };
};
static_assert(sizeof(CUtlMap<PlayerSlot_t, CServerSignout::ElimInfo_t, int, CDefLess<PlayerSlot_t>>::Node_t) == 0x10, "ElimInfo Node_t size");

// src: client.dll:0x938ff0 (node stride 0x1c = 0x10 hdr + 0x0c Node_t{price_point_map_key_t, uint32_t})
struct price_point_map_key_t {
    uint32_t m_nItemDef;
    uint32_t m_nCurrency;
};
static_assert(sizeof(price_point_map_key_t) == 8, "price_point_map_key_t size");

// src: server.dll:0xb57970 (node stride 0x28 = 0x10 hdr + 0x18 Node_t{void*, RawAllocation_t})
struct CThreadSafeMultiMemoryPool {
    struct RawAllocation_t {
        uint64_t m_pBlock;
        uint64_t m_nSize;
    };
};
static_assert(sizeof(CThreadSafeMultiMemoryPool::RawAllocation_t) == 0x10, "RawAllocation_t size");

// ---- Explicit instantiations matching exact shipped .rdata __FUNCTION__ signatures ----

// src: str (server.dll:0x1fe530, client.dll:0x6b29a0)
template int CUtlRBTree<struct CUtlMap<class EventChallengeID_t,struct EventChallengeDef_t *,int,class CDefLess<class EventChallengeID_t> >::Node_t,int,class CUtlMap<class EventChallengeID_t,struct EventChallengeDef_t *,int,class CDefLess<class EventChallengeID_t> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class EventChallengeID_t,struct EventChallengeDef_t *,int,class CDefLess<class EventChallengeID_t> >::Node_t,int>,int> >::NewNode(struct CUtlMap<class EventChallengeID_t,struct EventChallengeDef_t *,int,class CDefLess<class EventChallengeID_t> >::Node_t const*);
// src: str (server.dll:0x1fea20, client.dll:0x6b2e90)
template int CUtlRBTree<struct CUtlMap<class EventNoDupeListID_t,struct EventNoDupeList_t const *,int,class CDefLess<class EventNoDupeListID_t> >::Node_t,int,class CUtlMap<class EventNoDupeListID_t,struct EventNoDupeList_t const *,int,class CDefLess<class EventNoDupeListID_t> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class EventNoDupeListID_t,struct EventNoDupeList_t const *,int,class CDefLess<class EventNoDupeListID_t> >::Node_t,int>,int> >::NewNode(struct CUtlMap<class EventNoDupeListID_t,struct EventNoDupeList_t const *,int,class CDefLess<class EventNoDupeListID_t> >::Node_t const*);
// src: str (server.dll:0x1ff280)
template int CUtlRBTree<struct CUtlMap<unsigned int,unsigned int,int,class CDefLess<unsigned int> >::Node_t,int,class CUtlMap<unsigned int,unsigned int,int,class CDefLess<unsigned int> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<unsigned int,unsigned int,int,class CDefLess<unsigned int> >::Node_t,int>,int> >::NewNode(struct CUtlMap<unsigned int,unsigned int,int,class CDefLess<unsigned int> >::Node_t const*);
// src: str (server.dll:0x2002f0)
template int CUtlRBTree<struct CUtlMap<class CMsgRoundCombat const *,class CDAC_NPC_History *,int,class CDefLess<class CMsgRoundCombat const *> >::Node_t,int,class CUtlMap<class CMsgRoundCombat const *,class CDAC_NPC_History *,int,class CDefLess<class CMsgRoundCombat const *> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class CMsgRoundCombat const *,class CDAC_NPC_History *,int,class CDefLess<class CMsgRoundCombat const *> >::Node_t,int>,int> >::NewNode(struct CUtlMap<class CMsgRoundCombat const *,class CDAC_NPC_History *,int,class CDefLess<class CMsgRoundCombat const *> >::Node_t const*);
// src: str (server.dll:0x200640, client.dll:0x664d90)
template int CUtlRBTree<struct CUtlMap<class ChatLineID_t,struct ChatWheelLine_t *,int,class CDefLess<class ChatLineID_t> >::Node_t,int,class CUtlMap<class ChatLineID_t,struct ChatWheelLine_t *,int,class CDefLess<class ChatLineID_t> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class ChatLineID_t,struct ChatWheelLine_t *,int,class CDefLess<class ChatLineID_t> >::Node_t,int>,int> >::NewNode(struct CUtlMap<class ChatLineID_t,struct ChatWheelLine_t *,int,class CDefLess<class ChatLineID_t> >::Node_t const*);
// src: str (server.dll:0x2008a0, client.dll:0x6b3a90)
template int CUtlRBTree<struct CUtlMap<class EventID_t,class CDACEventDefinition *,int,class CDefLess<class EventID_t> >::Node_t,int,class CUtlMap<class EventID_t,class CDACEventDefinition *,int,class CDefLess<class EventID_t> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class EventID_t,class CDACEventDefinition *,int,class CDefLess<class EventID_t> >::Node_t,int>,int> >::NewNode(struct CUtlMap<class EventID_t,class CDACEventDefinition *,int,class CDefLess<class EventID_t> >::Node_t const*);
// src: str (server.dll:0x2030a0, client.dll:0x6b5af0)
template int CUtlRBTree<struct CUtlMap<char const *,struct EventChallengeDef_t const *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,struct EventChallengeDef_t const *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,struct EventChallengeDef_t const *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,struct EventChallengeDef_t const *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0x203300, client.dll:0x6b5d50)
template int CUtlRBTree<struct CUtlMap<char const *,struct EventChallengeList_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,struct EventChallengeList_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,struct EventChallengeList_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,struct EventChallengeList_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0x203560, client.dll:0x6b5fb0)
template int CUtlRBTree<struct CUtlMap<char const *,struct EventChallengeSlot_t const *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,struct EventChallengeSlot_t const *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,struct EventChallengeSlot_t const *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,struct EventChallengeSlot_t const *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0x2037c0, client.dll:0x6b6210)
template int CUtlRBTree<struct CUtlMap<char const *,struct EventNoDupeList_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,struct EventNoDupeList_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,struct EventNoDupeList_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,struct EventNoDupeList_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0x203f70, client.dll:0x6b6470)
template int CUtlRBTree<struct CUtlMap<char const *,struct EventClaimRewards_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,struct EventClaimRewards_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,struct EventClaimRewards_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,struct EventClaimRewards_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0x2818c0)
template int CUtlRBTree<struct CUtlMap<class CDAC_NPC *,int,int,class CDefLess<class CDAC_NPC *> >::Node_t,int,class CUtlMap<class CDAC_NPC *,int,int,class CDefLess<class CDAC_NPC *> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class CDAC_NPC *,int,int,class CDefLess<class CDAC_NPC *> >::Node_t,int>,int> >::NewNode(struct CUtlMap<class CDAC_NPC *,int,int,class CDefLess<class CDAC_NPC *> >::Node_t const*);
// src: str (server.dll:0x2dae70)
template int CUtlRBTree<struct CUtlMap<enum EDACGameMessages,class IServerMessageBufferHandler *,int,class CDefLess<enum EDACGameMessages> >::Node_t,int,class CUtlMap<enum EDACGameMessages,class IServerMessageBufferHandler *,int,class CDefLess<enum EDACGameMessages> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<enum EDACGameMessages,class IServerMessageBufferHandler *,int,class CDefLess<enum EDACGameMessages> >::Node_t,int>,int> >::NewNode(struct CUtlMap<enum EDACGameMessages,class IServerMessageBufferHandler *,int,class CDefLess<enum EDACGameMessages> >::Node_t const*);
// src: str (server.dll:0x37a010)
template int CUtlRBTree<struct CUtlMap<class PlayerSlot_t,struct CServerSignout::ElimInfo_t,int,class CDefLess<class PlayerSlot_t> >::Node_t,int,class CUtlMap<class PlayerSlot_t,struct CServerSignout::ElimInfo_t,int,class CDefLess<class PlayerSlot_t> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class PlayerSlot_t,struct CServerSignout::ElimInfo_t,int,class CDefLess<class PlayerSlot_t> >::Node_t,int>,int> >::NewNode(struct CUtlMap<class PlayerSlot_t,struct CServerSignout::ElimInfo_t,int,class CDefLess<class PlayerSlot_t> >::Node_t const*);
// src: str (server.dll:0x37a270)
template int CUtlRBTree<struct CUtlMap<unsigned int,int,int,class CDefLess<unsigned int> >::Node_t,int,class CUtlMap<unsigned int,int,int,class CDefLess<unsigned int> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<unsigned int,int,int,class CDefLess<unsigned int> >::Node_t,int>,int> >::NewNode(struct CUtlMap<unsigned int,int,int,class CDefLess<unsigned int> >::Node_t const*);
// src: str (server.dll:0x777ac0, client.dll:0x72ec40)
template int CUtlRBTree<struct CUtlMap<char const *,class CUtlVector<unsigned char,class CUtlMemory<unsigned char,int> > *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,class CUtlVector<unsigned char,class CUtlMemory<unsigned char,int> > *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,class CUtlVector<unsigned char,class CUtlMemory<unsigned char,int> > *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,class CUtlVector<unsigned char,class CUtlMemory<unsigned char,int> > *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0x777f90, client.dll:0x730e30)
template int CUtlRBTree<struct CUtlMap<char const *,int,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,int,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,int,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,int,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0x778280, client.dll:0x72f8f0)
template int CUtlRBTree<struct CUtlMap<char const *,class CRestoreLookupTable *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,class CRestoreLookupTable *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,class CRestoreLookupTable *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,class CRestoreLookupTable *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0x7787c0)
template int CUtlRBTree<struct CUtlMap<char const *,class CEntityHandle,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,class CEntityHandle,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,class CEntityHandle,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,class CEntityHandle,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0x7791f0, client.dll:0x7304a0)
template int CUtlRBTree<struct CUtlMap<char const *,bool,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,bool,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,bool,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,bool,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0x779b80)
template int CUtlRBTree<struct CUtlMap<char const *,struct CEventVariationsTracker::Variations_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,struct CEventVariationsTracker::Variations_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,struct CEventVariationsTracker::Variations_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,struct CEventVariationsTracker::Variations_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0x779de0, client.dll:0x731090)
template int CUtlRBTree<struct CUtlMap<char const *,struct GameEventRegister_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,struct GameEventRegister_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,struct GameEventRegister_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,struct GameEventRegister_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0x77fdc0, client.dll:0x734180)
template int CUtlRBTree<struct CUtlMap<char const *,char const *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,char const *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,char const *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,char const *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0x7811b0)
template int CUtlRBTree<struct CUtlMap<char const *,class ServerClass *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,class ServerClass *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,class ServerClass *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,class ServerClass *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0x799e60, client.dll:0x7a2060)
template int CUtlRBTree<struct CUtlMap<char const *,class GameFileWeaponInfo_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,class GameFileWeaponInfo_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,class GameFileWeaponInfo_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,class GameFileWeaponInfo_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0x891f10)
template int CUtlRBTree<class CHLTVGameEvent,int,bool (__cdecl*)(class CHLTVGameEvent const &,class CHLTVGameEvent const &),class CUtlMemory<struct UtlRBTreeNode_t<class CHLTVGameEvent,int>,int> >::NewNode(class CHLTVGameEvent const*);
// src: str (server.dll:0x964be0, client.dll:0x896130)
template int CUtlRBTree<struct CUtlMap<char const *,struct flexsettinghdr_t const *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,struct flexsettinghdr_t const *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,struct flexsettinghdr_t const *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,struct flexsettinghdr_t const *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0x9d3fe0, client.dll:0x92b0c0)
template int CUtlRBTree<struct CUtlMap<class item_definition_index_t,class KeyValues *,int,class CDefLess<class item_definition_index_t> >::Node_t,int,class CUtlMap<class item_definition_index_t,class KeyValues *,int,class CDefLess<class item_definition_index_t> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class item_definition_index_t,class KeyValues *,int,class CDefLess<class item_definition_index_t> >::Node_t,int>,int> >::NewNode(struct CUtlMap<class item_definition_index_t,class KeyValues *,int,class CDefLess<class item_definition_index_t> >::Node_t const*);
// src: str (server.dll:0x9d5740, client.dll:0x92d9c0)
template int CUtlRBTree<struct CUtlMap<char const *,class CUtlVector<class CItemLevelingDefinition,class CUtlMemory<class CItemLevelingDefinition,int> > *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,class CUtlVector<class CItemLevelingDefinition,class CUtlMemory<class CItemLevelingDefinition,int> > *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,class CUtlVector<class CItemLevelingDefinition,class CUtlMemory<class CItemLevelingDefinition,int> > *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,class CUtlVector<class CItemLevelingDefinition,class CUtlMemory<class CItemLevelingDefinition,int> > *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0x9d5c00, client.dll:0x92de80)
template int CUtlRBTree<struct CUtlMap<char const *,class CEconItemSetDefinition *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,class CEconItemSetDefinition *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,class CEconItemSetDefinition *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,class CEconItemSetDefinition *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0xa533f0)
template int CUtlRBTree<struct CUtlMap<char const *,class CNavArea *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,class CNavArea *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,class CNavArea *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,class CNavArea *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (server.dll:0xb472c0, client.dll:0xa8f6b0)
template int CUtlRBTree<struct CUtlMap<unsigned int,unsigned __int64,int,class CDefLess<unsigned int> >::Node_t,int,class CUtlMap<unsigned int,unsigned __int64,int,class CDefLess<unsigned int> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<unsigned int,unsigned __int64,int,class CDefLess<unsigned int> >::Node_t,int>,int> >::NewNode(struct CUtlMap<unsigned int,unsigned __int64,int,class CDefLess<unsigned int> >::Node_t const*);
// src: str (server.dll:0xb57970, client.dll:0xaa25b0)
template int CUtlRBTree<struct CUtlMap<void *,struct CThreadSafeMultiMemoryPool::RawAllocation_t,int,bool (__cdecl*)(void * const &,void * const &)>::Node_t,int,class CUtlMap<void *,struct CThreadSafeMultiMemoryPool::RawAllocation_t,int,bool (__cdecl*)(void * const &,void * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<void *,struct CThreadSafeMultiMemoryPool::RawAllocation_t,int,bool (__cdecl*)(void * const &,void * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<void *,struct CThreadSafeMultiMemoryPool::RawAllocation_t,int,bool (__cdecl*)(void * const &,void * const &)>::Node_t const*);
// src: str (server.dll:0xbee9d0, client.dll:0xc07f40)
template int CUtlRBTree<void *,int,bool (__cdecl*)(void * const &,void * const &),class CUtlMemory<struct UtlRBTreeNode_t<void *,int>,int> >::NewNode(void * const*);
// src: str (client.dll:0x192120)
template int CUtlRBTree<struct CUtlMap<int,int,int,class CDefLess<int> >::Node_t,int,class CUtlMap<int,int,int,class CDefLess<int> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<int,int,int,class CDefLess<int> >::Node_t,int>,int> >::NewNode(struct CUtlMap<int,int,int,class CDefLess<int> >::Node_t const*);
// src: str (client.dll:0x200d90)
template int CUtlRBTree<struct CUtlMap<int,struct CAsyncDataCache<int,class CMsgPuzzleLeaderboardHistogramList>::DataContainer_t *,int,class CDefLess<int> >::Node_t,int,class CUtlMap<int,struct CAsyncDataCache<int,class CMsgPuzzleLeaderboardHistogramList>::DataContainer_t *,int,class CDefLess<int> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<int,struct CAsyncDataCache<int,class CMsgPuzzleLeaderboardHistogramList>::DataContainer_t *,int,class CDefLess<int> >::Node_t,int>,int> >::NewNode(struct CUtlMap<int,struct CAsyncDataCache<int,class CMsgPuzzleLeaderboardHistogramList>::DataContainer_t *,int,class CDefLess<int> >::Node_t const*);
// src: str (client.dll:0x324dc0)
template int CUtlRBTree<struct CUtlMap<char const *,struct datamap_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,struct datamap_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,struct datamap_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,struct datamap_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (client.dll:0x6b36f0)
template int CUtlRBTree<struct CUtlMap<enum EUnitKeyword,int,int,class CDefLess<enum EUnitKeyword> >::Node_t,int,class CUtlMap<enum EUnitKeyword,int,int,class CDefLess<enum EUnitKeyword> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<enum EUnitKeyword,int,int,class CDefLess<enum EUnitKeyword> >::Node_t,int>,int> >::NewNode(struct CUtlMap<enum EUnitKeyword,int,int,class CDefLess<enum EUnitKeyword> >::Node_t const*);
// src: str (client.dll:0x6d7cf0)
template int CUtlRBTree<struct CUtlMap<enum EDACGameMessages,class IGameMessageBufferHandler *,int,class CDefLess<enum EDACGameMessages> >::Node_t,int,class CUtlMap<enum EDACGameMessages,class IGameMessageBufferHandler *,int,class CDefLess<enum EDACGameMessages> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<enum EDACGameMessages,class IGameMessageBufferHandler *,int,class CDefLess<enum EDACGameMessages> >::Node_t,int>,int> >::NewNode(struct CUtlMap<enum EDACGameMessages,class IGameMessageBufferHandler *,int,class CDefLess<enum EDACGameMessages> >::Node_t const*);
// src: str (client.dll:0x6d7f50)
template int CUtlRBTree<struct CUtlMap<enum EDACNetBuffer,class IGameNetBufferHandler *,int,class CDefLess<enum EDACNetBuffer> >::Node_t,int,class CUtlMap<enum EDACNetBuffer,class IGameNetBufferHandler *,int,class CDefLess<enum EDACNetBuffer> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<enum EDACNetBuffer,class IGameNetBufferHandler *,int,class CDefLess<enum EDACNetBuffer> >::Node_t,int>,int> >::NewNode(struct CUtlMap<enum EDACNetBuffer,class IGameNetBufferHandler *,int,class CDefLess<enum EDACNetBuffer> >::Node_t const*);
// src: str (client.dll:0x6d82f0)
template int CUtlRBTree<struct CUtlMap<unsigned int,struct CDACRichPresence::FriendData_t *,int,class CDefLess<unsigned int> >::Node_t,int,class CUtlMap<unsigned int,struct CDACRichPresence::FriendData_t *,int,class CDefLess<unsigned int> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<unsigned int,struct CDACRichPresence::FriendData_t *,int,class CDefLess<unsigned int> >::Node_t,int>,int> >::NewNode(struct CUtlMap<unsigned int,struct CDACRichPresence::FriendData_t *,int,class CDefLess<unsigned int> >::Node_t const*);
// src: str (client.dll:0x734b50)
template int CUtlRBTree<struct CUtlMap<char const *,class ClientClass *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,class ClientClass *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,class ClientClass *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,class ClientClass *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (client.dll:0x837370)
template int CUtlRBTree<struct CUtlMap<char const *,enum ECameraType,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,enum ECameraType,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,enum ECameraType,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,enum ECameraType,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (client.dll:0x8375d0)
template int CUtlRBTree<struct CUtlMap<char const *,struct kbutton_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,struct kbutton_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,struct kbutton_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,struct kbutton_t *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (client.dll:0x8b0e40)
template int CUtlRBTree<struct CUtlMap<char const *,class CHudTexture *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,class CUtlMap<char const *,class CHudTexture *,int,bool (__cdecl*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,class CHudTexture *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<char const *,class CHudTexture *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t const*);
// src: str (client.dll:0x92b5d0)
template int CUtlRBTree<struct CUtlMap<unsigned int,unsigned __int64,int,bool (__cdecl*)(unsigned int const &,unsigned int const &)>::Node_t,int,class CUtlMap<unsigned int,unsigned __int64,int,bool (__cdecl*)(unsigned int const &,unsigned int const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<unsigned int,unsigned __int64,int,bool (__cdecl*)(unsigned int const &,unsigned int const &)>::Node_t,int>,int> >::NewNode(struct CUtlMap<unsigned int,unsigned __int64,int,bool (__cdecl*)(unsigned int const &,unsigned int const &)>::Node_t const*);
// src: str (client.dll:0x938ff0)
template int CUtlRBTree<struct CUtlMap<struct price_point_map_key_t,unsigned int,int,class CDefLess<struct price_point_map_key_t> >::Node_t,int,class CUtlMap<struct price_point_map_key_t,unsigned int,int,class CDefLess<struct price_point_map_key_t> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<struct price_point_map_key_t,unsigned int,int,class CDefLess<struct price_point_map_key_t> >::Node_t,int>,int> >::NewNode(struct CUtlMap<struct price_point_map_key_t,unsigned int,int,class CDefLess<struct price_point_map_key_t> >::Node_t const*);
