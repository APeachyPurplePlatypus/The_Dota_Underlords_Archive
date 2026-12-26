// src: RTTI CPath, primary vtable slot 0, server.dll:0x9ec9e0.
// Keep the CPathData destructor visible for the derived destruction sequence.
#include "0x9ec990_CPath.cpp"
#include "source2/tier1/utlmemory.h"

// Instantiate the shared constructor to emit CPath's vtable and deleting destructor.
template CPath* Construct<CPath>(CPath*);
