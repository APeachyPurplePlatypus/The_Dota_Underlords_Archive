// CUtlVector<CEventDispatcher_Base::EventListenerInfo_t>::InsertMultipleBefore.
// Element types: the RTTI names of the classes whose virtual functions call each function (or a recorded caller).
#include "source2/tier1/eventdispatcher.h"

// src: server.dll:0x7818d0, client.dll:0x12e1a0: called by the recorded copy constructor of the event listener map node (server 0x773f20,
//      client 0x128e70)
template int CUtlVector<CEventDispatcher_Base::EventListenerInfo_t>::InsertMultipleBefore(int, int);
