#pragma once
// src: RTTI (.?AVCProtoBufPtrMsg@GCSDK@@, .?AVCProtoBufGCClientSendHandler@GCSDK@@ in server.dll & client.dll);
//      imp:vstdlib.dll!V_CompareNameWithWildcards, imp:kernel32.dll!GetLocalTime,
//          imp:kernel32.dll!GetTimeFormatA, imp:kernel32.dll!GetDateFormatA;
//      str "Warning: system time went backward by %d seconds\n", "HH:mm:ss", "MM/dd/yy";
//      verified against server.dll:0xb152f0, 0xb318c0, 0xb3be10, 0xb3be60, 0xb41cd0, 0xb4bf10, 0xbd27f0, 0xbd2da0 &
//                       client.dll:0xa5f1d0, 0xa6a4e0, 0xa6d5c0, 0xa6d610, 0xa97460, 0xa94750.
// Standalone Source 2 paired GCSDK/script-binding/rr2 helper declarations
// (reads frozen gcsdk_work_p21.h, gcsdk_util_p20.h, gcsdk_p19.h, rr2_responsedb_p16.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <time.h>

#include "source2/gcsdk_work_p21.h"
#include "source2/gcsdk_util_p20.h"
#include "source2/rr2_responsedb_p16.h"
#include "source2/entity_identity_wildcard.h"

struct GCSDKSystemTime_t {
    uint16_t wYear;
    uint16_t wMonth;
    uint16_t wDayOfWeek;
    uint16_t wDay;
    uint16_t wHour;
    uint16_t wMinute;
    uint16_t wSecond;
    uint16_t wMilliseconds;
};

extern "C" {
__declspec(dllimport) void __stdcall GetLocalTime(GCSDKSystemTime_t* lpSystemTime);
__declspec(dllimport) int __stdcall GetTimeFormatA(uint32_t Locale, uint32_t dwFlags, const GCSDKSystemTime_t* lpTime, const char* lpFormat, char* lpTimeStr, int cchTime);
__declspec(dllimport) int __stdcall GetDateFormatA(uint32_t Locale, uint32_t dwFlags, const GCSDKSystemTime_t* lpDate, const char* lpFormat, char* lpDateStr, int cchDate);
}

// ---------------------------------------------------------------------------
// 1. Entity identity wildcard matcher (derives directly from frozen CEntityIdentity read-only)
//    server.dll:0xb159c0 / client.dll:0xa6ab50 (103 B x2)
// ---------------------------------------------------------------------------
class IEntityNameLookup {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual CBaseEntity* FindEntityBySpecialName(const char* pszName, void* pArg1, void* pArg2, void* pArg3) = 0; // slot 12 (+0x60)
};

extern IEntityNameLookup* g_pEntityNameLookup; // src: server.dll:0x12538a0

// ---------------------------------------------------------------------------
// 2. Script scope bindings (server.dll:0xb3be10, 0xb3be60 / client.dll:0xa6d5c0, 0xa6d610)
// ---------------------------------------------------------------------------
class IScriptVMRegistrar {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0;
    virtual void* RegisterInstance(void* pDesc, void* pInstance) = 0; // slot 23 (+0xb8)
};

extern IScriptVMRegistrar* g_pScriptVMRegistrar; // src: server.dll:0x125e668
extern void* GetScriptSimpleBindingDesc();       // src: server.dll:0xb3b510
extern void* GetScriptNamedBindingDesc();        // src: server.dll:0xb3ba80

struct CScriptScopeBindingSimple {
    void* m_pOwner;          // +0x00
    void* m_hScriptInstance; // +0x08

    explicit CScriptScopeBindingSimple(void* pOwner); // 74 B x2
};
static_assert(sizeof(CScriptScopeBindingSimple) == 0x10, "CScriptScopeBindingSimple size");

