// src: FUN_168d50 (client.dll @ 0x168d50, 96 B chain)
// Notify the manager with helper(arr[index]) when the index is in bounds;
// out-of-range high resets the index to -1. Caching the element local gives
// the shipped allocation (this=rax, index=rcx, mgr=rbx, vtable=rdi).
#include <stdint.h>
#include <stddef.h>
#define SLOT(n) virtual void Unk_##n();
class IManager {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39)
    SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46) SLOT(47) SLOT(48) SLOT(49)
    virtual void Notify(void* p);   // +0x190
};
extern IManager* g_pManager;   // rva 0x1121670
extern void* Helper_1491e0(void* e);   // rva 0x1491e0
class CUnk_168d50 {
public:
    uint64_t unk000;   // +0x000
    uint64_t unk008;   // +0x008
    uint64_t unk010;   // +0x010
    uint64_t unk018;   // +0x018
    int m_count;   // +0x20
    void** m_arr;   // +0x28
    uint64_t unk030;   // +0x030
    uint64_t unk038;   // +0x038
    int m_index;   // +0x40
    bool Method();
};
static_assert(offsetof(CUnk_168d50, m_count) == 0x20, "count");
static_assert(offsetof(CUnk_168d50, m_arr) == 0x28, "arr");
static_assert(offsetof(CUnk_168d50, m_index) == 0x40, "index");
bool CUnk_168d50::Method() {
    int idx = m_index;
    if (idx >= m_count) {
        m_index = -1;
        return true;
    }
    if (idx >= 0) {
        void* elem = m_arr[idx];
        IManager* mgr = g_pManager;
        mgr->Notify(Helper_1491e0(elem));
    }
    return true;
}
