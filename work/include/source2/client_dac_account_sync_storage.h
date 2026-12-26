#pragma once
// src: RTTI .?AVCDACAccountSyncStorage@@ (vtable client.dll:0xe31a28, 9 slots; base GCSDK::CSharedObject), message
//      CSOAccountSyncStorage (0x635ea0 parses it). One stored value of the account; 0x32a90 / 0x32ad0 register the ids
//      ("Tutorial Flags", "Update Popup Flags").
#include <stdint.h>

#include "tier0_memalloc.h"
#include "econ_item.h"

const int k_EDACAccountSyncStorage_SOTypeID = 0x6a; // src: slot 1 returns it (client.dll:0x635c60); guess: name

class CDACAccountSyncStorage : public GCSDK::CSharedObject {
public:
    CDACAccountSyncStorage() : m_unAccountID(0), m_nID(0), m_nValue(0) {}
    int GetTypeID() const override { return k_EDACAccountSyncStorage_SOTypeID; } // slot 1: client.dll:0x635c60
    bool BParseFromMessage(GCSDK::CSOID owner, CUtlBuffer& buf) override;        // slot 2: client.dll:0x635ea0
    bool BUpdateFromNetwork(const GCSDK::CSharedObject& objUpdate) override;     // slot 3: client.dll:0x635fc0
    bool BIsKeyLess(const GCSDK::CSharedObject& soRHS) const override;           // slot 4: client.dll:0x635e90 (compares m_nID)
    void Copy(const GCSDK::CSharedObject& soRHS) override;                       // slot 5: client.dll:0x6360d0
    void Dump() const override;                                                  // slot 6: client.dll:0x6360f0
    bool BAddToMessage(std::string* pOut) const override;                        // slot 7: client.dll:0x635fe0
    bool BAddDestroyToMessage(std::string* pOut) const override;                 // slot 8: client.dll:0x635fe0

    uint32_t m_unAccountID; // +0x08
    uint16_t m_nID;         // +0x0c
    uint16_t m_nValue;      // +0x0e
};
static_assert(sizeof(CDACAccountSyncStorage) == 0x10, "CDACAccountSyncStorage size");
