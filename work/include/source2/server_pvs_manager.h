#pragma once
// src: RTTI (.?AVCPVSManager@@ in server.dll, COL off=0x0);
//      reads server_entities.h read-only.
// Standalone Source 2 server CPVSManager header.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "server_entities.h"

// One set of visible clusters. src: the callers build it over a buffer of 0x200 bytes, as public Source SDK triggers.cpp and
//      util.cpp do with `byte pvs[MAX_MAP_CLUSTERS/8]` (server.dll:0x97741f, 0x98bd13); 24 bytes, copied as one block (0x92b870).
struct vis_info_t { // the name: 0xb3f70 logs "vis_info_t::IsInPVS"; public hl2sdk eiface.h (cs2, dota) declares struct vis_info_t
    vis_info_t() {}
    vis_info_t(uint8_t* pPVS, int nPVSSize) : m_pPVS(pPVS), m_nPVSSize(nPVSSize), m_flRadius(0.0f), m_nWorldId(0) {}

    bool IsInPVS(int nCluster) const; // server.dll:0xb3f70, logs its own name

    uint8_t* m_pPVS;     // +0x00
    int m_nPVSSize;      // +0x08
    float m_flRadius;    // +0x0c guess: name (a float that starts as 0)
    uint32_t m_nWorldId; // +0x10 the spawn group the set belongs to (compared at 0x98bc6e)
};
static_assert(sizeof(vis_info_t) == 0x18, "vis_info_t size");
typedef vis_info_t PVSInfo_t; // older name, still used by server_check_client.h

struct CPVSEntityIterator {
    CPVSEntityIterator(void* pArg1, void* pArg2); // src: server.dll:0xb1cd40
    CBaseEntity* First();                         // src: server.dll:0xb26f00
    CBaseEntity* Next();                          // src: server.dll:0xb2a700

    uint64_t m_pEntityList;   // +0x00
    uint64_t m_pCurrentNode;  // +0x08
    uint64_t m_nChunkIndex;   // +0x10
    uint64_t m_nSlotFlags;    // +0x18
};
static_assert(sizeof(CPVSEntityIterator) == 0x20, "CPVSEntityIterator size");

class IPVS {
public:
    virtual void Pvs0();
    virtual bool AddOriginToPVS(const Vector* pOrigin, int32_t nCluster, void* pArg3, void* pArg4); // slot 1 (+0x08)
    virtual void Pvs2(); virtual void Pvs3(); virtual void Pvs4();
    virtual vis_info_t GetPVSInfoForCluster(int32_t nCluster, int32_t nFlags); // slot 5 (+0x28) guess: name
    virtual void Pvs6(); virtual void Pvs7(); virtual void Pvs8(); virtual void Pvs9();
    virtual bool CheckBoxInPVS(const Vector& mins, const Vector& maxs, const vis_info_t& pvs); // slot 10 (+0x50)
    virtual void Pvs11(); virtual void Pvs12();
    virtual void GetPVSForCluster(int32_t nCluster, void* pDest, int32_t nSize); // slot 13 (+0x68)
};

// The interface behind the global (str "PVSManagerGameSystem"). src: RTTI, the second base of CPVSManager at +0x10 (vtable 0xf67600);
// the names are those of the public Source SDK engine interface (eiface.h) that util.cpp and triggers.cpp call at the same places.
class IPVSManager {
public:
    virtual IPVS* GetPVS(uint32_t nWorldId) = 0; // slot 0
    virtual bool AddOriginInClusterToPVS(uint32_t nWorldId, const Vector* pOrigin, int32_t nCluster, void* pArg3, void* pArg4) = 0; // slot 1 guess: name (not that of slot 9: MSVC puts overloads side by side in the vtable)
    virtual void PVSManagerSlot2() = 0; virtual void PVSManagerSlot3() = 0;
    virtual int GetClusterForOrigin(uint32_t nWorldId, const Vector& org) = 0; // slot 4 (+0x20): UTIL_EntitiesInPVS 0x98bdf1
    virtual bool GetPVSInfoForCluster(uint32_t nWorldId, int32_t nCluster, vis_info_t* pOutPVS) = 0; // slot 5 (+0x28): UTIL_EntitiesInPVS 0x98be1b; guess: name (SDK GetPVSForCluster)
    virtual void PVSManagerSlot6() = 0;
    virtual bool CheckBoxInPVS(uint32_t nWorldId, const Vector& mins, const Vector& maxs, const vis_info_t& pvs) = 0; // slot 7 (+0x38): UTIL_EntitiesInPVS 0x98bf89
    virtual void PVSManagerSlot8() = 0;
    virtual void AddOriginToPVS(uint32_t nWorldId, const Vector& org, vis_info_t* pVisInfo) = 0; // slot 9 (+0x48): 0x92b990
};
extern IPVSManager* g_pPVSManager; // src: server.dll:0x12ba2e0

class CPVSManager {
public:
    virtual IPVS* GetPVS(uint32_t nWorldId); // slot 0 (+0x00)

    void InvalidateAllEntityPVS();                                                                      // server.dll:0x92b6e0 (61 B)
    bool AddOriginToPVS(uint32_t nWorldId, const Vector* pOrigin, int32_t nCluster, void* pArg3, void* pArg4); // server.dll:0x92b780 (78 B)
    bool GetPVSInfoForCluster(uint32_t nWorldId, int32_t nCluster, vis_info_t* pOutPVS);                 // server.dll:0x92b870 (87 B)
    bool CheckBoxInPVS(uint32_t nWorldId, const Vector& mins, const Vector& maxs, const vis_info_t& pvs); // server.dll:0x92b910 (68 B)
    void GetPVSForCluster(uint32_t nWorldId, int32_t nCluster, void* pDest, int32_t nSize);             // server.dll:0x92b9d0 (84 B)
};
