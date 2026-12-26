#pragma once
// Response-rules value types (public Source SDK game/shared/response_types.h, Alien Swarm form).
// src: schema ResponseFollowup (sizeof 0x31, alignment 1), ResponseParams (0x20), CRR_Response (0x1f0) in
//      work/schemas/{client,server}.dll.json; schema class ops client.dll:0x7619e0 / server.dll:0x782f80
//      (ResponseParams: the SDK constructor verbatim, eight float16 assignments).
#include <stddef.h>
#include <stdint.h>

#include "compressed_vector.h"
#include "tier1/utlvector.h"

#pragma pack(push, 1)
struct ResponseFollowup {
    const char* followup_concept;        // +0x00 schema
    const char* followup_contexts;       // +0x08 schema
    float followup_delay;                // +0x10 schema
    const char* followup_target;         // +0x14 schema
    const char* followup_entityiotarget; // +0x1c schema
    const char* followup_entityioinput;  // +0x24 schema
    float followup_entityiodelay;        // +0x2c schema
    bool bFired;                         // +0x30 schema
};
#pragma pack(pop)
static_assert(sizeof(ResponseFollowup) == 0x31, "ResponseFollowup size");

struct interval_t;

// guess: the four members before `odds` are not in the schema; names and order from the SDK struct (delay,
// respeakdelay, weapondelay, predelay), positions from the constructor in the class ops (+0x0..+0xe).
struct responseparams_interval_t {
    float16_with_assign start;
    float16_with_assign range;

    interval_t& ToInterval(interval_t& dest) const; // src: client.dll:0xbf4800
};

struct ResponseParams {
    // The constructor is expanded at every construction site of both modules whatever the caller; with plain `inline` the
    // class ops call it.
    // noinline: forceinline, expanded in ops 2 and 4 of the class ops client.dll:0x7619e0 / server.dll:0x782f80 and in 0xbf42b0
    __forceinline ResponseParams() {
        flags = 0;
        odds = 100;
        delay.start = 0;
        delay.range = 0;
        respeakdelay.start = 0;
        respeakdelay.range = 0;
        weapondelay.start = 0;
        weapondelay.range = 0;
        soundlevel = 0;
        predelay.start = 0;
        predelay.range = 0;
        m_pFollowup = nullptr;
    }

    // `flags` values. src: public Source SDK responserules/response_types.h
    enum {
        RG_DELAYAFTERSPEAK = 1 << 0,
        RG_SPEAKONCE = 1 << 1,
        RG_ODDS = 1 << 2,
        RG_RESPEAKDELAY = 1 << 3,
    };

    responseparams_interval_t delay;        // +0x00
    responseparams_interval_t respeakdelay; // +0x04
    responseparams_interval_t weapondelay;  // +0x08
    responseparams_interval_t predelay;     // +0x0c
    int16_t odds;                           // +0x10 schema
    int16_t flags;                          // +0x12 schema
    uint8_t soundlevel;                     // +0x14 schema
    ResponseFollowup* m_pFollowup;          // +0x18 schema
};
static_assert(offsetof(ResponseParams, odds) == 0x10, "ResponseParams::odds offset");
static_assert(sizeof(ResponseParams) == 0x20, "ResponseParams size");

// src: public Source SDK responserules/response_types.h (random interval as float, as the sound parameters use it)
struct interval_t {
    float start;
    float range;
};

// src: public Source SDK responserules/response_types.h; stored by the caller 0x6cad40 of the filter interface.
enum ResponseType_t {
    RESPONSE_NONE = 0,
};

// src: schema CRR_Response (sizeof 0x1f0, members listed there except the one at +0x148)
// Handle of the script VM (g_pVScriptVM, client.dll:0x1131f98) that releases its script (slot 14). ~CRR_Response (0xbf4420) releases it
// after both vectors, so it is a member with a destructor of its own. guess: names; not in the schema.
class CResponseScriptHandle {
public:
    ~CResponseScriptHandle() { Release(); }
    inline void Release();
    inline void Set(void* hNewScript); // a new reference from slot 16 (0xbf461c)

    void* m_hScript;
};

class CRR_Response {
public:
    CRR_Response();  // src: client.dll:0xbf42b0
    ~CRR_Response(); // src: client.dll:0xbf4420

    CRR_Response& operator=(const CRR_Response& from); // src: client.dll:0xbf4570
    void CopyFrom(const CRR_Response& from);           // src: client.dll:0xbf4590; guess: name
    void GetResponse(char* pszBuf, size_t nBufSize) const; // src: client.dll:0xbf4790
    float GetRespeakDelay() const;                         // src: client.dll:0xbf47b0
    bool GetSpeakOnce() const;                             // src: client.dll:0xbf47f0

    const char* GetResponsePtr() const { return m_szResponseName; }

    uint8_t m_Type;              // +0x000 schema
    char m_szResponseName[192];  // +0x001 schema
    char m_szMatchingRule[128];  // +0x0c1 schema
    CResponseScriptHandle m_hScript; // +0x148 not in the schema; guess: name
    ResponseParams m_Params;     // +0x150 schema
    float m_fMatchScore;         // +0x170 schema
    char* m_szSpeakerContext;    // +0x178 schema
    char* m_szWorldContext;      // +0x180 schema
    ResponseFollowup m_Followup; // +0x188 schema
    CUtlVector<char*> m_pchCriteriaNames;  // +0x1c0 schema; guess: element type
    CUtlVector<char*> m_pchCriteriaValues; // +0x1d8 schema; guess: element type
};
static_assert(offsetof(CRR_Response, m_hScript) == 0x148, "CRR_Response::m_hScript offset");
static_assert(offsetof(CRR_Response, m_Params) == 0x150, "CRR_Response::m_Params offset");
static_assert(offsetof(CRR_Response, m_pchCriteriaNames) == 0x1c0, "CRR_Response::m_pchCriteriaNames offset");
static_assert(sizeof(CRR_Response) == 0x1f0, "CRR_Response size");
