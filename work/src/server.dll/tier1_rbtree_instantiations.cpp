// src: str (`C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier1\\utlrbtree.h` / `utllinkedlist.h`; the shipped __FUNCTION__ text of each
//            instance gives the full template argument list), server.dll; one explicit instantiation per distinct real type list.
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
class CBaseAchievement;
class CPlayerAchievementState;
class item_definition_index_t {
public:
    uint32_t unk0;
    item_definition_index_t() : unk0(0) {}
};
static_assert(sizeof(item_definition_index_t) == 4, "size");
struct ImportedDesc_t {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
};
static_assert(sizeof(ImportedDesc_t) == 24, "size");
struct CEntityDebugGameSystem {
public:
struct DebugScrollingMessage_t;
};
class CMapSpawnGroup;
class CBaseEntity;
class CBaseCombatWeapon;
struct TeamSharePVS_t {
    uint64_t unk0;
    uint64_t unk8;
};
static_assert(sizeof(TeamSharePVS_t) == 16, "size");
class CEntityIndex {
public:
    uint32_t unk0;
    CEntityIndex() : unk0((uint32_t)~0ull) {}
};
static_assert(sizeof(CEntityIndex) == 4, "size");
struct CMarkupManager {
public:
struct MarkupGroup_t;
};
struct CPhysSaveRestoreBlockHandler {
public:
class CEntityRestoreSet;
};
struct CLagCompensationManager {
public:
struct EntityLagData;
};
struct CSoundscapeSystem {
public:
struct SoundscapeInfo_t;
};
struct AsyncCaption_t {
public:
struct BlockInfo_t {
    uint64_t unk0;
    uint64_t unk8;
};
static_assert(sizeof(BlockInfo_t) == 16, "size");
};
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
struct CNavGameSystem {
public:
class CNavInfoForSpawnGroup;
};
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
struct CResponseCriteriaSet {
public:
struct CritEntry_t;
};
template <> class CUtlKeyValuePair<char const *,struct CMarkupManager::MarkupGroup_t *> {
public:
    uint64_t unk0;
    uint64_t unk8;
};
static_assert(sizeof(CUtlKeyValuePair<char const *,struct CMarkupManager::MarkupGroup_t *>) == 16, "size");
template unsigned short CUtlRBTree<struct CUtlMap<int,class CBaseAchievement *,unsigned short,bool (*)(int const &,int const &)>::Node_t,unsigned short,class CUtlMap<int,class CBaseAchievement *,unsigned short,bool (*)(int const &,int const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<int,class CBaseAchievement *,unsigned short,bool (*)(int const &,int const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<int,class CBaseAchievement *,unsigned short,bool (*)(int const &,int const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<int,class CPlayerAchievementState *,unsigned short,bool (*)(int const &,int const &)>::Node_t,unsigned short,class CUtlMap<int,class CPlayerAchievementState *,unsigned short,bool (*)(int const &,int const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<int,class CPlayerAchievementState *,unsigned short,bool (*)(int const &,int const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<int,class CPlayerAchievementState *,unsigned short,bool (*)(int const &,int const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<class item_definition_index_t,unsigned int,unsigned short,bool (*)(class item_definition_index_t const &,class item_definition_index_t const &)>::Node_t,unsigned short,class CUtlMap<class item_definition_index_t,unsigned int,unsigned short,bool (*)(class item_definition_index_t const &,class item_definition_index_t const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class item_definition_index_t,unsigned int,unsigned short,bool (*)(class item_definition_index_t const &,class item_definition_index_t const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<class item_definition_index_t,unsigned int,unsigned short,bool (*)(class item_definition_index_t const &,class item_definition_index_t const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct ImportedDesc_t,unsigned short,bool (*)(struct ImportedDesc_t const &,struct ImportedDesc_t const &),class CUtlMemory<struct UtlRBTreeNode_t<struct ImportedDesc_t,unsigned short>,unsigned short>>::NewNode(struct ImportedDesc_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<int,class CUtlVector<struct CEntityDebugGameSystem::DebugScrollingMessage_t,class CUtlMemory<struct CEntityDebugGameSystem::DebugScrollingMessage_t,int> > *,unsigned short,bool (*)(int const &,int const &)>::Node_t,unsigned short,class CUtlMap<int,class CUtlVector<struct CEntityDebugGameSystem::DebugScrollingMessage_t,class CUtlMemory<struct CEntityDebugGameSystem::DebugScrollingMessage_t,int> > *,unsigned short,bool (*)(int const &,int const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<int,class CUtlVector<struct CEntityDebugGameSystem::DebugScrollingMessage_t,class CUtlMemory<struct CEntityDebugGameSystem::DebugScrollingMessage_t,int> > *,unsigned short,bool (*)(int const &,int const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<int,class CUtlVector<struct CEntityDebugGameSystem::DebugScrollingMessage_t,class CUtlMemory<struct CEntityDebugGameSystem::DebugScrollingMessage_t,int> > *,unsigned short,bool (*)(int const &,int const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<unsigned int,class CMapSpawnGroup *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::Node_t,unsigned short,class CUtlMap<unsigned int,class CMapSpawnGroup *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<unsigned int,class CMapSpawnGroup *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<unsigned int,class CMapSpawnGroup *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<int,int,unsigned short,bool (*)(int const &,int const &)>::Node_t,unsigned short,class CUtlMap<int,int,unsigned short,bool (*)(int const &,int const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<int,int,unsigned short,bool (*)(int const &,int const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<int,int,unsigned short,bool (*)(int const &,int const &)>::Node_t const*);
template unsigned short CUtlRBTree<class CBaseEntity *,unsigned short,bool (*)(class CBaseEntity * const &,class CBaseEntity * const &),class CUtlMemory<struct UtlRBTreeNode_t<class CBaseEntity *,unsigned short>,unsigned short>>::NewNode(class CBaseEntity * const*);
template unsigned short CUtlLinkedList<class CBaseCombatWeapon *,unsigned short,false,unsigned short,class CUtlMemory<struct UtlLinkedListElem_t<class CBaseCombatWeapon *,unsigned short>,unsigned short>>::AllocInternal(bool);
template unsigned short CUtlRBTree<struct TeamSharePVS_t,unsigned short,bool (*)(struct TeamSharePVS_t const &,struct TeamSharePVS_t const &),class CUtlMemory<struct UtlRBTreeNode_t<struct TeamSharePVS_t,unsigned short>,unsigned short>>::NewNode(struct TeamSharePVS_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<class CEntityIndex,float,unsigned short,bool (*)(class CEntityIndex const &,class CEntityIndex const &)>::Node_t,unsigned short,class CUtlMap<class CEntityIndex,float,unsigned short,bool (*)(class CEntityIndex const &,class CEntityIndex const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class CEntityIndex,float,unsigned short,bool (*)(class CEntityIndex const &,class CEntityIndex const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<class CEntityIndex,float,unsigned short,bool (*)(class CEntityIndex const &,class CEntityIndex const &)>::Node_t const*);
template unsigned short CUtlLinkedList<class CUtlKeyValuePair<char const *,struct CMarkupManager::MarkupGroup_t *>,unsigned short,false,unsigned short,class CUtlMemory<struct UtlLinkedListElem_t<class CUtlKeyValuePair<char const *,struct CMarkupManager::MarkupGroup_t *>,unsigned short>,unsigned short>>::AllocInternal(bool);
template unsigned short CUtlRBTree<struct CUtlMap<class CBaseEntity *,class CPhysSaveRestoreBlockHandler::CEntityRestoreSet *,unsigned short,bool (*)(class CBaseEntity * const &,class CBaseEntity * const &)>::Node_t,unsigned short,class CUtlMap<class CBaseEntity *,class CPhysSaveRestoreBlockHandler::CEntityRestoreSet *,unsigned short,bool (*)(class CBaseEntity * const &,class CBaseEntity * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class CBaseEntity *,class CPhysSaveRestoreBlockHandler::CEntityRestoreSet *,unsigned short,bool (*)(class CBaseEntity * const &,class CBaseEntity * const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<class CBaseEntity *,class CPhysSaveRestoreBlockHandler::CEntityRestoreSet *,unsigned short,bool (*)(class CBaseEntity * const &,class CBaseEntity * const &)>::Node_t const*);
template unsigned short CUtlRBTree<unsigned int,unsigned short,bool (*)(unsigned int const &,unsigned int const &),class CUtlMemory<struct UtlRBTreeNode_t<unsigned int,unsigned short>,unsigned short>>::NewNode(unsigned int const*);
template unsigned short CUtlRBTree<struct CUtlMap<class CHandle<class CBaseEntity>,struct CLagCompensationManager::EntityLagData *,unsigned short,bool (*)(class CHandle<class CBaseEntity> const &,class CHandle<class CBaseEntity> const &)>::Node_t,unsigned short,class CUtlMap<class CHandle<class CBaseEntity>,struct CLagCompensationManager::EntityLagData *,unsigned short,bool (*)(class CHandle<class CBaseEntity> const &,class CHandle<class CBaseEntity> const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class CHandle<class CBaseEntity>,struct CLagCompensationManager::EntityLagData *,unsigned short,bool (*)(class CHandle<class CBaseEntity> const &,class CHandle<class CBaseEntity> const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<class CHandle<class CBaseEntity>,struct CLagCompensationManager::EntityLagData *,unsigned short,bool (*)(class CHandle<class CBaseEntity> const &,class CHandle<class CBaseEntity> const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<char const *,float,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t,unsigned short,class CUtlMap<char const *,float,unsigned short,bool (*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,float,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<char const *,float,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<unsigned int,struct CSoundscapeSystem::SoundscapeInfo_t *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::Node_t,unsigned short,class CUtlMap<unsigned int,struct CSoundscapeSystem::SoundscapeInfo_t *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<unsigned int,struct CSoundscapeSystem::SoundscapeInfo_t *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<unsigned int,struct CSoundscapeSystem::SoundscapeInfo_t *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct AsyncCaption_t::BlockInfo_t,unsigned short,bool (*)(struct AsyncCaption_t::BlockInfo_t const &,struct AsyncCaption_t::BlockInfo_t const &),class CUtlMemory<struct UtlRBTreeNode_t<struct AsyncCaption_t::BlockInfo_t,unsigned short>,unsigned short>>::NewNode(struct AsyncCaption_t::BlockInfo_t const*);
template unsigned short CUtlRBTree<char const *,unsigned short,bool (*)(char const * const &,char const * const &),class CUtlMemory<struct UtlRBTreeNode_t<char const *,unsigned short>,unsigned short>>::NewNode(char const * const*);
template unsigned short CUtlRBTree<struct CUtlMap<class CAssetModifierContainer::CAssetModifierIndex,class CUtlVector<class CAssetModifier const *,class CUtlMemory<class CAssetModifier const *,int> > *,unsigned short,class CDefLess<class CAssetModifierContainer::CAssetModifierIndex> >::Node_t,unsigned short,class CUtlMap<class CAssetModifierContainer::CAssetModifierIndex,class CUtlVector<class CAssetModifier const *,class CUtlMemory<class CAssetModifier const *,int> > *,unsigned short,class CDefLess<class CAssetModifierContainer::CAssetModifierIndex> >::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class CAssetModifierContainer::CAssetModifierIndex,class CUtlVector<class CAssetModifier const *,class CUtlMemory<class CAssetModifier const *,int> > *,unsigned short,class CDefLess<class CAssetModifierContainer::CAssetModifierIndex> >::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<class CAssetModifierContainer::CAssetModifierIndex,class CUtlVector<class CAssetModifier const *,class CUtlMemory<class CAssetModifier const *,int> > *,unsigned short,class CDefLess<class CAssetModifierContainer::CAssetModifierIndex> >::Node_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<unsigned int,class CNavGameSystem::CNavInfoForSpawnGroup *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::Node_t,unsigned short,class CUtlMap<unsigned int,class CNavGameSystem::CNavInfoForSpawnGroup *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<unsigned int,class CNavGameSystem::CNavInfoForSpawnGroup *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<unsigned int,class CNavGameSystem::CNavInfoForSpawnGroup *,unsigned short,bool (*)(unsigned int const &,unsigned int const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<char const *,int,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t,unsigned short,class CUtlMap<char const *,int,unsigned short,bool (*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,int,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<char const *,int,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t const*);
template unsigned short CUtlRBTree<class CChoreoEvent *,unsigned short,bool (*)(class CChoreoEvent * const &,class CChoreoEvent * const &),class CUtlMemory<struct UtlRBTreeNode_t<class CChoreoEvent *,unsigned short>,unsigned short>>::NewNode(class CChoreoEvent * const*);
template unsigned short CUtlRBTree<struct CUtlMap<char const *,class CEntityClass *,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t,unsigned short,class CUtlMap<char const *,class CEntityClass *,unsigned short,bool (*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,class CEntityClass *,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<char const *,class CEntityClass *,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<char const *,class CEntityComponentHelper *,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t,unsigned short,class CUtlMap<char const *,class CEntityComponentHelper *,unsigned short,bool (*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,class CEntityComponentHelper *,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<char const *,class CEntityComponentHelper *,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t const*);
template unsigned short CUtlRBTree<struct GCSDK::SOID_t,unsigned short,bool (*)(struct GCSDK::SOID_t const &,struct GCSDK::SOID_t const &),class CUtlMemory<struct UtlRBTreeNode_t<struct GCSDK::SOID_t,unsigned short>,unsigned short>>::NewNode(struct GCSDK::SOID_t const*);
template unsigned short CUtlRBTree<struct CUtlMap<char const *,struct CResponseCriteriaSet::CritEntry_t const *,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t,unsigned short,class CUtlMap<char const *,struct CResponseCriteriaSet::CritEntry_t const *,unsigned short,bool (*)(char const * const &,char const * const &)>::CKeyLess,class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const *,struct CResponseCriteriaSet::CritEntry_t const *,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t,unsigned short>,unsigned short>>::NewNode(struct CUtlMap<char const *,struct CResponseCriteriaSet::CritEntry_t const *,unsigned short,bool (*)(char const * const &,char const * const &)>::Node_t const*);
