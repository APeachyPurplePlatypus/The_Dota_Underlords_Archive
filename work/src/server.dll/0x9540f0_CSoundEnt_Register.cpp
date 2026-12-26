// src: FUN_9540f0 RTTI CSoundEnt
class CSoundEnt;
void FUN_7d8a60(void*); void FUN_b2b7e0(void*, void*);
class CSoundEnt { public: void F(); };
CSoundEnt* g_p; void* g_list;
void CSoundEnt::F() { FUN_7d8a60(this); if (g_p) FUN_b2b7e0(g_list, g_p); g_p = this; }
