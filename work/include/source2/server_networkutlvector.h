#pragma once
// Networked vector member of the server classes (RTTI: CNetworkUtlVectorBase<T, Owner::NetworkVar_m_x, -1>).
// The class of predictioncopy.h is the client form without the notifications; no source can use both.
#include "networkvar.h"
#include "tier1/utlvector.h"

template <typename T, typename NetworkVarT, int N = -1>
class CNetworkUtlVectorBase {
public:
    int Count() const { return m_Value.Count(); }
    bool IsValidIndex(int i) const { return m_Value.IsValidIndex(i); }
    const T& operator[](int i) const { return m_Value[i]; }

    // server.dll:0x91b0f0, 0x91b250: reports the vector, then every element that moved. guess: name
    void Remove(int elem) {
        m_Value.Remove(elem);
        NetworkVarT::NetworkStateChanged(this, -1);
        for (int i = elem; i < Count(); ++i)
            NetworkVarT::NetworkStateChanged(this, i);
    }

    CUtlVector<T> m_Value;
};

// A networked vector of the class whose `ThisClass` typedef is in scope.
#define CNetworkUtlVector(type, name)                                                                            \
    class NetworkVar_##name {                                                                                    \
    public:                                                                                                      \
        static void NetworkStateChanged(void* pVar, int nArrayIndex) {                                           \
            ThisClass* pOuter = reinterpret_cast<ThisClass*>(static_cast<char*>(pVar) - offsetof(ThisClass, name)); \
            pOuter->NetworkStateChanged(offsetof(ThisClass, name), nArrayIndex, ChangeAccessorFieldPathIndex_t()); \
        }                                                                                                        \
    };                                                                                                           \
    CNetworkUtlVectorBase<type, NetworkVar_##name> name
