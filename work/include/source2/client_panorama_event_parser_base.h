#pragma once
// src: RTTI (.?AVCPanel2D@panorama@@, .?AVIUIPanel@panorama@@, .?AVIUIEvent@panorama@@ in client.dll)
//      client.dll:0x092050..0x0c7a90 (Panorama zero-argument XML action event string parsers)
// Shared inline helper for Panorama UI zero-argument event string parsers
// (reads panorama_panel2d.h read-only).

#include "panorama_panel2d.h"

static inline bool ParsePanoramaEventCloseParen(const char*& pszCur) {
    while (*pszCur && *pszCur != ')') {
        switch (*pszCur) {
        case '\t':
        case '\n':
        case '\v':
        case '\f':
        case '\r':
        case ' ':
            ++pszCur;
            break;
        default:
            return false;
        }
    }
    if (*pszCur == ')') {
        ++pszCur;
    }
    return true;
}
