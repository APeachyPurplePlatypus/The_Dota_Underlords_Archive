// src: server.dll Entity Constructors Wave 19 (3 canonical 14.29.30148 funcs = 1,252 B):
//      0x848b70 CGameUI::CGameUI (429 B)
//      0x43e010 CInfoData::CInfoData (416 B)
//      0x87b6c0 CLogicNPCCounter::CLogicNPCCounter (407 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/entity_io.h"

struct CUtlSymbolLargeInit19 {
    const char* m_pString;
    CUtlSymbolLargeInit19() : m_pString(nullptr) {}
};

struct CHandleInit19 {
    int32_t m_Index;
    CHandleInit19() : m_Index(-1) {}
};

class CBaseEntity {
public:
    CBaseEntity(); // src: server.dll:0x7cfa00
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CBaseEntity() {}                                 // slot 1

    uint64_t m_aBaseFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity size");

class CServerOnlyEntity : public CBaseEntity {};

// ============================================================================
// 1. server.dll:0x848b70 (429 B) — CGameUI::CGameUI()
// ============================================================================
class CGameUI : public CBaseEntity {
public:
    int32_t m_nFieldFlags;                        // +0x440
    CHandleInit19 m_hPlayer;                      // +0x444
    CEntityIOOutput m_OnPlayerOn;                 // +0x448
    CEntityIOOutput m_OnPlayerOff;                // +0x470
    CEntityIOOutput m_OnPressedMoveLeft;          // +0x498
    CEntityIOOutput m_OnPressedMoveRight;         // +0x4c0
    CEntityIOOutput m_OnPressedForward;           // +0x4e8
    CEntityIOOutput m_OnPressedBack;              // +0x510
    CEntityIOOutput m_OnPressedAttack;            // +0x538
    CEntityIOOutput m_OnPressedAttack2;           // +0x560
    CEntityIOOutput m_OnUnpressedMoveLeft;        // +0x588
    CEntityIOOutput m_OnUnpressedMoveRight;       // +0x5b0
    CEntityIOOutput m_OnUnpressedForward;         // +0x5d8
    CEntityIOOutput m_OnUnpressedBack;            // +0x600
    CEntityIOOutput m_OnUnpressedAttack;          // +0x628
    CEntityIOOutput m_OnUnpressedAttack2;         // +0x650
    CEntityOutputTemplate<float> m_XAxis;         // +0x678
    CEntityOutputTemplate<float> m_YAxis;         // +0x6a0
    CEntityOutputTemplate<float> m_AttackAxis;    // +0x6c8
    CEntityOutputTemplate<float> m_AttackAxis2;   // +0x6f0
    uint64_t m_ullLastButtons;                    // +0x718
    CHandleInit19 m_hActivator;                   // +0x720

    CGameUI();
};

CGameUI::CGameUI() {}

// ============================================================================
// 2. server.dll:0x43e010 (416 B) — CInfoData::CInfoData()
// ============================================================================
struct InfoDataTableRaw19 {
    const char* m_aKeys[8];  // +0x00..+0x3f
    uint64_t m_aValues[8];   // +0x40..+0x7f
    uint64_t m_nCount;       // +0x80
    uint64_t m_pExtra;       // +0x88

    InfoDataTableRaw19() {
        memset(m_aKeys, 0, sizeof(m_aKeys));
        m_nCount = 0;
        m_pExtra = 0;
    }
};
static_assert(sizeof(InfoDataTableRaw19) == 0x90, "InfoDataTableRaw19 size");

struct InfoDataTableSym8_19 {
    const char* m_aKeys[8];              // +0x00..+0x3f
    CUtlSymbolLargeInit19 m_aValues[8];  // +0x40..+0x7f
    uint64_t m_nCount;                   // +0x80
    uint64_t m_pExtra;                   // +0x88

