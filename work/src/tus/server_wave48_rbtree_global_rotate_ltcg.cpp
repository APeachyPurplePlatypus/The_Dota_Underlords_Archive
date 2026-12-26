// src: public Source SDK tier1/utlrbtree.h CUtlRBTree<T, I>::{RotateLeft, RotateRight, InsertRebalance, RemoveRebalance, Unlink};
//      disasm server.dll:0x3c4d70..0x965690, 0xc392f0, 0xc41a40 & client.dll:0x2d83c0..0x5d64a0, 0xc787f0, 0xc7dce0
//      (LTCG constant-propagated global static CUtlRBTree instantiations across 6 node strides/index types).
// Canonical /GL LTCG recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include /GL.

#include <stdint.h>
#include "source2/tier1/utlrbtree.h"

namespace wave48 {

struct RBNodeDataU16_8 {
    uint64_t m_Key;
};
static_assert(sizeof(CUtlRBTree<RBNodeDataU16_8, uint16_t>::Node_t) == 16, "u16 16-byte RBTree node");

struct RBNodeDataU16_16 {
    uint64_t m_Key;
    uint64_t m_Value;
};
static_assert(sizeof(CUtlRBTree<RBNodeDataU16_16, uint16_t>::Node_t) == 24, "u16 24-byte RBTree node");

struct RBNodeDataI32_8 {
    uint64_t m_Key;
};
static_assert(sizeof(CUtlRBTree<RBNodeDataI32_8, int>::Node_t) == 24, "i32 24-byte RBTree node");

struct RBNodeDataI32_16 {
    uint64_t m_Key;
    uint64_t m_Value;
};
static_assert(sizeof(CUtlRBTree<RBNodeDataI32_16, int>::Node_t) == 32, "i32 32-byte RBTree node");

static bool LessU16_8(const RBNodeDataU16_8& a, const RBNodeDataU16_8& b) { return a.m_Key < b.m_Key; }
static bool LessU16_16(const RBNodeDataU16_16& a, const RBNodeDataU16_16& b) { return a.m_Key < b.m_Key; }
static bool LessI32_8(const RBNodeDataI32_8& a, const RBNodeDataI32_8& b) { return a.m_Key < b.m_Key; }
static bool LessI32_16(const RBNodeDataI32_16& a, const RBNodeDataI32_16& b) { return a.m_Key < b.m_Key; }

static CUtlRBTree<RBNodeDataU16_8, uint16_t> s_GlobalTreeU16_8(0, 0, LessU16_8);
static CUtlRBTree<RBNodeDataU16_16, uint16_t> s_GlobalTreeU16_16(0, 0, LessU16_16);
static CUtlRBTree<RBNodeDataI32_8, int> s_GlobalTreeI32_8(0, 0, LessI32_8);
static CUtlRBTree<RBNodeDataI32_16, int> s_GlobalTreeI32_16(0, 0, LessI32_16);

extern "C" {

void GlobalTreeU16_8_Drive(const RBNodeDataU16_8& item, uint16_t idx) {
    s_GlobalTreeU16_8.InsertIfNotFound(item);
    s_GlobalTreeU16_8.RemoveAt(idx);
}

void GlobalTreeU16_16_Drive(const RBNodeDataU16_16& item, uint16_t idx) {
    s_GlobalTreeU16_16.InsertIfNotFound(item);
    s_GlobalTreeU16_16.RemoveAt(idx);
}

void GlobalTreeI32_8_Drive(const RBNodeDataI32_8& item, int idx) {
    s_GlobalTreeI32_8.InsertIfNotFound(item);
    s_GlobalTreeI32_8.RemoveAt(idx);
}

void GlobalTreeI32_16_Drive(const RBNodeDataI32_16& item, int idx) {
    s_GlobalTreeI32_16.InsertIfNotFound(item);
    s_GlobalTreeI32_16.RemoveAt(idx);
}

} // extern "C"

} // namespace wave48
