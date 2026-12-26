#pragma once
// src: RTTI (7 server.dll <=64B RTTI classes: CPVSManager, CDAC_Item_AnessixsGift,
//            CDAC_Modifier_Poison, CFuncNavObstruction, CGameJobSystem,
//            CInventoryManager, CTalentFactoryDictionary);
//      reads existing frozen headers read-only (0 frozen-header edits, 0 shadow structs).
// Standalone Source 2 server <=64B RTTI leaf methods header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_pvs_manager.h"
#include "source2/server_item_anessixs_gift.h"
#include "source2/server_modifier_poison.h"
#include "source2/server_func_nav_obstruction.h"
#include "source2/game_job_system.h"
#include "source2/server_econ_wearable.h"
#include "source2/dac_inventory.h"
#include "source2/modifier_factory_dictionary.h"

namespace ServerRTTILeavesDetail {

class IPVSExt : public IPVS {
public:
    virtual void Pvs14();
    virtual void MergePVSExt(void* pArg1, void* pArg2, int32_t nFlags); // slot 15 (+0x78)
};

void LeafAnessixBaseEnd(CBaseEntity* pSelf);                           // src: server.dll:0x0cc860
void LeafPoisonFinishDestroy(CDAC_Modifier_Poison* pSelf);             // src: server.dll:0x29daf0
void* LeafGetJobQueue();                                               // src: server.dll:0xbf1ff0
void LeafFlushJobQueue(void* pQueue);                                  // src: server.dll:0xbf5110
void* LeafGetInventorySubsystem();                                     // src: server.dll:0x9c05d0
void LeafResetInventorySubsystem(void* pSub);                          // src: server.dll:0x9c0870
uint16_t* LeafSymTableFind(void* pSymTable, uint16_t* pOut, const char* pszName); // src: server.dll:0xbe9410
const char* LeafSymTableString(void* pSymTable, const uint16_t* pSym); // src: server.dll:0xbe9550

} // namespace ServerRTTILeavesDetail

class CPVSManagerOps : public CPVSManager {
public:
    void MergePVSExt(uint32_t nWorldId, void* pArg1, void* pArg2, int32_t nFlags); // server.dll:0x92ba70 (58 B, exact-refs)
};
static_assert(sizeof(CPVSManagerOps) == sizeof(CPVSManager), "CPVSManagerOps size");

class CDAC_Item_AnessixsGiftOps : public CDAC_Item_AnessixsGift {
public:
    void EndAbility(); // server.dll:0x220ca0 (31 B)
};
static_assert(sizeof(CDAC_Item_AnessixsGiftOps) == sizeof(CDAC_Item_AnessixsGift), "CDAC_Item_AnessixsGiftOps size");

class CDAC_Modifier_PoisonOps : public CDAC_Modifier_Poison {
public:
    void OnDestroy(); // server.dll:0x29d6c0 (31 B)
};
static_assert(sizeof(CDAC_Modifier_PoisonOps) == sizeof(CDAC_Modifier_Poison), "CDAC_Modifier_PoisonOps size");

class CFuncNavObstructionOps : public CFuncNavObstruction {
public:
    void Spawn(); // server.dll:0x3b8700 (31 B)
};
static_assert(sizeof(CFuncNavObstructionOps) == sizeof(CFuncNavObstruction), "CFuncNavObstructionOps size");

class CServerGameJobSystemOps : public CGameJobSystem {
public:
    void Shutdown(); // server.dll:0x7223d0 (21 B)
};
static_assert(sizeof(CServerGameJobSystemOps) == sizeof(CGameJobSystem), "CServerGameJobSystemOps size");

class CInventoryManagerOps : public CInventoryManager {
public:
    void ResetSubsystem(); // server.dll:0x99aee0 (21 B)
};
static_assert(sizeof(CInventoryManagerOps) == sizeof(CInventoryManager), "CInventoryManagerOps size");

class CTalentFactoryDictionaryOps : public CTalentFactoryDictionary {
public:
    const char* LookupFactoryName(const char* pszName); // server.dll:0x2a4eb0 (53 B)
};
static_assert(sizeof(CTalentFactoryDictionaryOps) == sizeof(CTalentFactoryDictionary), "CTalentFactoryDictionaryOps size");
