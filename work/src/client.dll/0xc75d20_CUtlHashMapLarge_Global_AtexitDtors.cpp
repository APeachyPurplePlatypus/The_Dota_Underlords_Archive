// Atexit destructors (`.text$yd`, 300 B each) of the static CUtlHashMapLarge<K, T> objects of client.dll: the destructor
// is ~CUtlHashMapLarge() { RemoveAll(); } of source2/tier1/utlhashmaplarge.h expanded in place, followed by the member
// destructors (CUtlMemory, CLargeVarBitVec, CUtlVector).
// The objects belong to different translation units; they are gathered here until those units are reconstructed.
// Object and accessor names are guesses from the code that reads each object.
// Recipe of the `.text$yd` container rows: 14.29.30148, --profile valve, /Ob3 /fp:fast.
#include "../../include/source2/tier1/utlhashmaplarge.h"

// src: source2/gcsdk_job.h (name, message type, server type, factory)
struct JobType_t;

// src: client.dll 0x662040 inserts { uint16 id, name, value type, local flag } records from the dynamic initialisers at
//      0x32a90 (1, "Tutorial Flags") and 0x32ad0 (2, "Update Popup Flags"); 0x635c70 (next to CDACAccountSyncStorage) finds
//      them by id; node size 0x28. Object client.dll:0x1155470, destructor 0xc75d20.
struct AccountSyncStorageDef_t {
    uint16_t m_nID;          // +0x00
    const char* m_pszName;   // +0x08
    int32_t m_nValueType;    // +0x10
    bool m_bLocal;           // +0x14
};
CUtlHashMapLarge<uint16_t, AccountSyncStorageDef_t> g_mapAccountSyncStorageDefs;

// src: client.dll 0x665d30 (287 B): MakeStringToken(name) is the key, the 16-bit argument the value; the same
//      object is initialised at six places of client.dll:0x685f90, which parses the challenge configuration (str "random_weight",
//      "disable_prettify_of_configs"). Object client.dll:0x11994c0, destructor 0xc77220.
CUtlHashMapLarge<uint32_t, uint16_t>& GetChallengeNameTokenMap()
{
    static CUtlHashMapLarge<uint32_t, uint16_t> s_mapNameTokenToID;
    return s_mapNameTokenToID;
}

// src: client.dll 0xc0f610: one JobType_t is entered in three maps, by m_eMsg (+0x08, skipped when 0) and twice by m_pszName
//      (+0x00). Objects client.dll:0x112dcd0, 0x112dd30, 0x112dd90; destructors 0xc87a20, 0xc87b50, 0xc87c90.
// guess: the third map has no reader in the module.
CUtlHashMapLarge<uint32_t, const JobType_t*>& GetJobTypesByMsg()
{
    static CUtlHashMapLarge<uint32_t, const JobType_t*> s_mapJobTypesByMsg;
    return s_mapJobTypesByMsg;
}

CUtlHashMapLarge<const char*, const JobType_t*>& GetJobTypesByName()
{
    static CUtlHashMapLarge<const char*, const JobType_t*> s_mapJobTypesByName;
    return s_mapJobTypesByName;
}

CUtlHashMapLarge<const char*, const JobType_t*>& GetRegisteredJobTypes()
{
    static CUtlHashMapLarge<const char*, const JobType_t*> s_mapRegisteredJobTypes;
    return s_mapRegisteredJobTypes;
}
