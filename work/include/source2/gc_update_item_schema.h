#pragma once
// src: RTTI (.?AVCGCUpdateItemSchema@@, .?AV?$CCallResult@VCGCUpdateItemSchema@@UHTTPRequestCompleted_t@@@@ in server.dll & client.dll);
//      imp:steam_api64.dll!SteamAPI_UnregisterCallResult; disasm server.dll:0x9c19e0 & client.dll:0x919c90 (116 B x2 = 232 B).
// Canonical Source 2 CGCUpdateItemSchema header.

#include <stddef.h>
#include <stdint.h>

#include "gcsdk_job.h"
#include "steam_callback.h"
#include "steam_http.h"

// The job: CGCClientJob base, then the URL buffer and request state (offsets and initial values from the inlined constructor
// server.dll:0x9c1a60 / client.dll:0x919d10).
class CGCUpdateItemSchema : public CGCClientJob {
public:
    explicit CGCUpdateItemSchema(CGCClient* pGCClient) : CGCClientJob(pGCClient) {
        m_szURL[0] = '\0';
        m_unSchemaVersion = 0;
        m_bHTTPCompleted = false;
    }
    ~CGCUpdateItemSchema() override = default; // src: server.dll:0x9c19e0, client.dll:0x919c90

    void OnHTTPCompleted(HTTPRequestCompleted_t* arg, bool bFailed); // server.dll:0x9c17f0, public TF2 name
    static CJob* CreateJob(CGCClient* pGCClient); // server.dll:0x9c1a60 (218 B)
    static const JobType_t s_JobType; // server.dll:0xf96d98: { "CGCUpdateItemSchema", 1049, 27, CreateJob }; declared only, as the g_JobType_* records

    char m_szURL[0x200];      // +0x140 guess: name (the job downloads the item schema over HTTP)
    uint32_t m_unSchemaVersion; // +0x340 guess: name (the version the GC announced, server.dll:0x9c15be)
    bool m_bHTTPCompleted;    // +0x344 guess: name (the job yields until it is set, server.dll:0x9c1753)
    CCallResult<CGCUpdateItemSchema, HTTPRequestCompleted_t> m_CallResult; // +0x348..+0x370
};
static_assert(offsetof(CGCUpdateItemSchema, m_szURL) == 0x140, "CGCUpdateItemSchema::m_szURL offset");
static_assert(offsetof(CGCUpdateItemSchema, m_unSchemaVersion) == 0x340, "CGCUpdateItemSchema::m_unSchemaVersion offset");
static_assert(offsetof(CGCUpdateItemSchema, m_CallResult) == 0x348, "CGCUpdateItemSchema::m_CallResult offset");
static_assert(sizeof(CGCUpdateItemSchema::m_CallResult) == 0x28, "CCallResult size");
static_assert(sizeof(CGCUpdateItemSchema) == 0x370, "CGCUpdateItemSchema size");
