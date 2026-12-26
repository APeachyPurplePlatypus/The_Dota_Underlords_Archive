// tier1/cojobmgr.cpp area: look-ups in the job type registry. The maps are the function-local statics whose atexit
// destructors are recorded from work/src/client.dll/0xc75d20_CUtlHashMapLarge_Global_AtexitDtors.cpp (same names).
// server.dll:0xbf25d0 / client.dll:0xc0d230 FindJobTypeByMsg (834 B), 0xbf2920 / 0xc0d580 FindJobTypeByName (935 B).
// Both are called by the message router (str "CJobImplClassMgr::BRouteMsgToJob() - job", server.dll:0xb56b66 / 0xb56b78).
// server.dll:0xbf49b0 / client.dll:0xc0f610 RegisterJobType (590 B) enters a type in three maps.
// server.dll:0xbf2f00 / client.dll:0xc0db60 CUtlHashMapLarge::InsertInternal of the map by message number (982 B).
// guess: the three function names.
// Area tier1: 14.29.30148 valve /Ob3 /fp:fast.

#include "source2/gcsdk_job.h"
#include "source2/tier1/utlhashmaplarge.h"


// String-keyed maps hash the text (seed 1047, case sensitive) and compare the text: server.dll:0xbf2990..0xbf2a13.
template <> struct HashFunctor<const char*> {
    uint32_t operator()(const char* const& pszKey) const { return MurmurHash3_32(pszKey, (int)strlen(pszKey), 1047); }
};
template <> struct CDefEquals<const char*> {
    bool operator()(const char* const& pszLeft, const char* const& pszRight) const { return strcmp(pszLeft, pszRight) == 0; }
};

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

void RegisterJobType(const JobType_t* pJobType)
{
    if (pJobType->m_eMsg > 0)
        GetJobTypesByMsg().Insert(pJobType->m_eMsg, pJobType);
    GetJobTypesByName().Insert(pJobType->m_pszName, pJobType);
    GetRegisteredJobTypes().Insert(pJobType->m_pszName, pJobType);
}

const JobType_t* FindJobTypeByMsg(uint32_t eMsg)
{
    int iMap = GetJobTypesByMsg().Find(eMsg);
    if (iMap == GetJobTypesByMsg().InvalidIndex())
        return nullptr;
    return GetJobTypesByMsg()[iMap];
}

const JobType_t* FindJobTypeByName(const char* pszName)
{
    int iMap = GetJobTypesByName().Find(pszName);
    if (iMap == GetJobTypesByName().InvalidIndex())
        return nullptr;
    return GetJobTypesByName()[iMap];
}
