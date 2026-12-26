// src: FUN_87e0e0; RTTI CPrecacheRegister vtable slot 3
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CPrecacheRegister {
public:
    void VFunc_3(void* arg1, void* arg2, void* arg3);
};

extern char g_unk_ae8d2a8;
extern char g_unk_ae8d270;
extern "C" __declspec(dllimport) void COM_TimestampedLog(void* pFormat, ...);
void CPrecacheRegister::VFunc_3(void* arg1, void* arg2, void* arg3) {
    COM_TimestampedLog(&g_unk_ae8d2a8, arg1, arg2, arg3);
    COM_TimestampedLog(&g_unk_ae8d270);
}
