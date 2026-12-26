// tier1 library range: out-of-line copies of public/tier1/utlvector.h template members whose owning object is not
// identified (COMDATs emitted behind tier1/memstack.cpp: server.dll 0xbf8d30.., client.dll 0xc1cca0..).
// src: public/tier1/utlvector.h (Source SDK 2013 form, shared header work/include/source2/tier1/utlvector.h)
// Recipe: tier1 area (14.29.30148 valve /Ob3 /fp:fast).

#include "../../include/source2/tier1/utlvector.h"
#include "../../include/source2/tier1/utlstring.h"

// ---- server.dll:0xbf8d30 / client.dll:0xc1cca0 (323 B, 5 chunks) ----
// ~CUtlVector< CUtlVector< CUtlString > >: outer elements are 0x18 bytes, inner elements one pointer released through
// the CUtlString destructor leaf (server.dll:0xbdd1b0), both memories purged and then destroyed.
// guess: the element types (identical code for any pair of types with these destructors).
template CUtlVector<CUtlVector<CUtlString> >::~CUtlVector();
