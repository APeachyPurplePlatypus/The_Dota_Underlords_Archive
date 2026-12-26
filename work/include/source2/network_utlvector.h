#pragma once
#include "tier1/utlmemory.h"

// src: RTTI server.dll 0x9dcb40. The unbounded specialization uses
// CUtlMemory's element storage (the vector's base pointer is at +8).
template<class T, int MAX_SIZE>
class CNetworkUtlVector_MemoryType;

template<class T>
class CNetworkUtlVector_MemoryType<T, -1> : public CUtlMemory<T> {
public:
    using CUtlMemory<T>::CUtlMemory;
};