struct CScriptScopeBindingNamed {
    const char* m_pszName;   // +0x00
    const char* m_pszScope;  // +0x08
    const char* m_pszExtra;  // +0x10
    bool m_bActive;          // +0x18
    void* m_pOwner;          // +0x20
    void* m_hScriptInstance; // +0x28

    explicit CScriptScopeBindingNamed(void* pOwner); // 91 B x2
};
static_assert(offsetof(CScriptScopeBindingNamed, m_pOwner) == 0x20, "CScriptScopeBindingNamed::m_pOwner");
static_assert(sizeof(CScriptScopeBindingNamed) == 0x30, "CScriptScopeBindingNamed size");

// ---------------------------------------------------------------------------
// 2. GCSDK::CRTime::UpdateRealTime & GCSDK::CProtoBufPtrMsg send helper
//    server.dll:0xb41cd0, 0xb4bf10 / client.dll:0xa97460, 0xa94750
// ---------------------------------------------------------------------------
namespace GCSDK {

extern uint32_t g_nRTimeCurrent;          // src: server.dll:0x1253e70
extern uint32_t g_nRTimeLastFormatted;    // src: server.dll:0x1253e88
extern char g_szRTimeCurTime[16];         // src: server.dll:0x1253e98
extern char g_szRTimeCurDate[16];         // src: server.dll:0x1253ea8
extern CGCSpewGroup g_SpewGroupSystem;    // src: server.dll:0x1118de0

class CRTimeClockOps : public CRTime {
public:
    static void UpdateRealTime(); // 198 B x2, exact-refs
};

// Derives directly from frozen CProtoBufMsgBaseTyped (gcsdk_pbso_p18.h, sizeof 0x20).
// src: RTTI (.?AVCProtoBufPtrMsg@GCSDK@@ in server.dll & client.dll)
class CProtoBufPtrMsg : public CProtoBufMsgBaseTyped {
public:
    CProtoBufPtrMsg(uint32_t eMsg, void* pMsg)
        : CProtoBufMsgBaseTyped(eMsg)
        , m_pMsg(pMsg) {}
    virtual ~CProtoBufPtrMsg() override = default;

    void* m_pMsg; // +0x20
};
static_assert(sizeof(CProtoBufPtrMsg) == 0x28, "GCSDK::CProtoBufPtrMsg size");

extern CGCClientSOHandler* g_pGCClientPtrMsg; // src: server.dll:0x1253ec0
void SendProtoBufPtrMsg(void* pMsg, uint32_t eMsg); // 100 B x2

} // namespace GCSDK

// ---------------------------------------------------------------------------
// 3. rr2::CResponseRuleBuilder (uses frozen rr2::ResponseRuleElem & IResponseAction read-only)
//    server.dll:0xbd27f0 (37 B exact-refs), 0xbd2da0 (51 B exact-refs)
// ---------------------------------------------------------------------------
namespace rr2 {

class IResponseDBRuleSink {
public:
    virtual ~IResponseDBRuleSink() = 0;
    virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0;
    virtual void AddRule(ResponseRuleElem* pRule) = 0; // slot 7 (+0x38)
};

class CResponseRuleBuilder {
public:
    void CompactRule();                              // server.dll:0xbd2820 (264 B), guess: name
    void CommitRule();                               // server.dll:0xbd27f0 (37 B, exact-refs)
    void SetResponse(IResponseAction* pNewResponse); // server.dll:0xbd2da0 (51 B, exact-refs)

    void* m_pParser;                 // +0x00
    ResponseRuleElem* m_pCurRule;    // +0x08
    IResponseDBRuleSink* m_pDB;      // +0x10
};
static_assert(offsetof(CResponseRuleBuilder, m_pCurRule) == 0x08, "CResponseRuleBuilder::m_pCurRule");
static_assert(offsetof(CResponseRuleBuilder, m_pDB) == 0x10, "CResponseRuleBuilder::m_pDB");

} // namespace rr2
