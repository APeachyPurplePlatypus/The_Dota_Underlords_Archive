#pragma once
// src: RTTI (.?AVCDACClientCore@@ in client.dll:0x64e0a0)
// Canonical Source 2 CDACClientCore header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

class IDacCoreMatchSession {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38();
    virtual bool IsConditionA(); // slot 39 (+0x138)
    virtual void v40();
    virtual bool IsConditionB(); // slot 41 (+0x148)
};

class IDacCoreClientProvider {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04();
    virtual IDacCoreMatchSession* GetSession(); // slot 5 (+0x28)
};

class IDacCoreGlobalOverlay {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual bool IsConditionC(); // slot 7 (+0x38)
};

struct CDacCoreIntConVar {
    uint8_t m_Opaque00[0x58]; // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque ConVar prefix before m_nValue (+0x58)
    int32_t m_nValue;         // +0x58
};
static_assert(offsetof(CDacCoreIntConVar, m_nValue) == 0x58, "CDacCoreIntConVar::m_nValue");

extern int32_t g_nDacCoreMode;                         // src: client.dll:0x10aed58
extern IDacCoreClientProvider* g_pDacCoreAltClient;    // src: client.dll:0x10aed98
extern IDacCoreClientProvider* g_pDacCoreMainClient;   // src: client.dll:0x10aed90
extern CDacCoreIntConVar* g_pDacCoreCVarA;             // src: client.dll:0x1159038
extern CDacCoreIntConVar* g_pDacCoreCVarB;             // src: client.dll:0x11590c8
extern CDacCoreIntConVar* g_pDacCoreCVarC;             // src: client.dll:0x1159158
extern IDacCoreGlobalOverlay* g_pDacCoreOverlay;       // src: client.dll:0x1158c48
extern bool g_bDacCoreStatusFlag;                      // src: client.dll:0x1158ebe

class CDACClientCore {
public:
    void Init();             // src: client.dll:0x64dae0
    void UpdateStatusFlag(); // src: client.dll:0x64e0a0
    // guess: names
    void ReleaseRenderTarget(); // src: client.dll:0x64dd70 (slot 2)
    void InitDefaultCursor();   // src: guess - client.dll:0x64dda0 (initializes event schema selections and default cursor)
    void Shutdown();            // src: client.dll:0x64e180 (slot 21)
    void UpdateScreenAnchors(); // src: client.dll:0x64df00 (slot 20 of the vtable 0xe2e750); guess: name

    void* m_pVtable;       // +0x00
    void* m_pUnk08;        // +0x08 guess: type (not read by the functions here)
    void* m_pUnk10;        // +0x10 guess: type
    void* m_pUnk18;        // +0x18 guess: type
    void* m_pRenderTarget; // +0x20 guess: name (released by slot 2)
};
