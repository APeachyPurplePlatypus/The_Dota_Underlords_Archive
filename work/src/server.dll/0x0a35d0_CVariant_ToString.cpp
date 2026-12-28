// src: server.dll:0xa35d0 / client.dll:0x8ec10 (entity I/O value to text; str "%d" "%u" "%g" "%s" "%c" "(null)" "%g %g"
//      "%g %g %g" "%g %g %g %g" "%d %d %d %d" "%lld" "%llu" "No conversion from %s to string at the moment!\n");
//      RTTI .?AV?$CVariantBase@VCVariantDefaultAllocator@@@@ (class of the value every input handler passes as `this`);
//      the switch values are fieldtype_t ids (public Source 2 SDK public/datamap.h). guess: method name ToString.
#include "../../include/source2/variant_impl.h"

template bool CVariantBase<CVariantDefaultAllocator>::ToString(char* pszBuf, int nBufSize) const; // server.dll:0xa35d0 / client.dll:0x8ec10 (756 B x2)
