#pragma once
// src: RTTI (.?AVCGameJobSystem@@);
//      disasm server.dll:0x7223f0 (89 B, cat=engine), client.dll:0x6e7670 (89 B, cat=engine).
// Source 2 CGameJobSystem shared header.

#include <stdint.h>

struct CGameJobScheduler {
    void RunJobs(int nLimit, uint64_t nMicroseconds);
};

extern CGameJobScheduler* GetGlobalGameJobScheduler();

class CGameJobSystem {
public:
    virtual void Tick(const float* pSeconds);
};
