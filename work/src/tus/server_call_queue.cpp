// server.dll:0x79b40, client.dll:0x51390 (308 B; it uses the same CTSQueue string): the call queue of the module is constructed
// src: str "CTSQueue<class CFunctor *,0>::CTSQueue"; the object at 0x1288af0 is drained by the exit function 0xc44540
#include "source2/tier0_memalloc.h" // the global operator new of the game modules
#include "source2/tier1/callqueue.h"

CCallQueue g_ServerCallQueue; // src: server.dll:0x1288af0 guess: name
