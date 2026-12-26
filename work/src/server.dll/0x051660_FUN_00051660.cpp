// FUN_051660 (server.dll): file-scope dynamic initializer; registers a pair of
// callbacks with a global registry through FUN_00b3a510.
// src: FUN_051660
struct FUN_00b3a510_Pair { void (*pfnA)(); void (*pfnB)(); };
struct FUN_00b3a510_Registry { char data[1]; };

extern FUN_00b3a510_Registry g_registry_051660;
void FUN_00b3a510(FUN_00b3a510_Registry* pRegistry, FUN_00b3a510_Pair* pPair);

void FUN_003ad790();
void FUN_003c3a70();

void FUN_00051660()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_003ad790;
    FUN_00b3a510(&g_registry_051660, &pair);
}
