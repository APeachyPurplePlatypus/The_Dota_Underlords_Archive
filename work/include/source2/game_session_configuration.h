#pragma once
// src: RTTI .?AUGameSessionConfiguration_t@@ (CBaseCmdKeyValues<CSVCMsg_GameSessionConfiguration>);
//      server.dll:0x3d6730, 0x3d6e70, 0x3da3d0; client.dll:0x292850, 0x292f90, 0x2967b0.
#include <stddef.h>
#include <stdint.h>

#include "networkbasetypes.pb.h"
#include "tier1/keyvalues.h"
#include "tier1/utlbuffer.h"

struct GameSessionConfiguration_t : public CSVCMsg_GameSessionConfiguration {
    KeyValues* m_pKeyValues; // +0x70

    // src: server.dll:0x3da3d0, client.dll:0x2967b0 (CBaseCmdKeyValues<CSVCMsg_GameSessionConfiguration>::SetKeyValues)
    void SetKeyValues(KeyValues* pKV);

    KeyValues* GetKeyValues() {
        if (!m_pKeyValues) {
            CUtlBuffer buf(0, 0, 0);
            buf.Put(data().data(), static_cast<int>(data().size()));
            m_pKeyValues = new KeyValues("Base_CmdKeyValues");
            m_pKeyValues->ReadAsBinary(buf);
            return m_pKeyValues;
        }
        return m_pKeyValues;
    }
};
static_assert(offsetof(GameSessionConfiguration_t, m_pKeyValues) == 0x70, "GameSessionConfiguration_t::m_pKeyValues");
static_assert(sizeof(GameSessionConfiguration_t) == 0x78, "GameSessionConfiguration_t size");
