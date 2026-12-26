#pragma once
// src: public Source SDK simtimer.h; server.dll:0x8f00e0 expands the test and the restart, each with the whole of CurTime().
// The bodies are kept out of server_entities.h: as a second inline user of GetCurTime there they made the compiler call it
// instead of expanding it in 0x7c8860, 0x87f820 and 0x8e4d90.
#include "source2/server_curtime.h"

#define ST_EPS 0.001

inline bool CSimpleSimTimer::Expired() const { return CurTime() - m_next > -ST_EPS; }
inline void CSimpleSimTimer::Set(float interval) { m_next = CurTime() + interval; }
