// Atexit destructors (`.text$yd`, 300 B each) of the static CUtlHashMapLarge<K, T> objects of server.dll: the destructor
// is ~CUtlHashMapLarge() { RemoveAll(); } of source2/tier1/utlhashmaplarge.h expanded in place, followed by the member
// destructors (CUtlMemory, CLargeVarBitVec, CUtlVector).
// The objects belong to different translation units; they are gathered here until those units are reconstructed.
// Object and accessor names are guesses from the code that reads each object.
// Recipe of the `.text$yd` container rows: 14.29.30148, --profile valve, /Ob3 /fp:fast.
#include "../../include/source2/tier1/utlhashmaplarge.h"

// src: source2/gcsdk_job.h (name, message type, server type, factory)
struct JobType_t;

// src: server.dll 0x20eaa0 (287 B): MakeStringToken(name) is the key, the 16-bit argument the value; the same
//      object is initialised at six places of server.dll:0x1911f0, which parses the challenge configuration (str "random_weight",
//      "disable_prettify_of_configs"). Object server.dll:0x12c90a0, destructor 0xc3a070.
CUtlHashMapLarge<uint32_t, uint16_t>& GetChallengeNameTokenMap()
{
    static CUtlHashMapLarge<uint32_t, uint16_t> s_mapNameTokenToID;
    return s_mapNameTokenToID;
}

// src: server.dll 0xbf49b0: one JobType_t is entered in three maps, by m_eMsg (+0x08, skipped when 0) and twice by m_pszName
//      (+0x00). Objects server.dll:0x125b700, 0x125b760, 0x125b7c0; destructors 0xc4a8d0, 0xc4aa00, 0xc4ab40.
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
