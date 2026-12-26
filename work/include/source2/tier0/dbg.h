#pragma once
// src: imp:tier0.dll!AssertMsg_ConditionFailed; assert site records in .rdata (e.g. server.dll:0xc7c7f0 for the
//      assert of CCoJobMgr::CheckThreadID 0xbf1f90: pointer to a per-site word in .data, a zero qword, file name,
//      function name, expression text, the line number as TEXT ("1647"), and the dword 0x14);
//      str "Assertion Failed in function %s():\n%s".
// tier0 assert, release form of this build: the condition is tested inline; on failure the site record and the
// message go to AssertMsg_ConditionFailed, which answers whether to break into the debugger.
// guess: every type, member and macro name below except Assert / AssertMsg_ConditionFailed (the public Source 2
// tier0/dbg.h spelling is not visible in any build); the record layout is the binary's.

#include <intrin.h>
#include <stdint.h>

struct AssertSiteState_t { // guess: the per-site mutable word (.data) the record points at
    int32_t m_nState;
};

struct AssertSiteInfo_t { // 0x38 bytes of .rdata per assert site
    AssertSiteState_t* m_pState;  // +0x00
    void* m_pReserved;            // +0x08 always null in the records read so far
    const char* m_pszFile;        // +0x10
    const char* m_pszFunction;    // +0x18
    const char* m_pszExpression;  // +0x20
    const char* m_pszLine;        // +0x28 the line number as a string
    int32_t m_nFlags;             // +0x30 0x14 in the records read so far
};
static_assert(sizeof(AssertSiteInfo_t) == 0x38, "AssertSiteInfo_t size");

extern "C" __declspec(dllimport) bool AssertMsg_ConditionFailed(const AssertSiteInfo_t* pSite, const char* pMsg, ...); // src: imp:tier0.dll!AssertMsg_ConditionFailed

#define TIER0_ASSERT_STRINGIZE2(x) #x
#define TIER0_ASSERT_STRINGIZE(x) TIER0_ASSERT_STRINGIZE2(x)

// file: the build-machine path of the translation unit (the shipped string), line: the shipped line number.
#define AssertAt(_exp, _file, _line) \
    do { \
        if (!(_exp)) { \
            static AssertSiteState_t s_AssertState; \
            static const AssertSiteInfo_t s_AssertInfo = { &s_AssertState, nullptr, _file, __FUNCTION__, #_exp, TIER0_ASSERT_STRINGIZE(_line), 0x14 }; \
            if (AssertMsg_ConditionFailed(&s_AssertInfo, "Assertion Failed in function %s():\n%s", __FUNCTION__, #_exp)) { \
                __debugbreak(); \
            } \
        } \
    } while (0)

// Message form (public AssertMsg): the caller's text is the whole message (e.g. server.dll:0x326b15
// "Verify_PlayerSlotIsLinked failed." with the site record 0xde6438). guess: macro name.
#define AssertMsgAt(_exp, _msg, _file, _line) \
    do { \
        if (!(_exp)) { \
            static AssertSiteState_t s_AssertState; \
            static const AssertSiteInfo_t s_AssertInfo = { &s_AssertState, nullptr, _file, __FUNCTION__, #_exp, TIER0_ASSERT_STRINGIZE(_line), 0x14 }; \
            if (AssertMsg_ConditionFailed(&s_AssertInfo, _msg)) { \
                __debugbreak(); \
            } \
        } \
    } while (0)
