// src: RTTI (all 26 unbound CInlineJob_*/CGC* CreateJob factories across client.dll [19] + server.dll [7];
//            skips already-linked server.dll:0x31f170 scalar deleting dtor);
//      disasm server.dll:0x31f1b0 (142 B), client.dll:0x0f6b00 (142 B).
// Canonical recipe: area=gcsdk (14.29.30037, --profile valve, /Iwork/include /Iwork/include/source2;
//      100% read-only source2/gcsdk_job.h).

#include "source2/gcsdk_job.h"

#include "source2/client_gc_backpack_sort_finished.h"

#define IMPLEMENT_GC_JOB_FACTORY(JobClass) \
    extern const JobType_t g_JobType_##JobClass; \
    CJob* JobClass::CreateJob(CGCClient* pGCClient) { \
        JobClass* pJob = new JobClass(pGCClient); \
        if (pJob) { \
            pJob->SetJobType(&g_JobType_##JobClass); \
        } \
        return pJob; \
    }

#define DEFINE_GC_INLINE_JOB_FACTORY(JobClass) \
    class JobClass : public CGCClientJob { \
    public: \
        JobClass(CGCClient* pGCClient) : CGCClientJob(pGCClient) {} \
        virtual ~JobClass(); \
        static CJob* CreateJob(CGCClient* pGCClient); \
    }; \
    IMPLEMENT_GC_JOB_FACTORY(JobClass)

// client.dll (19 authentic RTTI job factories)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgGCToClientMatchmakingStopped)       // src: RTTI (client.dll:0x0f6b00)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgGCToClientDevMMStatus)              // src: RTTI (client.dll:0x0f6cb0)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgGCToClientAcquireRegionModeInfo)    // src: RTTI (client.dll:0x0f6d80)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgGCToClientDurationControlWarning)   // src: RTTI (client.dll:0x0f6e20)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgGCToClientEventInfo)                // src: RTTI (client.dll:0x10bb40)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgGCToClientPartyEvent)               // src: RTTI (client.dll:0x1a9ac0)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgGCToClientSDRTicket)                // src: RTTI (client.dll:0x6453d0)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgGCToClientUpdateConsoleCommands)    // src: RTTI (client.dll:0x6454c0)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgClientWelcome)                      // src: RTTI (client.dll:0x646460)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgGCClientVersionUpdated)             // src: RTTI (client.dll:0x6466c0)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgGCToClientCurrencyPricePoints)      // src: RTTI (client.dll:0x649c50)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgGCToClientGameModifiersUpdated)     // src: RTTI (client.dll:0x649d90)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgGCToClientCanRejoinParty)           // src: RTTI (client.dll:0x64a290)
IMPLEMENT_GC_JOB_FACTORY(CGBackpackSortFinished)                            // src: RTTI (client.dll:0x8f31d0)
DEFINE_GC_INLINE_JOB_FACTORY(CGCLookupAccountNameResponse)                      // src: RTTI (client.dll:0x8f3df0)
DEFINE_GC_INLINE_JOB_FACTORY(CGCToClientPollFileJob)                            // src: RTTI (client.dll:0x937940)
DEFINE_GC_INLINE_JOB_FACTORY(CGCReplicateConVars)                               // src: RTTI (client.dll:0x937c50)
DEFINE_GC_INLINE_JOB_FACTORY(CGCUpdateConVar)                                   // src: RTTI (client.dll:0x937f70)
DEFINE_GC_INLINE_JOB_FACTORY(CGCNameBaseItemResponse)                           // src: RTTI (client.dll:0x93a0a0)

// server.dll (7 authentic RTTI job factories)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgClientWelcome_Server)               // src: RTTI (server.dll:0x31f1b0)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgGCServerVersionUpdated)             // src: RTTI (server.dll:0x31f3a0)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgGCToServerRequestPing)              // src: RTTI (server.dll:0x31f440)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgGCToServerUpdateConsoleCommands)    // src: RTTI (server.dll:0x31f660)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgGCToServerAllocateForMatch)         // src: RTTI (server.dll:0x31f760)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgGCToServerCancelAllocateForMatch)   // src: RTTI (server.dll:0x31f900)
DEFINE_GC_INLINE_JOB_FACTORY(CInlineJob_CMsgGCToServerAddSpectator)             // src: RTTI (server.dll:0x31fa00)
