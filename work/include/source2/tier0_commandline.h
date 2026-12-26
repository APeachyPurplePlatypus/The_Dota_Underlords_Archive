#pragma once
// src: imp:tier0.dll!CommandLine; RTTI ICommandLine (client.dll:0x699500, 0x8904e0, 0x936850)
// Canonical Source 2 tier0 ICommandLine interface header.

#include <stdint.h>

class ICommandLine {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual const char* CheckParm(const char* pszName, const char** ppszValue = nullptr); // slot 3 (+0x18)
    virtual bool HasParm(const char* pszParm);                                             // slot 4 (+0x20)
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual int32_t FindParm(const char* pszParm, const char** ppszValue = nullptr);      // slot 8 (+0x40)
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual int32_t ParmValue(const char* pszName, int32_t nDefault);                     // slot 12 (+0x60)
};

extern "C" __declspec(dllimport) ICommandLine* CommandLine();
