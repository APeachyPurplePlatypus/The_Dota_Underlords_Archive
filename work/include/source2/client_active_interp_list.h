#pragma once

#include "source2/client_wrapped_interpolated_var.h"
#include "source2/tier1/generichash.h"
#include "source2/tier1/utlhash.h"

// src: guess - wrapped variable registration, based on RemoveFromInterpList (client.dll:0x30d5d0).
struct WrappedInterpEntry {
    void* m_pOwner;
    void* m_pContext;
    void* m_pCallback;
    CWrappedInterpolatedVarCore* m_pVar;

    struct Compare {
        bool operator()(const WrappedInterpEntry& lhs, const WrappedInterpEntry& rhs) const {
            return lhs.m_pVar == rhs.m_pVar;
        }
    };

    struct Hash {
        unsigned int operator()(const WrappedInterpEntry& entry) const {
            return MurmurHash2(&entry.m_pVar, sizeof(entry.m_pVar), 0x3501a674u);
        }
    };
};
static_assert(sizeof(WrappedInterpEntry) == 0x20, "WrappedInterpEntry size");

template <>
int CUtlVector<WrappedInterpEntry>::AddToTail(const WrappedInterpEntry& entry); // src: client.dll:0x08dfe0

using ActiveInterpList = CUtlHash<WrappedInterpEntry, WrappedInterpEntry::Compare, WrappedInterpEntry::Hash>;
extern ActiveInterpList g_ActiveInterpVars[2][2]; // src: client.dll:0x1190cc0
