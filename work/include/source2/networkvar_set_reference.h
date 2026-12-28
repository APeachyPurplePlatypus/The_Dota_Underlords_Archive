#pragma once
// A networked value that its class declares as a plain member, set from a reference.
// src: public Source SDK networkvar.h CNetworkVarBase::Set(const Type& val). The value is read again after the change is reported:
//      server.dll:0x8f659d (CPlayerMove::FinishMove). SetNetworkVar in networkvar_plain_member.h takes a copy.
#include "networkvar_plain_member.h"

template <class Changer, class Type>
inline const Type& SetNetworkVarByReference(Type& var, const Type& val)
{
    if (var != val) {
        Changer::NetworkStateChanged(&var);
        var = val;
    }
    return var;
}
