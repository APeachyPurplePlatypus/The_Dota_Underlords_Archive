#pragma once
// src: RTTI (.?AVCDACInventoryManager@@, .?AVCInventoryManager@@ in client.dll;
//      client.dll:0x8f26a0, 0x8f2750, 0x8f27e0, 0x8f3760, 0x6a7090, 0x8f28c0, 0x6a7170)
// Canonical Source 2 CDACInventoryManager header.

#include <stddef.h>
#include <stdint.h>

#include "entity_common.h"
#include "server_econ_item_view.h"
#include "gc_client_system.h"
#include "gcsdk_shared_object_cache.h"
#include "gcsdk_shared_object_listener.h"
#include "tier1/utlhashmaplarge.h"
#include "tier1/utlmap.h"
#include "tier1/utlsortvector.h"
#include "tier1_containers.h"

using GCSDK::SOID_t;

class CEconItem;     // econ_item.h
class CEconItemView; // server_econ_item_view.h

typedef uint64_t itemid_t; // public SDK
class KeyValues;

// src: public SDK econ_item_constants.h; client.dll:0x8f57cd (bt eax, 0x1e)
enum { kBackendPosition_Unacked = 1 << 30 };
// Tested by CInventoryManager slot 48 (client.dll:0x8f386d); not in the public SDK, role unresolved. guess: name
enum { kBackendPosition_Flag29 = 1 << 29 };

// name: the CUtlSortVector assert strings (server.dll:0xfa0680)
class CInventoryListLess {
public:
    bool Less(CEconItemView* const& src1, CEconItemView* const& src2, void* pCtx);
};

// src: RTTI .?AVCPlayerInventory@@ : .?AVISharedObjectListener@GCSDK@@ (vtable server.dll:0xf98a58); names: public Source SDK 2013
//      econ_item_inventory.h unless marked guess.
class CPlayerInventory : public GCSDK::ISharedObjectListener {
public:
    CPlayerInventory(); // client.dll:0x8f4640
    void SOCreated(SOID_t owner, const GCSDK::CSharedObject* pObject, int32_t eEvent) override;   // slot 0: client.dll:0x8f4c70
    void SOUpdated(SOID_t owner, const GCSDK::CSharedObject* pObject, int32_t eEvent) override;   // slot 1: server.dll:0x99b4f0
    void SODestroyed(SOID_t owner, const GCSDK::CSharedObject* pObject, int32_t eEvent) override; // slot 2: server.dll:0x99b710
    void SOCacheSubscribed(SOID_t owner, int32_t eEvent) override;                                   // slot 3: server.dll:0x99ba50
    void SOCacheUnsubscribed(SOID_t owner, int32_t eEvent) override;                                 // slot 4: server.dll:0x99bc90
    virtual ~CPlayerInventory(); // slot 5 (+0x28): client.dll:0x8f47b0
    virtual bool CanPurchaseItems(int iItemCount) const; // slot 6: server.dll:0x99adf0
    virtual int GetMaxItemCount() const;                 // slot 7
    virtual void v08();
    virtual bool ItemShouldBeIncluded(int iItemPosition) const; // slot 9
    virtual void DumpInventoryToConsole(bool bRoot);     // slot 10: server.dll:0x99be60
    virtual void v11();
    virtual void ResetOwner(); // slot 12 (+0x60)
    virtual void v13();
    virtual void RemoveItem(itemid_t iItemID);           // slot 14: server.dll:0x99bf80
    // slot 15, client.dll:0x8f59a0 (empty on the server). guess: name and parameter names, from the event keys it writes.
    virtual void SendInventoryUpdatedEvent(int nReason, int nItemDef, itemid_t ulItemID);
    virtual void v16();
    virtual void OnItemChangedPosition(CEconItemView* pItem, uint32_t iOldPos); // slot 17
    virtual void v18();
    virtual void ItemHasBeenUpdated(CEconItemView* pItem, bool bUpdateAckFile, bool bWriteAckFile); // slot 19
    virtual void ItemIsBeingRemoved(CEconItemView* pItem); // slot 20

