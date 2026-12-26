// Atexit destructors of global strong resource handles of server.dll that no code of the module reads or writes: the only
// reference to each object is its own destructor (rip-relative scan of .text plus pointer scan of the data sections).
// Each global is one CStrongHandle<T> (source2/resource_strong_handle.h); the compiler emits a 128-byte
// `dynamic atexit destructor` per global in .text$yd. The unit named above a group is the one whose dynamic initialisers
// surround the atexit registration stubs. Names and the resource type tag are guesses (the tag does not change the code).
// Recipe: game area, 14.29.30148 valve /Ob3 /fp:fast. /d2OptimizeMagicStatics- is omitted (optional_omit_flags): .text$yd lies
// outside the game link_domains and these bodies hold no local static guard.
#include "../../include/source2/resource_strong_handle.h"

// guess: owned by the CEnvCombinedLightProbeVolume unit
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedEnvCombinedLightProbeVolumeResource; // src: server.dll:0x12773e8, destructor server.dll 0xc3cc40 (name guess)

// guess: owned by the weapon_showproficiency / sk_crowbar_lead_time unit
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedCombatWeaponResource1; // src: server.dll:0x127c028, destructor server.dll 0xc41c20 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedCombatWeaponResource2; // src: server.dll:0x127c0b8, destructor server.dll 0xc41ca0 (name guess)
