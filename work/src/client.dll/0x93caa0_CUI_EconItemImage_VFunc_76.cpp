// src: FUN_93caa0; RTTI CUI_EconItemImage vtable slot 76
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUI_EconItemImage;
class CUI_EconItemImage {
public:
    unsigned long long unk0;  // layout unknown
    unsigned long long unk8;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
    unsigned long long unk90;
    unsigned long long unk98;
    unsigned long long unka0;
    unsigned long long unka8;
    unsigned long long unkb0;
    unsigned long long unkb8;
    unsigned long long unkc0;
    unsigned long long unkc8;
    unsigned long long unkd0;
    unsigned long long unkd8;
    char unk_E0;  // +0xE0; name unknown
    unsigned char unke1;  // layout unknown
    unsigned short unke2;
    unsigned int unke4;
    unsigned long long unke8;
    unsigned char unk_F0;  // +0xF0; name unknown
    void VFunc_76(void* arg1, void* arg2, void* arg3);
};
static_assert(offsetof(CUI_EconItemImage, unk_E0) == 0xE0, "CUI_EconItemImage::unk_E0 offset");
static_assert(offsetof(CUI_EconItemImage, unk_F0) == 0xF0, "CUI_EconItemImage::unk_F0 offset");
static_assert(offsetof(CUI_EconItemImage, unk_E0) == 0xE0, "CUI_EconItemImage::unk_E0 offset");
static_assert(offsetof(CUI_EconItemImage, unk_F0) == 0xF0, "CUI_EconItemImage::unk_F0 offset");
extern void FUN_b07a50(void*, void*, void*, void*);
extern void FUN_93c490(void*, void*, int);
void CUI_EconItemImage::VFunc_76(void* arg1, void* arg2, void* arg3) {
    FUN_b07a50(this, arg1, arg2, arg3);
    FUN_93c490(arg1, &this->unk_E0, this->unk_F0);
}
