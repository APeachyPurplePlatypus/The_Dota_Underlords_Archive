#pragma once
// src: RTTI (.?AVCPhysicsGameSystem@@ in server.dll);
//      str (`"SV"`, `"%s:  CPhysicsGameSystem::GameDeactivate\n"`);
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, imp:tier0.dll!LoggingSystem_Log;
//      schema (work/schemas/server.dll.json via work/include/source2/server_entities.h)
// Standalone Source 2 server CPhysicsGameSystem header (reads server_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern int LOG_PHYSICS_SYS; // src: server.dll:0x125a558

struct CPhysicsCallbackDesc {
    void* m_pContext;
    void (*m_pfnCallback)();
};
static_assert(sizeof(CPhysicsCallbackDesc) == 0x10, "CPhysicsCallbackDesc size");

class IPhysicsResourceRegistrar {
public:
    virtual void PrSlot0(); virtual void PrSlot1(); virtual void PrSlot2(); virtual void PrSlot3();
    virtual void PrSlot4(); virtual void PrSlot5(); virtual void PrSlot6(); virtual void PrSlot7();
    virtual void PrSlot8(); virtual void PrSlot9(); virtual void PrSlot10(); virtual void PrSlot11();
    virtual void UnregisterCallback(const CPhysicsCallbackDesc* pDesc); // slot 12 (+0x60)
};

class IPhysicsWorldServer {
public:
    virtual void PwSlot0(); virtual void PwSlot1(); virtual void PwSlot2(); virtual void PwSlot3();
    virtual void PwSlot4(); virtual void PwSlot5(); virtual void PwSlot6(); virtual void PwSlot7();
    virtual void PwSlot8(); virtual void PwSlot9(); virtual void PwSlot10(); virtual void PwSlot11();
    virtual void PwSlot12(); virtual void PwSlot13(); virtual void PwSlot14(); virtual void PwSlot15();
    virtual void PwSlot16(); virtual void PwSlot17(); virtual void PwSlot18(); virtual void PwSlot19();
    virtual void PwSlot20(); virtual void PwSlot21(); virtual void PwSlot22(); virtual void PwSlot23();
    virtual void PwSlot24(); virtual void PwSlot25(); virtual void PwSlot26(); virtual void PwSlot27();
    virtual void PwSlot28(); virtual void PwSlot29(); virtual void PwSlot30(); virtual void PwSlot31();
    virtual void PwSlot32(); virtual void PwSlot33(); virtual void PwSlot34(); virtual void PwSlot35();
    virtual void PwSlot36(); virtual void PwSlot37(); virtual void PwSlot38(); virtual void PwSlot39();
    virtual void PwSlot40(); virtual void PwSlot41(); virtual void PwSlot42(); virtual void PwSlot43();
    virtual void PwSlot44(); virtual void PwSlot45(); virtual void PwSlot46(); virtual void PwSlot47();
    virtual void PwSlot48(); virtual void PwSlot49(); virtual void PwSlot50(); virtual void PwSlot51();
    virtual void PwSlot52(); virtual void PwSlot53(); virtual void PwSlot54(); virtual void PwSlot55();
    virtual void PwSlot56(); virtual void PwSlot57(); virtual void PwSlot58(); virtual void PwSlot59();
    virtual void PwSlot60(); virtual void PwSlot61(); virtual void PwSlot62(); virtual void PwSlot63();
    virtual void PwSlot64(); virtual void PwSlot65(); virtual void PwSlot66(); virtual void PwSlot67();
    virtual void PwSlot68(); virtual void PwSlot69(); virtual void PwSlot70(); virtual void PwSlot71();
    virtual void PwSlot72(); virtual void PwSlot73(); virtual void PwSlot74(); virtual void PwSlot75();
    virtual void PwSlot76(); virtual void PwSlot77(); virtual void PwSlot78(); virtual void PwSlot79();
    virtual void PwSlot80(); virtual void PwSlot81(); virtual void PwSlot82(); virtual void PwSlot83();
    virtual void PwSlot84(); virtual void PwSlot85(); virtual void PwSlot86(); virtual void PwSlot87();
    virtual void PwSlot88(); virtual void PwSlot89(); virtual void PwSlot90(); virtual void PwSlot91();
    virtual void PwSlot92(); virtual void PwSlot93(); virtual void PwSlot94(); virtual void PwSlot95();
    virtual void PwSlot96(); virtual void PwSlot97(); virtual void PwSlot98(); virtual void PwSlot99();
    virtual void PwSlot100(); virtual void PwSlot101(); virtual void PwSlot102(); virtual void PwSlot103();
    virtual void PwSlot104(); virtual void PwSlot105(); virtual void PwSlot106(); virtual void PwSlot107();
    virtual void PwSlot108(); virtual void PwSlot109(); virtual void PwSlot110(); virtual void PwSlot111();
    virtual void PwSlot112(); virtual void PwSlot113(); virtual void PwSlot114(); virtual void PwSlot115();
    virtual void PwSlot116(); virtual void PwSlot117(); virtual void PwSlot118(); virtual void PwSlot119();
    virtual void PwSlot120(); virtual void PwSlot121(); virtual void PwSlot122(); virtual void PwSlot123();
    virtual void PwSlot124(); virtual void PwSlot125(); virtual void PwSlot126(); virtual void PwSlot127();
    virtual void PwSlot128(); virtual void PwSlot129(); virtual void PwSlot130(); virtual void PwSlot131();
    virtual void PwSlot132(); virtual void PwSlot133(); virtual void PwSlot134(); virtual void PwSlot135();
    virtual void PwSlot136(); virtual void PwSlot137(); virtual void PwSlot138(); virtual void PwSlot139();
    virtual void PwSlot140(); virtual void PwSlot141(); virtual void PwSlot142(); virtual void PwSlot143();
    virtual void PwSlot144(); virtual void PwSlot145(); virtual void PwSlot146(); virtual void PwSlot147();
    virtual void PwSlot148(); virtual void PwSlot149(); virtual void PwSlot150(); virtual void PwSlot151();
    virtual void PwSlot152(); virtual void PwSlot153(); virtual void PwSlot154(); virtual void PwSlot155();
    virtual void PwSlot156(); virtual void PwSlot157(); virtual void PwSlot158(); virtual void PwSlot159();
    virtual void PwSlot160(); virtual void PwSlot161(); virtual void PwSlot162(); virtual void PwSlot163();
    virtual void PwSlot164(); virtual void PwSlot165(); virtual void PwSlot166(); virtual void PwSlot167();
    virtual void PwSlot168(); virtual void PwSlot169(); virtual void PwSlot170(); virtual void PwSlot171();
    virtual void PwSlot172(); virtual void PwSlot173();
    virtual void SetActive(bool bActive); // slot 174 (+0x570)
};

struct CPhysicsWorldEntry {
    uint64_t m_nReserved00;      // +0x00
    IPhysicsWorldServer* m_pWorld;// +0x08
};

class CPhysicsGameSystem {
public:
    void* GetCallbackContext();                                              // src: server.dll:0x0a21b0
    CPhysicsWorldEntry* GetWorldEntry(int32_t nWorldIdx, int32_t nFlags);    // src: server.dll:0x3f7e90
    void GameDeactivate();                                                   // server.dll:0x3f7cf0 (132 B)
};

void Server_PhysicsDeactivateThunk(); // src: server.dll:0x3fdf00
extern IPhysicsResourceRegistrar* g_pPhysicsResourceRegistrar; // src: server.dll:0x1253d68
