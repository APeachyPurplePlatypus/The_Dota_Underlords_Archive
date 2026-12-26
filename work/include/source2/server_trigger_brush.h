#pragma once
// src: RTTI (.?AVCTriggerBrush@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CTriggerBrush 0x6b8 [5 fields], base CBaseModelEntity 0x638);
//      str (`"func_pushable"`, `""`);
//      imp (tier0.dll!g_pMemAlloc);
//      reads server_entities.h & tier0_memalloc.h read-only.
// Standalone Source 2 server CTriggerBrush header.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "server_entities.h"
#include "tier0_memalloc.h"

class ITriggerBrushTouchReceiver {
public:
    virtual void Tr0();   virtual void Tr1();   virtual void Tr2();   virtual void Tr3();
    virtual void Tr4();   virtual void Tr5();   virtual void Tr6();   virtual void Tr7();
    virtual void Tr8();   virtual void Tr9();   virtual void Tr10();  virtual void Tr11();
    virtual void Tr12();  virtual void Tr13();  virtual void Tr14();  virtual void Tr15();
    virtual void Tr16();  virtual void Tr17();  virtual void Tr18();  virtual void Tr19();
    virtual void Tr20();  virtual void Tr21();  virtual void Tr22();  virtual void Tr23();
    virtual void Tr24();  virtual void Tr25();  virtual void Tr26();  virtual void Tr27();
    virtual void Tr28();  virtual void Tr29();  virtual void Tr30();  virtual void Tr31();
    virtual void Tr32();  virtual void Tr33();  virtual void Tr34();  virtual void Tr35();
    virtual void Tr36();  virtual void Tr37();  virtual void Tr38();  virtual void Tr39();
    virtual void Tr40();  virtual void Tr41();  virtual void Tr42();  virtual void Tr43();
    virtual void Tr44();  virtual void Tr45();  virtual void Tr46();  virtual void Tr47();
    virtual void Tr48();  virtual void Tr49();  virtual void Tr50();  virtual void Tr51();
    virtual void Tr52();  virtual void Tr53();  virtual void Tr54();  virtual void Tr55();
    virtual void Tr56();  virtual void Tr57();  virtual void Tr58();  virtual void Tr59();
    virtual void Tr60();  virtual void Tr61();  virtual void Tr62();  virtual void Tr63();
    virtual void Tr64();  virtual void Tr65();  virtual void Tr66();  virtual void Tr67();
    virtual void Tr68();  virtual void Tr69();  virtual void Tr70();  virtual void Tr71();
    virtual void Tr72();  virtual void Tr73();  virtual void Tr74();  virtual void Tr75();
    virtual void Tr76();  virtual void Tr77();  virtual void Tr78();  virtual void Tr79();
    virtual void Tr80();  virtual void Tr81();  virtual void Tr82();  virtual void Tr83();
    virtual void Tr84();  virtual void Tr85();  virtual void Tr86();  virtual void Tr87();
    virtual void Tr88();  virtual void Tr89();  virtual void Tr90();  virtual void Tr91();
    virtual void Tr92();  virtual void Tr93();  virtual void Tr94();  virtual void Tr95();
    virtual void Tr96();  virtual void Tr97();  virtual void Tr98();  virtual void Tr99();
    virtual void Tr100(); virtual void Tr101(); virtual void Tr102(); virtual void Tr103();
    virtual void Tr104(); virtual void Tr105(); virtual void Tr106(); virtual void Tr107();
    virtual void Tr108(); virtual void Tr109(); virtual void Tr110(); virtual void Tr111();
    virtual void Tr112(); virtual void Tr113(); virtual void Tr114(); virtual void Tr115();
    virtual void Tr116();
    virtual void StartTouch(CBaseEntity* pOther); // slot 117 (+0x3a8)
    virtual void Tr118();
    virtual void EndTouch(CBaseEntity* pOther);   // slot 119 (+0x3b8)
};

// ---- CTriggerBrush (schema server.dll.json: sizeof 0x6b8, 5 fields, base CBaseModelEntity 0x638) ----
class CTriggerBrush : public CBaseModelEntity {
public:
    void StartTouch(CBaseEntity* pOther); // server.dll:0x8965b0 (274 B, slot 117)
    void EndTouch(CBaseEntity* pOther);   // server.dll:0x8966d0 (274 B, slot 119)
    void Use(CBaseEntity* pActivator, CBaseEntity* pCaller, int useType, float value) override; // server.dll:0x8967f0 (368 B)

    CEntityOutput m_OnStartTouch;  // +0x638 (40 B)
    CEntityOutput m_OnEndTouch;    // +0x660 (40 B)
    CEntityOutput m_OnUse;         // +0x688 (40 B)
    int32_t m_iInputFilter;        // +0x6b0
    int32_t m_iDontMessageParent;  // +0x6b4
};
static_assert(offsetof(CTriggerBrush, m_OnStartTouch) == 0x638, "CTriggerBrush::m_OnStartTouch");
static_assert(offsetof(CTriggerBrush, m_OnEndTouch) == 0x660, "CTriggerBrush::m_OnEndTouch");
static_assert(offsetof(CTriggerBrush, m_OnUse) == 0x688, "CTriggerBrush::m_OnUse");
static_assert(offsetof(CTriggerBrush, m_iInputFilter) == 0x6b0, "CTriggerBrush::m_iInputFilter");
static_assert(offsetof(CTriggerBrush, m_iDontMessageParent) == 0x6b4, "CTriggerBrush::m_iDontMessageParent");
static_assert(sizeof(CTriggerBrush) == 0x6b8, "CTriggerBrush size");
