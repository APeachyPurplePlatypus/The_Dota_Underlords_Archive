// src: public/tier1/refcount.h, public/tier1/smartptr.h, public/tier1/utlvector.h;
//      client.dll:0xb023b0 (283 B, 3ch): CUtlVector<CSmartPtr<CRefCounted>>::AddToTail(const CSmartPtr<CRefCounted>&).
#include <stddef.h>
#include <stdint.h>

#include "include/w252_refcount.h"
#include "source2/tier1/utlvector.h"

class CRefCounted : public CRefCountServiceMT {
public:
    int AddRef() { return DoAddRef(); }
    int Release() { return DoRelease(); }
};

template int CUtlVector<CSmartPtr<CRefCounted>>::AddToTail(const CSmartPtr<CRefCounted>& src);
