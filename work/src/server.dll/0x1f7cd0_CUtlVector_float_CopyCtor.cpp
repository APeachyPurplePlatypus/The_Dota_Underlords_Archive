// src: disasm (server.dll:0x1f7cd0..0x1f7da5, 213 B, 3 CHAININFO chunks);
//      explicit instantiation of CUtlVector<float> copy constructor.

#include "source2/tier1/utlvector.h"

extern template int CUtlVector<float>::AddMultipleToTail(int num);
template CUtlVector<float>::CUtlVector(const CUtlVector<float>& other);
