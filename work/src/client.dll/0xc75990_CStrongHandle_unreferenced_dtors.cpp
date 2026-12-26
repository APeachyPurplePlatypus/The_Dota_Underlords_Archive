// Atexit destructors of global strong resource handles of client.dll that no code of the module reads or writes: the only
// reference to each object is its own destructor (rip-relative scan of .text plus pointer scan of the data sections).
// Each global is one CStrongHandle<T> (source2/resource_strong_handle.h); the compiler emits a 128-byte
// `dynamic atexit destructor` per global in .text$yd. The unit named above a group is the one whose dynamic initialisers
// surround the atexit registration stubs. Names and the resource type tag are guesses (the tag does not change the code).
// Recipe: game area, 14.29.30148 valve /Ob3 /fp:fast. /d2OptimizeMagicStatics- is omitted (optional_omit_flags): .text$yd lies
// outside the game link_domains and these bodies hold no local static guard.
#include "../../include/source2/resource_strong_handle.h"

// guess: owned by the C_BreakableProp unit (cl_prop_debug)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedBreakablePropResource; // src: client.dll:0x11520b8, destructor client.dll 0xc75990 (name guess)

// guess: owned by the unit of g_pWeaponSpritesPrecacheRegister
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedWeaponSpritesResource1; // src: client.dll:0x11565c8, destructor client.dll 0xc7be40 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedWeaponSpritesResource2; // src: client.dll:0x1156658, destructor client.dll 0xc7bec0 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedWeaponSpritesResource3; // src: client.dll:0x11566e8, destructor client.dll 0xc7bf40 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedWeaponSpritesResource4; // src: client.dll:0x1156778, destructor client.dll 0xc7bfc0 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedWeaponSpritesResource5; // src: client.dll:0x1156808, destructor client.dll 0xc7c040 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedWeaponSpritesResource6; // src: client.dll:0x1156898, destructor client.dll 0xc7c0c0 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedWeaponSpritesResource7; // src: client.dll:0x1156928, destructor client.dll 0xc7c140 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedWeaponSpritesResource8; // src: client.dll:0x1156c58, destructor client.dll 0xc7c1c0 (name guess)

// guess: owned by the cl_ragdoll_limit / g_ragdoll_maxcount unit
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedRagdollResource1; // src: client.dll:0x115e5e8, destructor client.dll 0xc81750 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedRagdollResource2; // src: client.dll:0x115e8a8, destructor client.dll 0xc817d0 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedRagdollResource3; // src: client.dll:0x115e938, destructor client.dll 0xc81850 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedRagdollResource4; // src: client.dll:0x115ea88, destructor client.dll 0xc818d0 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedRagdollResource5; // src: client.dll:0x115ebd8, destructor client.dll 0xc81a00 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedRagdollResource6; // src: client.dll:0x115ec68, destructor client.dll 0xc81a80 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedRagdollResource7; // src: client.dll:0x115ecf8, destructor client.dll 0xc81b00 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedRagdollResource8; // src: client.dll:0x115ed88, destructor client.dll 0xc81b80 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedRagdollResource9; // src: client.dll:0x115ee78, destructor client.dll 0xc81c00 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedRagdollResource10; // src: client.dll:0x115ef08, destructor client.dll 0xc81c80 (name guess)

// guess: owned by the fx_drawmetalspark / ManhackSparks unit
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedMetalSparkResource; // src: client.dll:0x11600f8, destructor client.dll 0xc83330 (name guess)

// guess: owned by the "MarketDataUpdated" / dev_simulate_gcdown unit
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUnreferencedMarketDataResource; // src: client.dll:0x1161088, destructor client.dll 0xc861a0 (name guess)
