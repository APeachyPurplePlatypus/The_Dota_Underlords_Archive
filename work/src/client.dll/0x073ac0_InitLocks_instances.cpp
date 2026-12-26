// client.dll: file-scope std::_Init_locks objects (the standard library locale lock initializer, one per translation unit that includes <xlocale>):
// the dynamic initializer constructs the object and registers its destructor with atexit.
// src: RTTI/std ?0_Init_locks@std@@QEAA@XZ (xlocale)
#include <xlocale>

static std::_Init_locks g_InitLocks_73ac0;
static std::_Init_locks g_InitLocks_73be0;
static std::_Init_locks g_InitLocks_73c0c;
