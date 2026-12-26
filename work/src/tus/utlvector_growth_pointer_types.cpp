// CUtlVector<T*>::InsertMultipleBefore. All pointer types share one function in each module; the type named here is proven there.
#include "source2/tier1/utlvector.h"

class C_BaseEntity;
struct KeyValues3;

// src: client.dll:0x29c720: RTTI CSchemaUtlVectorManipulator<CUtlVector<C_BaseEntity*>> (0x29c6c0, 0x29c6e0)
template int CUtlVector<C_BaseEntity*>::InsertMultipleBefore(int, int);

// src: host.dll:0x281e10: called by the recorded KeyValues3::ArrayInsertElementsBefore (0x27f0c0) and SetArrayLengthImpl (0x284040)
//      on the element pointers of a KeyValues3 array
template int CUtlVector<KeyValues3*>::InsertMultipleBefore(int, int);
