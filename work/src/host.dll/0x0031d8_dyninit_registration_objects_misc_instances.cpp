// host.dll: file-scope registration objects (name, data/callback, help, flags) built by one of a few constructors,
// then FUN_2a85b4(destructor) is registered. One static object per function; names are shipped addresses.
// src: str ""
typedef void (*PFN)();
// guess: ctor FUN_2a8180
class CRegistration_2a8180 { public: CRegistration_2a8180(); ~CRegistration_2a8180(); };
static CRegistration_2a8180 g_FUN_0031d8();
static CRegistration_2a8180 g_FUN_003210();
