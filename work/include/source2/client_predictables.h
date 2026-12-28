#pragma once
// The predicted entities of a split screen slot, in the order of their entity index.
// src: assert records name the list: "CUtlSortVector<class C_BaseEntity *,class CEntIndexLessFunc,class CUtlVector<...> >" with
//      ::Find and ::FindAndRemove (client.dll:0xe604f8, 0xe60568). The list is the member at +0x20 of a split slot of the
//      global prediction object (client.dll:0x10aead0; slots at +0x48, 0x48 bytes each), client.dll:0x883283..0x8832ac.
#include "source2/client_entities.h"
#include "source2/tier1/utlsortvector.h"

class CEntIndexLessFunc {
public:
    bool Less(C_BaseEntity* const& pLeft, C_BaseEntity* const& pRight, void*) {
        int32_t nLeft;
        int32_t nRight;
        pLeft->QueryEntityIndex(&nLeft);
        pRight->QueryEntityIndex(&nRight);
        return nLeft < nRight;
    }
};

typedef CUtlSortVector<C_BaseEntity*, CEntIndexLessFunc> PredictableList_t;
