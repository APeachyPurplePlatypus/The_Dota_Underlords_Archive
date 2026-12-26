#pragma once
// For linked groups of server.dll. In a link of several objects only one may include this file; the others use the `extern` of server_entities.h.
// The definition of gpGlobals, once for the repository.
// src: server.dll:0x125e630, in the zero-initialised part of .data (the initialised part ends at 0x124e400). The only writer in the
//      module is 0x84a040; no `lea` and no pointer in the data takes its address. Public Source SDK game/server/gameinterface.cpp.
// Effect in a link: the linker sees that stores through other pointers cannot change it and reads it before them.
#include "source2/server_entities.h"

CGlobalVarsBase* gpGlobals = nullptr;
