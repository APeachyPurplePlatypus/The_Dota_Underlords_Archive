// src: str (`C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier1\\utlrbtree.h` / `utllinkedlist.h`; the shipped __FUNCTION__ text of each
//            instance gives the full template argument list), client.dll; one explicit instantiation per distinct real type list.
// Element types are declared under their shipped names; members are typed unk<hexoffset> sized from the node stride
// seen in the instance (no schema entry exists for them). Built with MSVC 14.29.30037 --profile valve, no extra flags.

#include <stdint.h>
#include "../../include/source2/tier1/utlrbtree.h"
#include "../../include/source2/tier1/utllinkedlist.h"

template <typename T>
class CDefLess {
public:
    CDefLess() {}
    CDefLess(int) {}
    bool operator()(const T& lhs, const T& rhs) const { return lhs < rhs; }
};
class CDefCaselessCUtlStringLess { public: CDefCaselessCUtlStringLess() {} };
class CVisibilityCacheEntryLess { public: CVisibilityCacheEntryLess() {} };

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

template <class T, class A = CUtlMemory<T, int> >
class CUtlVector {
public:
    int m_Size;
    A m_Memory;
};
template <class T>
class CHandle {
public:
    uint32_t m_Index;
    CHandle() : m_Index(0xffffffffu) {}
};
template <class K, class V> class CUtlKeyValuePair;
template <class T> class CSerializerHandle_t;
template <class T, int N> struct CWorkListTransient { struct InternalInfo_t; };
template <class K, class V> struct CAsyncDataCache { struct DataContainer_t; };
namespace panorama { template <class T> class CPanelPtr; }
class CUtlSymbolLarge {
public:
    uint64_t unk0;
    CUtlSymbolLarge() : unk0(0) {}
};
static_assert(sizeof(CUtlSymbolLarge) == 8, "size");
class UnderlordID_t {
public:
    uint8_t unk0;
    UnderlordID_t() : unk0(0) {}
};
static_assert(sizeof(UnderlordID_t) == 1, "size");
struct CDAC_DB_Page_Challenge_World_Map {
public:
struct ChallengeCount_t {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
static_assert(sizeof(ChallengeCount_t) == 48, "size");
};
class CEntityHandle {
public:
    uint32_t unk0;
    CEntityHandle() : unk0((uint32_t)~0ull) {}
};
static_assert(sizeof(CEntityHandle) == 4, "size");
struct CDACPurchaseController {
public:
struct AuthResponse_t {
    uint64_t unk0;
    uint64_t unk8;
};
static_assert(sizeof(AuthResponse_t) == 16, "size");
};
class EventCurrencyID_t {
public:
    uint8_t unk0;
    EventCurrencyID_t() : unk0(0) {}
};
static_assert(sizeof(EventCurrencyID_t) == 1, "size");
struct EventDiffCache_t {
public:
struct Currency_t {
    uint32_t unk0;
    Currency_t() : unk0(0) {}
};
static_assert(sizeof(Currency_t) == 4, "size");
};
class Vector {
public:
    uint32_t unk0;
    uint32_t unk4;
    uint32_t unk8;
};
static_assert(sizeof(Vector) == 12, "size");
struct ImportedDesc_t {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
};
static_assert(sizeof(ImportedDesc_t) == 24, "size");
class CBaseCubemap;
struct CEntityDebugGameSystem {
public:
struct DebugScrollingMessage_t;
};
class CMapSpawnGroup;
struct CSteamController {
public:
struct PendingHTTPRequest_t {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
};
static_assert(sizeof(PendingHTTPRequest_t) == 24, "size");
};
class C_RopeKeyframe;
enum EDACGameMessages : int {};
struct CDACNetwork_Client {
public:
struct MsgStats_t {
    uint32_t unk0;
    uint32_t unk4;
    uint32_t unk8;
    MsgStats_t() : unk0(0), unk4(0), unk8(0) {}
};
static_assert(sizeof(MsgStats_t) == 12, "size");
};
class C_BaseEntity;
class C_BaseCombatWeapon;
struct EntityListEntityEntry_t {
    uint64_t unk0;
    uint64_t unk8;
};
static_assert(sizeof(EntityListEntityEntry_t) == 16, "size");
struct C_SoundscapeSystem {
public:
struct SoundscapeInfo_t;
};
struct CClientThinkList {
public:
struct ThinkEntry_t {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
};
static_assert(sizeof(ThinkEntry_t) == 32, "size");
};
enum ECameraType : int {};
class ICamera;
class ICameraManager;
class CEntityIndex {
public:
    uint32_t unk0;
    CEntityIndex() : unk0((uint32_t)~0ull) {}
};
static_assert(sizeof(CEntityIndex) == 4, "size");
struct CPhysSaveRestoreBlockHandler {
public:
class CEntityRestoreSet;
};
struct AsyncCaption_t {
public:
struct BlockInfo_t {
    uint64_t unk0;
    uint64_t unk8;
};
static_assert(sizeof(BlockInfo_t) == 16, "size");
};
class CAsyncCaption;
class C_LocalTempEntity;
struct CAssetModifierContainer {
public:
class CAssetModifierIndex {
public:
    uint32_t unk0;
    CAssetModifierIndex() : unk0(0) {}
};
static_assert(sizeof(CAssetModifierIndex) == 4, "size");
};
class CAssetModifier;
class CChoreoEvent;
class CEntityClass;
class CEntityComponentHelper;
namespace GCSDK {
struct SOID_t {
    uint64_t unk0;
    uint64_t unk8;
    SOID_t() : unk0(0), unk8(0) {}
};
static_assert(sizeof(SOID_t) == 16, "size");
}
template int CUtlRBTree<class CUtlSymbolLarge,int,class CDefLess<class CUtlSymbolLarge>,class CUtlMemory<struct UtlRBTreeNode_t<class CUtlSymbolLarge,int>,int>>::NewNode(class CUtlSymbolLarge const*);
template unsigned short CUtlRBTree<struct CUtlMap<class UnderlordID_t,struct CDAC_DB_Page_Challenge_World_Map::ChallengeCount_t,unsigned short,bool (*)(class UnderlordID_t const &,class UnderlordID_t const &)>::Node_t,unsigned short,class CUtlMap<class UnderlordID_t,struct CDAC_DB_Page_Challenge_World_Map::ChallengeCount_t,unsigned short,bool (*)(class UnderlordID_t const &,class UnderlordID_t const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class UnderlordID_t,struct CDAC_DB_Page_Challenge_World_Map::ChallengeCount_t,unsigned short,bool (*)(class UnderlordID_t const &,class UnderlordID_t const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<class UnderlordID_t,struct CDAC_DB_Page_Challenge_World_Map::ChallengeCount_t,unsigned short,bool (*)(class UnderlordID_t const &,class UnderlordID_t const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<int,class CEntityHandle,unsigned short,bool (*)(int const &,int const &)>::Node_t,unsigned short,class CUtlMap<int,class CEntityHandle,unsigned short,bool (*)(int const &,int const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<int,class CEntityHandle,unsigned short,bool (*)(int const &,int const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<int,class CEntityHandle,unsigned short,bool (*)(int const &,int const &)>::Node_t const*);
template unsigned short CUtlLinkedList<struct CDACPurchaseController::AuthResponse_t,unsigned short,false,unsigned short,class CUtlMemory<struct UtlLinkedListElem_t<struct CDACPurchaseController::AuthResponse_t,unsigned short>,unsigned short>>::AllocInternal(bool);
template int CUtlRBTree<struct CUtlMap<class EventCurrencyID_t,struct EventDiffCache_t::Currency_t,int,class CDefLess<class EventCurrencyID_t> >::Node_t,int,class CUtlMap<class EventCurrencyID_t,struct EventDiffCache_t::Currency_t,int,class CDefLess<class EventCurrencyID_t> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class EventCurrencyID_t,struct EventDiffCache_t::Currency_t,int,class CDefLess<class EventCurrencyID_t> >::Node_t,int>,int>>::NewNode(struct CUtlMap<class EventCurrencyID_t,struct EventDiffCache_t::Currency_t,int,class CDefLess<class EventCurrencyID_t> >::Node_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<int,int,unsigned short,bool (*)(int const &,int const &)>::Node_t,unsigned short,class CUtlMap<int,int,unsigned short,bool (*)(int const &,int const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<int,int,unsigned short,bool (*)(int const &,int const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<int,int,unsigned short,bool (*)(int const &,int const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<int,class Vector,unsigned short,bool (*)(int const &,int const &)>::Node_t,unsigned short,class CUtlMap<int,class Vector,unsigned short,bool (*)(int const &,int const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<int,class Vector,unsigned short,bool (*)(int const &,int const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<int,class Vector,unsigned short,bool (*)(int const &,int const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct ImportedDesc_t,unsigned short,bool (*)(struct ImportedDesc_t const &,struct ImportedDesc_t const &),class CUtlMemory<struct UtlRBTreeNode_t<struct ImportedDesc_t,unsigned short>,unsigned short>>::NewNode(struct ImportedDesc_t const*);
template unsigned short CUtlLinkedList<class CBaseCubemap *,unsigned short,false,unsigned short,class CUtlMemory<struct UtlLinkedListElem_t<class CBaseCubemap *,unsigned short>,unsigned short>>::AllocInternal(bool);
template unsigned short CUtlRBTree<struct CUtlMap<int,class CUtlVector<struct CEntityDebugGameSystem::DebugScrollingMessage_t,class CUtlMemory<struct CEntityDebugGameSystem::DebugScrollingMessage_t,int> > *,unsigned short,bool (*)(int const &,int const &)>::Node_t,unsigned short,class CUtlMap<int,class CUtlVector<struct CEntityDebugGameSystem::DebugScrollingMessage_t,class CUtlMemory<struct CEntityDebugGameSystem::DebugScrollingMessage_t,int> > *,unsigned short,bool (*)(int const &,int const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<int,class CUtlVector<struct CEntityDebugGameSystem::DebugScrollingMessage_t,class CUtlMemory<struct CEntityDebugGameSystem::DebugScrollingMessage_t,int> > *,unsigned short,bool (*)(int const &,int const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<int,class CUtlVector<struct CEntityDebugGameSystem::DebugScrollingMessage_t,class CUtlMemory<struct CEntityDebugGameSystem::DebugScrollingMessage_t,int> > *,unsigned short,bool (*)(int const &,int const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<unsigned int,class CMapSpawnGroup *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::Node_t,unsigned short,class CUtlMap<unsigned int,class CMapSpawnGroup *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<unsigned int,class CMapSpawnGroup *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<unsigned int,class CMapSpawnGroup *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<unsigned int,struct CSteamController::PendingHTTPRequest_t,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::Node_t,unsigned short,class CUtlMap<unsigned int,struct CSteamController::PendingHTTPRequest_t,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<unsigned int,struct CSteamController::PendingHTTPRequest_t,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<unsigned int,struct CSteamController::PendingHTTPRequest_t,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::Node_t const*);
template unsigned short CUtlLinkedList<short,unsigned short,false,unsigned short,class CUtlMemory<struct UtlLinkedListElem_t<short,unsigned short>,unsigned short>>::AllocInternal(bool);
template unsigned short CUtlLinkedList<class C_RopeKeyframe *,unsigned short,false,unsigned short,class CUtlMemory<struct UtlLinkedListElem_t<class C_RopeKeyframe *,unsigned short>,unsigned short>>::AllocInternal(bool);
template int CUtlRBTree<struct CUtlMap<enum EDACGameMessages,struct CDACNetwork_Client::MsgStats_t,int,class CDefLess<enum EDACGameMessages> >::Node_t,int,class CUtlMap<enum EDACGameMessages,struct CDACNetwork_Client::MsgStats_t,int,class CDefLess<enum EDACGameMessages> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<enum EDACGameMessages,struct CDACNetwork_Client::MsgStats_t,int,class CDefLess<enum EDACGameMessages> >::Node_t,int>,int>>::NewNode(struct CUtlMap<enum EDACGameMessages,struct CDACNetwork_Client::MsgStats_t,int,class CDefLess<enum EDACGameMessages> >::Node_t const*);
template unsigned short CUtlRBTree<class C_BaseEntity *,unsigned short,bool (*)(class C_BaseEntity * const &,class C_BaseEntity * const &),class CUtlMemory<struct UtlRBTreeNode_t<class C_BaseEntity *,unsigned short>,unsigned short>>::NewNode(class C_BaseEntity * const*);
template unsigned short CUtlLinkedList<class C_BaseCombatWeapon *,unsigned short,false,unsigned short,class CUtlMemory<struct UtlLinkedListElem_t<class C_BaseCombatWeapon *,unsigned short>,unsigned short>>::AllocInternal(bool);
template unsigned short CUtlLinkedList<struct EntityListEntityEntry_t,unsigned short,false,unsigned short,class CUtlMemory<struct UtlLinkedListElem_t<struct EntityListEntityEntry_t,unsigned short>,unsigned short>>::AllocInternal(bool);
template unsigned short CUtlRBTree<struct CUtlMap<unsigned int,struct C_SoundscapeSystem::SoundscapeInfo_t *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::Node_t,unsigned short,class CUtlMap<unsigned int,struct C_SoundscapeSystem::SoundscapeInfo_t *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<unsigned int,struct C_SoundscapeSystem::SoundscapeInfo_t *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<unsigned int,struct C_SoundscapeSystem::SoundscapeInfo_t *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::Node_t const*);
template unsigned short CUtlLinkedList<struct CClientThinkList::ThinkEntry_t,unsigned short,false,unsigned short,class CUtlMemory<struct UtlLinkedListElem_t<struct CClientThinkList::ThinkEntry_t,unsigned short>,unsigned short>>::AllocInternal(bool);
template unsigned short CUtlRBTree<struct CUtlMap<enum ECameraType,class ICamera * (*)(class ICameraManager const *),unsigned short,bool (*)(enum ECameraType const &,enum ECameraType const &)>::Node_t,unsigned short,class CUtlMap<enum ECameraType,class ICamera * (*)(class ICameraManager const *),unsigned short,bool (*)(enum ECameraType const &,enum ECameraType const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<enum ECameraType,class ICamera * (*)(class ICameraManager const *),unsigned short,bool (*)(enum ECameraType const &,enum ECameraType const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<enum ECameraType,class ICamera * (*)(class ICameraManager const *),unsigned short,bool (*)(enum ECameraType const &,enum ECameraType const &)>::Node_t const*);
template unsigned short CUtlRBTree<int,unsigned short,bool (*)(int const &,int const &),class CUtlMemory<struct UtlRBTreeNode_t<int,unsigned short>,unsigned short>>::NewNode(int const*);
template unsigned short CUtlRBTree<struct CUtlMap<class CEntityIndex,float,unsigned short,bool (*)(class CEntityIndex const &,class CEntityIndex const &)>::Node_t,unsigned short,class CUtlMap<class CEntityIndex,float,unsigned short,bool (*)(class CEntityIndex const &,class CEntityIndex const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class CEntityIndex,float,unsigned short,bool (*)(class CEntityIndex const &,class CEntityIndex const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<class CEntityIndex,float,unsigned short,bool (*)(class CEntityIndex const &,class CEntityIndex const &)>::Node_t const*);
template unsigned short CUtlRBTree<unsigned int,unsigned short,bool (*)(unsigned int const &,unsigned int const &),class CUtlMemory<struct UtlRBTreeNode_t<unsigned int,unsigned short>,unsigned short>>::NewNode(unsigned int const*);
template unsigned short CUtlRBTree<struct CUtlMap<class C_BaseEntity *,class CPhysSaveRestoreBlockHandler::CEntityRestoreSet *,unsigned short,bool (*)(class C_BaseEntity * const &,class C_BaseEntity * const &)>::Node_t,unsigned short,class CUtlMap<class C_BaseEntity *,class CPhysSaveRestoreBlockHandler::CEntityRestoreSet *,unsigned short,bool (*)(class C_BaseEntity * const &,class C_BaseEntity * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class C_BaseEntity *,class CPhysSaveRestoreBlockHandler::CEntityRestoreSet *,unsigned short,bool (*)(class C_BaseEntity * const &,class C_BaseEntity * const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<class C_BaseEntity *,class CPhysSaveRestoreBlockHandler::CEntityRestoreSet *,unsigned short,bool (*)(class C_BaseEntity * const &,class C_BaseEntity * const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct AsyncCaption_t::BlockInfo_t,unsigned short,bool (*)(struct AsyncCaption_t::BlockInfo_t const &,struct AsyncCaption_t::BlockInfo_t const &),class CUtlMemory<struct UtlRBTreeNode_t<struct AsyncCaption_t::BlockInfo_t,unsigned short>,unsigned short>>::NewNode(struct AsyncCaption_t::BlockInfo_t const*);
template unsigned short CUtlLinkedList<class CAsyncCaption *,unsigned short,false,unsigned short,class CUtlMemory<struct UtlLinkedListElem_t<class CAsyncCaption *,unsigned short>,unsigned short>>::AllocInternal(bool);
template unsigned short CUtlLinkedList<class C_LocalTempEntity *,unsigned short,false,unsigned short,class CUtlMemory<struct UtlLinkedListElem_t<class C_LocalTempEntity *,unsigned short>,unsigned short>>::AllocInternal(bool);
template unsigned short CUtlRBTree<char const *,unsigned short,bool (*)(char const * const &,char const * const &),class CUtlMemory<struct UtlRBTreeNode_t<char const *,unsigned short>,unsigned short>>::NewNode(char const * const*);
template unsigned short CUtlRBTree<struct CUtlMap<class CAssetModifierContainer::CAssetModifierIndex,class CUtlVector<class CAssetModifier const *,class CUtlMemory<class CAssetModifier const *,int> > *,unsigned short,class CDefLess<class CAssetModifierContainer::CAssetModifierIndex> >::Node_t,unsigned short,class CUtlMap<class CAssetModifierContainer::CAssetModifierIndex,class CUtlVector<class CAssetModifier const *,class CUtlMemory<class CAssetModifier const *,int> > *,unsigned short,class CDefLess<class CAssetModifierContainer::CAssetModifierIndex> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class CAssetModifierContainer::CAssetModifierIndex,class CUtlVector<class CAssetModifier const *,class CUtlMemory<class CAssetModifier const *,int> > *,unsigned short,class CDefLess<class CAssetModifierContainer::CAssetModifierIndex> >::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<class CAssetModifierContainer::CAssetModifierIndex,class CUtlVector<class CAssetModifier const *,class CUtlMemory<class CAssetModifier const *,int> > *,unsigned short,class CDefLess<class CAssetModifierContainer::CAssetModifierIndex> >::Node_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<char const *,int,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t,unsigned short,class CUtlMap<char const *,int,unsigned short,bool (*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,int,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<char const *,int,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t const*);
template unsigned short CUtlRBTree<class CChoreoEvent *,unsigned short,bool (*)(class CChoreoEvent * const &,class CChoreoEvent * const &),class CUtlMemory<struct UtlRBTreeNode_t<class CChoreoEvent *,unsigned short>,unsigned short>>::NewNode(class CChoreoEvent * const*);
template unsigned short CUtlRBTree<struct CUtlMap<char const *,class CEntityClass *,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t,unsigned short,class CUtlMap<char const *,class CEntityClass *,unsigned short,bool (*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,class CEntityClass *,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<char const *,class CEntityClass *,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<char const *,class CEntityComponentHelper *,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t,unsigned short,class CUtlMap<char const *,class CEntityComponentHelper *,unsigned short,bool (*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,class CEntityComponentHelper *,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<char const *,class CEntityComponentHelper *,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct GCSDK::SOID_t,unsigned short,bool (*)(struct GCSDK::SOID_t const &,struct GCSDK::SOID_t const &),class CUtlMemory<struct UtlRBTreeNode_t<struct GCSDK::SOID_t,unsigned short>,unsigned short>>::NewNode(struct GCSDK::SOID_t const*);
