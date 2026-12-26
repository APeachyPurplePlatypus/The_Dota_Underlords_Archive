// src: str "C:\buildworker\dac_rel_win64\build\src\physicslib\physaggregatedata.cpp" (caller server.dll:0xbcc390);
//      template CUtlVector<T>::InsertMultipleBefore (server.dll:0xbcdc00, 326 B).
// guess: AggregatePartHash_t - 16 B sort entry evidenced by server.dll:0xbcd465..0xbcd4f0:
//   +0x00 int32_t m_nPartIndex (loop index, uninitialized by ctor),
//   +0x04 uint32_t m_nNameToken (CUtlStringToken hash from RegisterStringToken, zero-init by ctor),
//   +0x08 CUtlString m_sName (copied via CUtlString::Set 0xbdc7b0, nullptr-init by ctor).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/tier1_containers.h"

struct CUtlStringTokenField {
    CUtlStringTokenField() : m_nHashCode(0) {}
    uint32_t m_nHashCode;
};

struct CUtlStringPtr {
    CUtlStringPtr() : m_pString(nullptr) {}
    const char* m_pString;
};

struct AggregatePartHash_t {
    int32_t m_nPartIndex;             // +0x00
    CUtlStringTokenField m_NameToken; // +0x04
    CUtlStringPtr m_sName;            // +0x08
};
static_assert(sizeof(AggregatePartHash_t) == 0x10, "AggregatePartHash_t size");

template int CUtlVector<AggregatePartHash_t>::InsertMultipleBefore(int, int);
