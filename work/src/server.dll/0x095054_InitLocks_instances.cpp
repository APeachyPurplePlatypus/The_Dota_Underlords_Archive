// server.dll: file-scope std::_Init_locks objects (the standard library locale lock initializer, one per translation unit that includes <xlocale>):
// the dynamic initializer constructs the object and registers its destructor with atexit.
// src: RTTI/std ?0_Init_locks@std@@QEAA@XZ (xlocale)
#include <xlocale>

static std::_Init_locks g_InitLocks_95054;
static std::_Init_locks g_InitLocks_950d4;
static std::_Init_locks g_InitLocks_95100;
