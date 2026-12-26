#pragma once
// src: disasm server.dll:0xb05870 / client.dll:0xa39ea0 (71 B x2, playback_time / shifted_time);
//      standalone header (0 frozen dependencies).
// Canonical Source 2 shared choreography time property lookup header.

#include <stdint.h>

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

int32_t GetChoreoTimePropertyIndex(const char* pszPropertyName);
