// src: RTTI CDACClientCore (FUN_64e180)
struct R; struct T;
T* Fb(); void Fa(T*); void Fc(); void Fd();
extern bool g_b0, g_b1;
#include "source2/client_dac_client_core.h"
void CDACClientCore::Shutdown() { Fa(Fb()); if (g_b1 && g_b0) { Fc(); g_b1 = false; } Fd(); }
