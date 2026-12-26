// src: FUN_b47a50; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CUnkOwnerb47a50;
class CUnkOwnerb47a50 {
public:
    unsigned long long unk0;  // layout gap; not in schema
    unsigned long long unk8;
    char m_sub_10;
    unsigned char ConditionalCall_FUN_b3a290_Then_FUN_b3a190(void* arg1, void* arg2, void* arg3);
};
extern unsigned char FUN_b3a290(void*, void*, int, void*);
extern unsigned char FUN_b3a190(void*, void*, int);
unsigned char CUnkOwnerb47a50::ConditionalCall_FUN_b3a290_Then_FUN_b3a190(void* arg1, void* arg2, void* arg3) {
    unsigned char rv0 = FUN_b3a290(&this->m_sub_10, arg2, 0, arg3);
    if (rv0 == 0) {
        return FUN_b3a190(&this->m_sub_10, arg2, 0);
    }
    return 1;
}
