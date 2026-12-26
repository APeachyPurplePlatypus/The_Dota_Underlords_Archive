#pragma once
// src: disasm server.dll:0x3ac580 / client.dll:0x261480 (276 B, 3 ch x2, PrecacheModelResource);
//      reads frozen source2/tier1/utlmemory.h read-only.
// Canonical Source 2 shared model precache helper header.

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlmemory.h"

extern "C" {
__declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
__declspec(dllimport) const char* V_GetFileExtension(const char* path);
__declspec(dllimport) void _V_SetExtension(char* path, const char* extension, int pathBufferSize);
}

class IModelResourcePrecacher {
public:
    virtual void Slot0() = 0;
    virtual void PrecacheResource(const char* pszPath, void* pCallback) = 0; // slot 1 (+0x08)
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual bool IsSkippingPrecache() = 0;                                   // slot 5 (+0x28)
};

extern int LOG_ENGINE_HELPER;                    // src: server.dll:0x127ebec
extern void ModelResourcePrecacheCallback();     // src: server.dll:0x3abdf0

void PrecacheModelResource(const char* pszModelName, IModelResourcePrecacher* pPrecacher);
