// src: public Source SDK 2013 gcsdk/messagelist.cpp (CMessageList); str "GetMessage", "Unknown", "Unknown MsgType - Not Found"
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/gcsdk_messagelist.h"
#include "source2/tier0/vprof.h"
#include "source2/tier0_memalloc.h"

#include <google/protobuf/descriptor.h>
#include <string.h>

#define VPROF_BUDGETGROUP_JOBS_COROUTINES "Jobs/Coroutines" // public SDK name

namespace GCSDK {

// server.dll:0xb51240 / client.dll:0xaa1370 (546 B)
void MsgRegistrationFromEnumDescriptor(const google::protobuf::EnumDescriptor* pEnumDescriptor, int nTypeMask) {
    MsgInfo_t* pMsgInfos = new MsgInfo_t[pEnumDescriptor->value_count()];
    memset(pMsgInfos, 0, sizeof(MsgInfo_t) * pEnumDescriptor->value_count());

    for (int i = 0; i < pEnumDescriptor->value_count(); i++) {
        const google::protobuf::EnumValueDescriptor* pValue = pEnumDescriptor->value(i);
        pMsgInfos[i].eMsg = pValue->number();
        pMsgInfos[i].pchMsgName = pValue->name().c_str();
        pMsgInfos[i].nFlags = nTypeMask;
    }

    new CMessageListRegistration(pEnumDescriptor->value_count(), pMsgInfos);
}

// server.dll:0xb509f0 / client.dll:0xaa0b20 (280 B)
CMessageList::~CMessageList() {
    for (int i = 0; i < m_vecMessageInfoBuckets.Count(); i++) {
        if (m_vecMessageInfoBuckets[i]) {
            g_pMemAlloc->Free(m_vecMessageInfoBuckets[i]);
            m_vecMessageInfoBuckets[i] = nullptr;
        }
    }
    m_vecMessageInfoBuckets.RemoveAll();
}

// server.dll:0xb51140 / client.dll:0xaa1270 (242 B)
bool CMessageList::GetMessage(MsgType_t eMsg, const char** ppMsgName, int nTypeMask) {
    VPROF_BUDGET("GetMessage", VPROF_BUDGETGROUP_JOBS_COROUTINES);

    if (ppMsgName) {
        *ppMsgName = "Unknown";
    }

    const int nBucket = eMsg / m_kcBucketSize;
    if (nBucket < m_vecMessageInfoBuckets.Count() && m_vecMessageInfoBuckets[nBucket]) {
        const short nIndex = m_vecMessageInfoBuckets[nBucket][eMsg % m_kcBucketSize];
        if (nIndex != -1) {
            const MsgInfo_t& msgInfo = m_vecMessageInfo[nIndex];
            if (ppMsgName) {
                *ppMsgName = msgInfo.pchMsgName;
            }
            return (msgInfo.nFlags & nTypeMask) != 0;
        }
    }

    if (ppMsgName) {
        *ppMsgName = "Unknown MsgType - Not Found";
    }
    return false;
}

} // namespace GCSDK
