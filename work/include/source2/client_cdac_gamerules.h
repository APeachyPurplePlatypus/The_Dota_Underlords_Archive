#pragma once
// src: RTTI (.?AVC_CDACGameRules@@ in client.dll:0x69b350, 0x893e00)
//      str "Base_CmdKeyValues" @ 0xd6e020, "dac_dashboard" @ 0xe3cfb0, "tutorial" @ 0xe3d830
//      imp tier0.dll!g_pMemAlloc
// Canonical Source 2 C_CDACGameRules header (reads tier0_memalloc.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "tier0_memalloc.h"

struct CDacProtoStringView {
    union {
        char m_szInline[16];
        const char* m_pPtr;
    };
    size_t m_nSize;     // +0x10
    size_t m_nCapacity; // +0x18

    const char* data() const {
        return (m_nCapacity < 16) ? m_szInline : m_pPtr;
    }
};
static_assert(offsetof(CDacProtoStringView, m_nSize) == 0x10, "CDacProtoStringView::m_nSize");
static_assert(offsetof(CDacProtoStringView, m_nCapacity) == 0x18, "CDacProtoStringView::m_nCapacity");

struct CDacGameRulesKV {
    uint8_t m_Opaque00[0x14]; // +0x00..+0x14 // RULE-EXCEPTION: filler-member, opaque KeyValues instance body (0x14 B)

    static void* operator new(size_t nSize); // src: client.dll:0xbfc8e0
    CDacGameRulesKV(const char* pszName);    // src: client.dll:0xbfc780
    bool ReadAsBinary(void* pBuf);           // src: client.dll:0xc01c40
    int32_t GetInt(const char* pszKey, int32_t nDefault); // src: client.dll:0xbfd8d0
};
static_assert(sizeof(CDacGameRulesKV) == 0x14, "CDacGameRulesKV size");

struct CDacGameRulesUtlBuf {
    void* m_pMemory;        // +0x00
    int32_t m_nAllocCount;  // +0x08
    int32_t m_nGrowSize;    // +0x0c
    uint8_t m_Opaque10[0x30];// +0x10..+0x40 // RULE-EXCEPTION: filler-member, opaque CUtlBuffer state tail

    CDacGameRulesUtlBuf(int32_t nGrowSize, int32_t nInitSize, int32_t nFlags); // src: client.dll:0xc10180
    void Put(const void* pSrc, int32_t nSize);                                 // src: client.dll:0xc11790

    ~CDacGameRulesUtlBuf() {
        if ((static_cast<uint32_t>(m_nGrowSize) & 0xc0000000u) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }
};
static_assert(offsetof(CDacGameRulesUtlBuf, m_nGrowSize) == 0x0c, "CDacGameRulesUtlBuf::m_nGrowSize");
static_assert(sizeof(CDacGameRulesUtlBuf) == 0x40, "CDacGameRulesUtlBuf size");

struct CDacServerInfoKVMsg {
    uint8_t m_Opaque00[0x40];           // +0x00..+0x40 // RULE-EXCEPTION: filler-member, opaque protobuf message prefix before raw KV string (+0x40)
    const CDacProtoStringView* m_pData; // +0x40
    uint8_t m_Opaque48[0x28];           // +0x48..+0x70 // RULE-EXCEPTION: filler-member, opaque protobuf message fields before cached KeyValues (+0x70)
    CDacGameRulesKV* m_pCachedKV;       // +0x70
};
static_assert(offsetof(CDacServerInfoKVMsg, m_pData) == 0x40, "CDacServerInfoKVMsg::m_pData");
static_assert(offsetof(CDacServerInfoKVMsg, m_pCachedKV) == 0x70, "CDacServerInfoKVMsg::m_pCachedKV");

// What a saved game says about itself. guess: names
enum EDACGameMode : int;
struct SaveGameInfo_t {
    bool m_bInvalid = true;   // +0x00
    int m_nTimestamp = 0;     // +0x04 "timestamp"
    int m_nRoundNumber = 0;   // +0x08 "roundnumber"
    EDACGameMode m_eGameMode = static_cast<EDACGameMode>(0); // +0x0c "egamemode"
};
static_assert(sizeof(SaveGameInfo_t) == 0x10, "SaveGameInfo_t size");

class C_CDACGameRules {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual ~C_CDACGameRules(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual uint32_t GetBaseDamageFlags(); // slot 30 (+0xf0)
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61();
    virtual void WriteGameStateInfo(struct KeyValues3* pKV); // slot 62 (+0x1f0), src: client.dll:0x69b460; guess: name

    SaveGameInfo_t ReadSaveGameInfo(const char* pszFilename); // src: client.dll:0x69b680; guess: name

    uint8_t m_Opaque08[0x30]; // +0x08..+0x38 // RULE-EXCEPTION: filler-member, opaque C_CDACGameRules prefix before m_bIsDashboard (+0x38)
    bool m_bIsDashboard;      // +0x38
    uint8_t m_Opaque39[0x8f]; // +0x39..+0xc8 // RULE-EXCEPTION: filler-member, opaque C_CDACGameRules fields before m_nGameState (+0xc8)
    int m_nGameState;         // +0xc8 EGameState (client.dll:0x69b492)
    uint8_t m_OpaqueCc[0x2c]; // +0xcc..+0xf8 // RULE-EXCEPTION: filler-member, opaque C_CDACGameRules fields before m_nRoundNumber (+0xf8)
    int m_nRoundNumber;       // +0xf8 str "round_number" (client.dll:0x69b591)
    uint8_t m_OpaqueFc[4];    // +0xfc // RULE-EXCEPTION: filler-member, opaque C_CDACGameRules field before m_bIsTutorial (+0x100)
    bool m_bIsTutorial;       // +0x100

    void OnServerInfoKeyValues(CDacServerInfoKVMsg* const* ppMsg); // src: client.dll:0x69b350
    bool IsDamageFlag(uint32_t nBits);                             // src: client.dll:0x893e00
};
static_assert(offsetof(C_CDACGameRules, m_bIsDashboard) == 0x38, "C_CDACGameRules::m_bIsDashboard");
static_assert(offsetof(C_CDACGameRules, m_bIsTutorial) == 0x100, "C_CDACGameRules::m_bIsTutorial");
