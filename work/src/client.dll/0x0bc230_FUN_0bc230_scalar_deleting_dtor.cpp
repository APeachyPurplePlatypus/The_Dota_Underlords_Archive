// FUN_0bc230 (client.dll): scalar deleting destructor of a 0x148-byte polymorphic
// class. Stores its vtable, runs the base destructor (FUN_00a89f80), and frees
// the object through the sized global delete (FUN_00acbeb0) when bit 0 of the flags is set.
// src: FUN_0bc230

#include <stddef.h>

// Sized global delete, implemented in the engine allocator (FUN_00acbeb0).
void operator delete(void* p, size_t size);

class FUN_00a89f80_Base {
public:
    virtual ~FUN_00a89f80_Base();
    void* unk08; void* unk10; void* unk18; void* unk20; void* unk28; void* unk30; void* unk38; void* unk40;
};

class FUN_0bc230_Class : public FUN_00a89f80_Base {
public:
    virtual ~FUN_0bc230_Class();
    char m_state[0x148 - sizeof(FUN_00a89f80_Base)];
};

FUN_0bc230_Class::~FUN_0bc230_Class() {}
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(FUN_00a89f80_Base) == 72, "FUN_00a89f80_Base size");
