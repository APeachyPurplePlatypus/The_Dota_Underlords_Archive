// The atexit destructors of three global arrays of strong handles, client.dll. They match as a link-time object; the plain object
// tests g_pResourceHandleUtils in memory (163 of 166 B).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/resource_strong_handle.h"

struct InfoForResourceTypeCTextureBase;
struct InfoForResourceTypeUnknown; // the resource type of the two arrays below is not known: nothing in the module names them

CStrongHandle<InfoForResourceTypeCTextureBase> g_hStatusEffectTextures[49]; // src: client.dll:0x115e710, filled by the precache list 0x6bd260 (guess: name)
CStrongHandle<InfoForResourceTypeUnknown> g_aStrongHandles_11793d8[4];      // src: client.dll:0x11793d8
CStrongHandle<InfoForResourceTypeUnknown> g_aStrongHandles_115ef98[3];      // src: client.dll:0x115ef98
