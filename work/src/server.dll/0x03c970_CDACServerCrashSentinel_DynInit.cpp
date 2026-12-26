// src: RTTI (.?AVCDACServerCrashSentinel@@ vtable server.dll:0xde7470, base .?AVCServerCrashSentinel@@ vtable 0xde7558);
//      work/protos/gen/dac_gcmessages_server.pb.h (CMsgServerCrashSentinelFile vtable 0xe9b548, LTCG-inlined ctor);
//      work/include/source2/tier1/utlstring.h (CUtlString at +0x08).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/tier1/utlstring.h"
#include "dac_gcmessages_server.pb.h"

class CServerCrashSentinel {
public:
    virtual ~CServerCrashSentinel() {}

    CUtlString m_sFilename;                  // +0x08
    CMsgServerCrashSentinelFile m_msgStatus; // +0x10
};
static_assert(offsetof(CServerCrashSentinel, m_sFilename) == 0x08, "CServerCrashSentinel::m_sFilename");
static_assert(offsetof(CServerCrashSentinel, m_msgStatus) == 0x10, "CServerCrashSentinel::m_msgStatus");

class CDACServerCrashSentinel : public CServerCrashSentinel {
public:
    virtual ~CDACServerCrashSentinel() {}
};

// server.dll:0x03c970 (155 B) — guess: variable name (global crash sentinel at server.dll:0x11eff50)
static CDACServerCrashSentinel g_DACServerCrashSentinel;
