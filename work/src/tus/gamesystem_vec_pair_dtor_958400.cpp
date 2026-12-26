// src: RTTI (.?AVIGameSystem@@ in server.dll & client.dll);
//      server.dll:0x958400 / client.dll:0x899ce0 (211 B x2 = 422 B).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class CGameSystemBase958400 {
public:
    uint64_t m_nField00;
};

class CGameSystemVecPair958400 : public CGameSystemBase958400 {
public:
    CGameSystemVecPair958400() {}
    ~CGameSystemVecPair958400();

    IGameSystem m_Base;              // +0x08..+0x10
    uint64_t m_aFields10[2];         // +0x10..+0x20
    CUtlVectorKV3<uint64_t> m_Vec20; // +0x20..+0x38
    CUtlVectorKV3<uint64_t> m_Vec38; // +0x38..+0x50
};
static_assert(offsetof(CGameSystemVecPair958400, m_Base) == 0x08, "m_Base");
static_assert(offsetof(CGameSystemVecPair958400, m_Vec20) == 0x20, "m_Vec20");
static_assert(offsetof(CGameSystemVecPair958400, m_Vec38) == 0x38, "m_Vec38");

CGameSystemVecPair958400::~CGameSystemVecPair958400() {}