    SOID_t GetOwner() const { return m_OwnerID; }
    bool AddEconItem(const CEconItem* pItem, bool bUpdateAckFile, bool bWriteAckFile, bool bCheckForNewItems); // src: client.dll:0x8f4af0
    bool FilloutItemFromEconItem(CEconItemView* pScriptItem, const CEconItem* pEconItem);                      // server.dll:0x99bcc0
    CEconItemView* GetInventoryItemByItemID(itemid_t iIndex, int* pIndex = nullptr); // server.dll:0x99c010
    CEconItem* GetSOCDataForItem(itemid_t iItemID);                                  // server.dll:0x99c270
    void RemoveTestItemByItemDefIndex(uint32_t unDefIndex); // name in its message, client.dll:0xeb12c0 (expanded at 0x91233a)
    void AddTestItem(class CEconItemDefinition* pItemDef); // client.dll:0x8f4950 guess: name, counterpart of RemoveTestItemByItemDefIndex
    void RemoveAllItems(); // server.dll:0x99b7f0 guess: name (keeps the loaner items)

    SOID_t m_OwnerID;                                    // +0x08
    CUtlSortVector<CEconItemView*, CInventoryListLess> m_aInventoryItems; // +0x18
    CUtlHashMapLarge<itemid_t, CEconItem*> m_mapSOCData; // +0x40 guess: name
    bool m_bGotItemsFromGC;                              // +0x98
    bool m_bHasLoanerItems;                              // +0x99 guess: name; set by the function that adds one (server.dll:0x99b27c)
    bool m_bSubscribed;                                  // +0x9a
    GCSDK::CSharedObjectCache* m_pSOCache;               // +0xa0
};
static_assert(offsetof(CPlayerInventory, m_OwnerID) == 0x08, "m_OwnerID offset");
static_assert(offsetof(CPlayerInventory, m_aInventoryItems) == 0x18, "m_aInventoryItems offset");
static_assert(offsetof(CPlayerInventory, m_mapSOCData) == 0x40, "m_mapSOCData offset");
static_assert(offsetof(CPlayerInventory, m_bSubscribed) == 0x9a, "m_bSubscribed offset");
static_assert(offsetof(CPlayerInventory, m_pSOCache) == 0xa0, "m_pSOCache offset");

template <typename T>
class CInvUtlMemory {
public:
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    ~CInvUtlMemory() { Purge(); }

    void Purge() {
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T>
class CInvUtlVector {
public:
    int32_t m_Size;
    CInvUtlMemory<T> m_Memory;

    ~CInvUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CInvUtlVector<CPlayerInventory*>) == 0x18, "CInvUtlVector size");

struct InvSubMember20 {
    uint8_t m_OpaqueData[0x30]; // RULE-EXCEPTION: filler-member, opaque subobject at +0x20 destroyed by 0x123b40
    ~InvSubMember20();          // src: client.dll:0x123b40
};
// src: assert text of its NewNode (client.dll:0x92b830): CUtlRBTree<CUtlMap<unsigned int, CUtlString, int, ...>::Node_t, ...>
class CPersonaNameMap : public CUtlMap<unsigned int, CUtlString, int> {
public:
    // src: client.dll:0x8f3e80. The cache copies the placeholder into a freshly initialized string.
    int InsertPendingName(unsigned int accountID, const CUtlString& placeholder) {
        Node_t node(accountID);
        node.elem.Set(placeholder.Get());
        return m_Tree.InsertAllowDuplicates(node);
    }