    InfoDataTableSym8_19() {
        memset(m_aKeys, 0, sizeof(m_aKeys));
        m_nCount = 0;
        m_pExtra = 0;
    }
};
static_assert(sizeof(InfoDataTableSym8_19) == 0x90, "InfoDataTableSym8_19 size");

struct InfoDataTableVec19 {
    const char* m_aKeys[8];   // +0x00..+0x3f
    uint64_t m_aValues[24];   // +0x40..+0xff
    uint64_t m_nCount;        // +0x100
    uint64_t m_pExtra;        // +0x108

    InfoDataTableVec19() {
        memset(m_aKeys, 0, sizeof(m_aKeys));
        m_nCount = 0;
        m_pExtra = 0;
    }
};
static_assert(sizeof(InfoDataTableVec19) == 0x110, "InfoDataTableVec19 size");

struct InfoDataTableSym16_19 {
    const char* m_aKeys[8];              // +0x00..+0x3f
    CUtlSymbolLargeInit19 m_aValues[16]; // +0x40..+0xbf
    uint64_t m_nCount;                   // +0xc0
    uint64_t m_pExtra;                   // +0xc8

    InfoDataTableSym16_19() {
        memset(m_aKeys, 0, sizeof(m_aKeys));
        m_nCount = 0;
        m_pExtra = 0;
    }
};
static_assert(sizeof(InfoDataTableSym16_19) == 0xd0, "InfoDataTableSym16_19 size");

class CInfoData : public CServerOnlyEntity {
public:
    InfoDataTableRaw19 m_IntData;      // +0x440..+0x4cf
    InfoDataTableRaw19 m_FloatData;    // +0x4d0..+0x55f
    InfoDataTableSym8_19 m_StringData; // +0x560..+0x5ef
    InfoDataTableVec19 m_VecData;      // +0x5f0..+0x6ff
    InfoDataTableSym16_19 m_ResData;   // +0x700..+0x7cf

    CInfoData();
};

CInfoData::CInfoData() {}

// ============================================================================
// 3. server.dll:0x87b6c0 (407 B) — CLogicNPCCounter::CLogicNPCCounter()
// ============================================================================
class CLogicNPCCounter : public CBaseEntity {
public:
    CEntityIOOutput m_OnMinCountAll;                  // +0x440
    CEntityIOOutput m_OnMaxCountAll;                  // +0x468
    CEntityOutputTemplate<float> m_OnFactorAll;       // +0x490
    CEntityOutputTemplate<float> m_OnMinPlayerDistAll;// +0x4b8

    CEntityIOOutput m_OnMinCount_1;                   // +0x4e0
    CEntityIOOutput m_OnMaxCount_1;                   // +0x508
    CEntityOutputTemplate<float> m_OnFactor_1;        // +0x530
    CEntityOutputTemplate<float> m_OnMinPlayerDist_1; // +0x558

    CEntityIOOutput m_OnMinCount_2;                   // +0x580
    CEntityIOOutput m_OnMaxCount_2;                   // +0x5a8
    CEntityOutputTemplate<float> m_OnFactor_2;        // +0x5d0
    CEntityOutputTemplate<float> m_OnMinPlayerDist_2; // +0x5f8

    CEntityIOOutput m_OnMinCount_3;                   // +0x620
    CEntityIOOutput m_OnMaxCount_3;                   // +0x648
    CEntityOutputTemplate<float> m_OnFactor_3;        // +0x670
    CEntityOutputTemplate<float> m_OnMinPlayerDist_3; // +0x698

    CHandleInit19 m_hSource;                          // +0x6c0
    CUtlSymbolLargeInit19 m_iszSourceEntityName;      // +0x6c8
    uint64_t m_aGroup1Cfg[4];                         // +0x6d0..+0x6ef
    CUtlSymbolLargeInit19 m_iszNPCClassname_1;        // +0x6f0
    uint64_t m_aGroup2Cfg[4];                         // +0x6f8..+0x717
    CUtlSymbolLargeInit19 m_iszNPCClassname_2;        // +0x718
    uint64_t m_aGroup3Cfg[4];                         // +0x720..+0x73f
    CUtlSymbolLargeInit19 m_iszNPCClassname_3;        // +0x740

    CLogicNPCCounter();
};

CLogicNPCCounter::CLogicNPCCounter()
{
    m_hSource.m_Index = -1;
}
