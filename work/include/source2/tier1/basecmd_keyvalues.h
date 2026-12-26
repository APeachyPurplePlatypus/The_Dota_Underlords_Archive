#pragma once
// src: public/tier1/netmessages.h (CBaseCmdKeyValues<T>::SetKeyValues);
//      RTTI (CNetMessagePB<..., CClientMsg_CustomGameEvent>, CClientMsg_CustomGameEventBounce);
//      disasm server.dll:0x4105f0 / 0x41d1d0 (254 B x2), client.dll:0x2cf7f0 / 0x2cf8f0 (254 B x2).
// Reconstructed Source 2 header: tier1/basecmd_keyvalues.h
// (reads frozen tier1/utlbuffer.h, tier1/keyvalues.h, and real generated clientmessages.pb.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "utlbuffer.h"
#include "keyvalues.h"
#include "clientmessages.pb.h"

class CBaseCmdKeyValuesData : public CKeyValuesTier1 {
public:
    CBaseCmdKeyValuesData* MakeCopy() const; // src: server.dll 0xbe36d0
    void deleteThis();
    bool WriteAsBinary(CUtlBuffer& buf) const;
};

template <class T>
class CBaseCmdKeyValues : public T {
public:
    CBaseCmdKeyValuesData* m_pKeyValues = nullptr;

    CBaseCmdKeyValues() = default;

    // src: server.dll 0x41a702..0x41a723 - clone the owned tree after copying the message.
    CBaseCmdKeyValues(const CBaseCmdKeyValues& other) : T(other) {
        if (other.m_pKeyValues)
            SetKeyValues(other.m_pKeyValues->MakeCopy());
    }

    void SetKeyValues(CBaseCmdKeyValuesData* pKV);
};

template <class T>
void CBaseCmdKeyValues<T>::SetKeyValues(CBaseCmdKeyValuesData* pKV) {
    if (m_pKeyValues) {
        m_pKeyValues->deleteThis();
        m_pKeyValues = nullptr;
    }
    if (!pKV) {
        this->mutable_data()->clear();
    } else {
        m_pKeyValues = pKV;
        CUtlBuffer buf(0, 0, 0);
        m_pKeyValues->WriteAsBinary(buf);
        this->mutable_data()->assign(static_cast<const char*>(buf.Base()), buf.TellPut());
    }
}