    // src: public SDK CUtlMap::InsertOrReplace, with the search form of these modules (client.dll:0x8f4520)
    int InsertOrReplace(const unsigned int& unAccountID, const CUtlString& strPersonaName) {
        int i = FindKey(unAccountID);
        if (i != InvalidIndex()) {
            Element(i) = strPersonaName;
            return i;
        }
        return Insert(unAccountID, strPersonaName);
    }
};
struct InvSubMember70 {
    CPersonaNameMap m_mapPersonaNamesCache; // +0x00 (+0x70 of CInventoryManager) public SDK name
    bool m_bSortInProgress;                 // +0x30 (+0xa0 of CInventoryManager); set in SortBackpackBy (0x8f2ec0), cleared in CGBackpackSortFinished (0x8f3190)
    ~InvSubMember70();                      // src: client.dll:0x6af2e0
};
static_assert(sizeof(InvSubMember70) == 0x38, "InvSubMember70 size");
struct InvSubMemberA8 {
    uint8_t m_OpaqueData[0x40]; // RULE-EXCEPTION: filler-member, opaque subobject at +0xa8 destroyed by 0x344d80
    ~InvSubMemberA8();          // src: client.dll:0x344d80
};
struct InvSubMemberE8 {
    uint8_t m_OpaqueData[0xa8]; // RULE-EXCEPTION: filler-member, opaque subobject at +0xe8 destroyed by 0x8f47b0
    ~InvSubMemberE8();          // src: client.dll:0x8f47b0
};

struct CInvUtlString {
    char* m_pString;

    CInvUtlString() : m_pString(nullptr) {}
    explicit CInvUtlString(const char* pValue) : m_pString(nullptr) { Set(pValue); }
    CInvUtlString(CInvUtlString&& other) noexcept : m_pString(other.m_pString) { other.m_pString = nullptr; }
    ~CInvUtlString() {
        if (m_pString) {
            Purge();
        }
    }

