// CUserCmd (client.dll) vector deleting destructor: compiler-generated from the
// virtual destructor of a 0x348-byte polymorphic class (array of elements, sized delete).
// src: RTTI CUserCmd
#include <stddef.h>
#include <stdint.h>

void operator delete(void* p, size_t size);

class CUserCmd {
public:
    virtual ~CUserCmd();
    uint8_t unk08[0x340];
};
static_assert(sizeof(CUserCmd) == 0x348, "CUserCmd size");

CUserCmd::~CUserCmd() {}

// Emits the vtable (and with it the deleting destructors).
CUserCmd* g_pUserCmds = new CUserCmd[4];
