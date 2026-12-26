#pragma once
// The tables of network field-change callbacks that a class registers with the network messages interface.
// src: client.dll:0x2f8a40, 0x311480, 0x2fca00, 0x313310, 0x310070 (0x30-byte entries, INetworkMessages slot 23)
#include <limits.h>
#include <stddef.h>
#include <stdint.h>

#include "interfaces/inetworkmessages.h"
#include "tier1/utldelegate.h"

// guess: names. The fields are assigned in the order of the slot's parameters, which is not the order of the members:
// type, delegate, perform type, order (client.dll:0x2f8ac3..0x2f8ad1).
struct NetworkFieldChangeCallback_t {
    NetworkFieldChangeCallback_t(const char* pszCallbackName, const char* pszClassName, int nDelegateType,
                                 const CUtlAbstractDelegate& callback, int nPerformType, int nOrder) {
        m_pszCallbackName = pszCallbackName;
        m_pszClassName = pszClassName;
        m_nDelegateType = nDelegateType;
        m_Callback = callback;
        m_nPerformType = nPerformType;
        m_nOrder = nOrder;
    }

    const char* m_pszCallbackName;   // +0x00
    const char* m_pszClassName;      // +0x08
    CUtlAbstractDelegate m_Callback; // +0x10
    int m_nDelegateType;             // +0x20
    int m_nOrder;                    // +0x24
    int m_nPerformType;              // +0x28
};
static_assert(sizeof(NetworkFieldChangeCallback_t) == 0x30, "NetworkFieldChangeCallback_t size");

// guess: name
template <int N>
inline void RegisterNetworkFieldChangeCallbacks(INetworkMessages* pNetworkMessages, const NetworkFieldChangeCallback_t (&callbacks)[N]) {
    for (int i = 0; i < N; ++i) {
        pNetworkMessages->RegisterNetworkFieldChangeCallbackInternal(callbacks[i].m_pszCallbackName, callbacks[i].m_pszClassName,
                                                                     callbacks[i].m_nDelegateType, callbacks[i].m_Callback,
                                                                     callbacks[i].m_nPerformType, callbacks[i].m_nOrder);
    }
}

// The entry for a member function of _class whose name is also the registered string.
#define NETWORK_FIELD_CHANGE_CALLBACK(_class, _registeredClass, _name, _type, _performType, ...) \
    NetworkFieldChangeCallback_t(#_name, _registeredClass, _type, \
                                 CUtlDelegate<void(__VA_ARGS__)>(static_cast<_class*>(nullptr), &_class::_name).GetAbstractDelegate(), _performType, INT_MIN)
