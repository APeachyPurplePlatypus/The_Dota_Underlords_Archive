// src: RTTI (.?AVCGameJobSystem@@);
//      disasm server.dll:0x7223f0 (89 B, cat=engine), client.dll:0x6e7670 (89 B, cat=engine).
// Canonical recipe: area=engine (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/game_job_system.h"

void CGameJobSystem::Tick(const float* pSeconds) {
    uint64_t nMicroseconds = static_cast<uint64_t>(*pSeconds * 1000000.0f);
    GetGlobalGameJobScheduler()->RunJobs(1000, nMicroseconds);
}
