// src: RTTI CDAC_GM_Duos (FUN_1d8eb0)
struct O { char pad[0x364]; int f; };
struct M { char pad[0x88]; int n; O* Get(); void Dec(); };
void M::Dec() { int f = Get()->f; if (f == 0) n--; }