    const char* Get() const { return m_pString ? m_pString : ""; }
    void Set(const char* pValue);          // src: client.dll:0xbf7c40
    void Format(const char* pFmt, ...);    // src: client.dll:0xbf6df0
    void Purge();                          // src: client.dll:0xaf4d00
};
static_assert(sizeof(CInvUtlString) == 0x08, "CInvUtlString size");

class CInventoryManager : public IGameSystem {
public:
    bool Init() override;
    void PostInit() override;
    void Shutdown() override;
    void GameInit(const EventGameInit_t& msg) override;
    void GameShutdown(const EventGameShutdown_t& msg) override;
    void GamePostInit(const EventGamePostInit_t& msg) override;
    void GamePreShutdown(const EventGamePreShutdown_t& msg) override;
    void BuildGameSessionManifest(const EventBuildGameSessionManifest_t& msg) override;
    void GameActivate(const EventGameActivate_t& msg) override;
    void ClientFullySignedOn(const EventClientFullySignedOn_t& msg) override;
    void ClientDisconnect(const EventClientDisconnect_t& msg) override;
    void GameDeactivate(const EventGameDeactivate_t& msg) override;
    void SpawnGroupPrecache(const EventSpawnGroupPrecache_t& msg) override;
    void SpawnGroupUncache(const EventSpawnGroupUncache_t& msg) override;
    void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) override;
    void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) override;
    void PreSpawnGroupUnload(const EventPreSpawnGroupUnload_t& msg) override;
    void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override;
    void ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t& msg) override; void v19() override; void v20() override; void v21() override;
    void v22() override; void v23() override; void v24() override; void v25() override;
    void v26() override; void v27() override; void v28() override; void v29() override;
    void v30() override; void v31() override; void v32() override; void v33() override;
    const char* GetName() override;
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    void v36() override; void v37() override;
    ~CInventoryManager() override {}
    virtual void v39();
    // src: guess - both inventory manager vtables use client.dll:0x8f26a0 at slot 40.
    virtual CPlayerInventory* FindInventoryForAccount(uint32_t unAccountID, bool bCheckLocal);
    virtual void v41();
    virtual void OnPostSchemaReloaded();           // slot 42 (+0x150)
    virtual CPlayerInventory* GetLocalInventory(); // slot 43 (+0x158)
    // slots 44 to 46: public SDK names (TF2 econ_item_inventory.h, in this order)
    virtual void PersonaName_Precache(uint32_t unAccountID);                           // client.dll:0x8f3e80
    virtual const char* PersonaName_Get(uint32_t unAccountID);                         // client.dll:0x8f4190
    virtual void PersonaName_Store(uint32_t unAccountID, const char* pszPersonaName);  // client.dll:0x8f4520
    // src: guess - client.dll slots 47, 49 and 50 shared by both inventory manager vtables.
    virtual CEconItemView* FindItemInLoadoutSlot(int32_t nSlot); // 0x8f3760
    // slot 48 (+0x180): client.dll:0x8f3800, appends the local items whose position has bit 29. guess: name
    virtual bool GetItemsWithFlag29(CUtlVector<CEconItemView*>* pItems);
    virtual void SwapItemIntoLoadoutSlot(CEconItemView* pItem, int32_t nSlot); // 0x8f2e20
    virtual int32_t SetItemLoadoutSlot(CEconItemView* pItem, int32_t nSlot,
                                       bool bForce, bool bAllowOverflow); // 0x8f2a90
    virtual void SortBackpackBy(uint32_t iSortType); // slot 51 (+0x198): client.dll:0x8f2ec0; public SDK econ_item_inventory.h name
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56();
    virtual int32_t GetLoadoutSlotForPosition(uint32_t unPos); // slot 57 (+0x1c8)

    void VerifyAckFileLoaded();                    // client.dll:0x8f3960 public SDK name
    void SaveAckFile();                            // client.dll:0x8f3cb0 public SDK name
    KeyValues* GetAckKeyForItem(CEconItemView* pItem);           // public SDK name
    bool HasBeenAckedByClient(CEconItemView* pItem);             // public SDK name
    void SetAckedByGC(CEconItemView* pItem, bool bSaveAckFile);  // public SDK name
    void ClearAckedByClient(CEconItemView* pItem);               // guess: name; client.dll:0x8f58db

    KeyValues* m_pkvItemClientAckFile;                 // +0x10 public SDK name
    bool m_bClientAckDirty;                            // +0x18 public SDK name
    uint8_t m_nAlign19[7];                             // +0x19..+0x20 (the opaque member below has alignment 1)
    InvSubMember20 m_Sub20;                            // +0x20
    CUtlVector<CPlayerInventory*> m_vecInventories;    // +0x50
    uint8_t m_OpaqueGap68[0x08];                       // +0x68 // RULE-EXCEPTION: filler-member, opaque alignment/tail field before +0x70
    InvSubMember70 m_Sub70;                            // +0x70
    InvSubMemberA8 m_SubA8;                            // +0xa8
};
static_assert(offsetof(CInventoryManager, m_pkvItemClientAckFile) == 0x10, "m_pkvItemClientAckFile offset");
static_assert(offsetof(CInventoryManager, m_Sub20) == 0x20, "m_Sub20 offset");
static_assert(offsetof(CInventoryManager, m_vecInventories) == 0x50, "m_vecInventories offset");
static_assert(offsetof(CInventoryManager, m_Sub70) == 0x70, "m_Sub70 offset");
static_assert(offsetof(CInventoryManager, m_SubA8) == 0xa8, "m_SubA8 offset");
static_assert(sizeof(CInventoryManager) == 0xe8, "CInventoryManager size");

class CDACInventoryManager : public CInventoryManager {
public:
    InvSubMemberE8 m_SubE8; // +0xe8

    CDACInventoryManager();
    CPlayerInventory* GetInventoryForAccount(uint32_t unAccountID, bool bCheckLocal);
    void PostInitLocalInventory();
    bool RegisterSharedObjectClasses();
    CEconItemView* GetItemInLoadoutSlot(int32_t nSlot);
    void ResetItemSchema();
    CInvUtlString FormatPanoramaIconPath(const char* pszIconPath);
};
static_assert(sizeof(CDACInventoryManager) == 0x190, "CDACInventoryManager size");
