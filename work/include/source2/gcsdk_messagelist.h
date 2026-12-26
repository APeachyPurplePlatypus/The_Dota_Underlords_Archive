#pragma once
// src: public Source SDK 2013 gcsdk/messagelist.h (CMessageList, MsgInfo_t, CMessageListRegistration); server.dll:0xb50d30 (BInit),
//      0xb50b10 (AssureBucket), 0xb51140 (GetMessage), 0xb51240; str "Unknown MsgType - Not Found", "Message collision: %s redefined as %s"
#include <stdint.h>

#include "tier1/cojobmgr.h" // CJobTime
#include "tier1/utlvector.h"

namespace google { namespace protobuf { class EnumDescriptor; } }

namespace GCSDK {

typedef uint32_t MsgType_t;

struct MsgInfo_t {
    // public SDK name; order from the tallies server.dll:0xb51540 (received) and 0xb51600 (sent)
    struct Stats_t {
        Stats_t() {
            m_uSourceMask = 0;
            m_nHits = 0;
            m_cubTotal = 0;
            m_cubMax = 0;
        }

        void Clear() { // public SDK name
            m_nHits = 0;
            m_uSourceMask = 0;
            m_cubTotal = 0;
            m_cubMax = 0;
        }

        uint32_t m_uSourceMask; // +0x00
        uint32_t m_nHits;       // +0x04
        uint32_t m_cubMax;      // +0x08 guess: name
        uint64_t m_cubTotal;    // +0x10 guess: name
    };
    enum { k_nStats = 16 }; // tallies in all
    enum { k_nTotal, k_nProfile, k_nThisPeriod, k_nLastPeriod, k_nGroups }; // guess: names
    enum { k_nStatsPerGroup = k_nStats / k_nGroups };

    MsgType_t eMsg;          // +0x00
    int nFlags;              // +0x04 type mask
    const char* pchMsgName;  // +0x08
    Stats_t stats[k_nGroups][k_nStatsPerGroup]; // +0x10
};
static_assert(sizeof(MsgInfo_t) == 0x190, "MsgInfo_t size");

const char* PchMsgNameFromEMsg(MsgType_t eMsg); // server.dll:0xb51470, public SDK name

// Registers the values of a protobuf enum as messages. Public SDK name; server.dll:0xb51240
void MsgRegistrationFromEnumDescriptor(const google::protobuf::EnumDescriptor* pEnumDescriptor, int nTypeMask);

// public SDK gcsdk/messagelist.h; the list head is server.dll:0x1254028, consumed by CMessageList::BInit
class CMessageListRegistration {
public:
    CMessageListRegistration(int cMsgInfo, MsgInfo_t* pMsgInfo) {
        m_pMsgInfo = pMsgInfo;
        m_cMsgInfo = cMsgInfo;
        m_pNext = sm_pFirst;
        sm_pFirst = this;
    }

    CMessageListRegistration* m_pNext; // +0x00
    MsgInfo_t* m_pMsgInfo;             // +0x08
    int m_cMsgInfo;                    // +0x10

    static CMessageListRegistration* sm_pFirst; // server.dll:0x1254028
};
static_assert(sizeof(CMessageListRegistration) == 0x18, "CMessageListRegistration size");

class CMessageList {
public:
    enum { m_kcBucketSize = 16 }; // public SDK name

    ~CMessageList(); // server.dll:0xb509f0
    bool BInit();    // server.dll:0xb50d30
    bool GetMessage(MsgType_t eMsg, const char** ppMsgName, int nTypeMask); // server.dll:0xb51140
    void TallySendMessage(MsgType_t eMsg, uint32_t cubMsgSize, uint32_t uSourceMask); // server.dll:0xb51600, public SDK name

private:
    void AssureBucket(int nBucket); // server.dll:0xb50b10

    void ResetProfile(); // guess: name; inline in BInit

    CJobTime m_JobTimeProfileInit;              // +0x00 guess: name; job time at the end of the last reset
    uint64_t m_nReserved08;                     // +0x08
    CJobTime m_JobTimeProfileStart;             // +0x10 guess: name
    CJobTime m_JobTimeLastProfileStart;         // +0x18 guess: name
    bool m_bProfiling;                          // +0x20 public SDK name
    uint64_t m_ulProfileMicrosecs;              // +0x28 public SDK name
    CUtlVector<short*> m_vecMessageInfoBuckets; // +0x30 public SDK name
    CUtlVector<MsgInfo_t> m_vecMessageInfo;     // +0x48 public SDK name
};
static_assert(sizeof(CMessageList) == 0x60, "CMessageList size");

extern CMessageList g_theMessageList; // server.dll:0x1254030

} // namespace GCSDK
