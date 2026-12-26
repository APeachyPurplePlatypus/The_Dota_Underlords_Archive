// src: RTTI CPlayerInventory (FUN_99b1e0)
#include <cstddef>
#include <cstdint>
struct Reg { char pad[0x30]; int sub; };
extern Reg* g_pReg;
void Unreg(void*, void*);
void Clear(void*, int, int);
void* Memset(void*, int, size_t);
struct M { char pad[0x40]; int n; char pad1[4]; void* arr; char pad2[0x58-0x50]; char sub58[0x80-0x58]; int m80; uint64_t q84; int m8c; int m90; char pad3[0x9a-0x94]; bool b9a; char pad4[5]; uint64_t qa0; void Reset(); };
void M::Reset() {
    if (g_pReg && b9a) Unreg((char*)g_pReg + 0x30, this);
    b9a = false;
    m80 = -1; m90 = -1; m8c = n; qa0 = 0; q84 = 0;
    Clear(sub58, 0, 0);
    Memset(arr, 0xff, (size_t)n * 4);
}
