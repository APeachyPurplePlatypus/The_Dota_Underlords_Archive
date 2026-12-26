#pragma once
// The rules, responses and criteria that a response system keeps after parsing.
// src: public Source SDK 2013 responserules/runtime/response_types_internal.h (class, member and function names). The shipped classes
//      stand in the global namespace: stored template name "CUtlLeanVectorBase<struct ParserResponse,short>::EnsureCapacity".
#include <stddef.h>
#include <stdint.h>

#include "response_types.h"
#include "tier1/utlleanvector.h"
#include "tier1/utlmap.h"

class CResponseSystem;

// src: public SDK (one response of a group); layout from operator= (server.dll:0xbd99b0)
struct ParserResponse {
    ParserResponse();                                    // server.dll:0xbd9840
    ParserResponse& operator=(const ParserResponse& src); // server.dll:0xbd99b0
    ~ParserResponse();                                   // server.dll:0x95180, an empty function that the linker folded

    ResponseParams params;       // +0x00
    ResponseFollowup m_followup; // +0x20
    float16_with_assign weight;  // +0x52
    uint8_t depletioncount;      // +0x54
    uint8_t type : 6;            // +0x55
    uint8_t first : 1;
    uint8_t last : 1;
    const char* value;           // +0x58
};
static_assert(offsetof(ParserResponse, m_followup) == 0x20, "ParserResponse::m_followup");
static_assert(offsetof(ParserResponse, weight) == 0x52, "ParserResponse::weight");
static_assert(offsetof(ParserResponse, depletioncount) == 0x54, "ParserResponse::depletioncount");
static_assert(offsetof(ParserResponse, value) == 0x58, "ParserResponse::value");
static_assert(sizeof(ParserResponse) == 0x60, "ParserResponse size");

// src: public SDK; m_bEnabled and m_nCurrentIndex from the data description (server.dll:0x60d80), size from server.dll:0xbd7682
#pragma pack(push, 1)
struct ResponseGroup {
    bool ShouldCheckRepeats() const { return m_bDepleteBeforeRepeat; }
    void SetEnabled(bool enabled) { m_bEnabled = enabled; }
    void SetCurrentIndex(uint8_t idx) { m_nCurrentIndex = idx; }

    // src: public SDK without its first call, ResetDepletionCount(), which the last assignment makes useless; server.dll:0xbd7a94
    void Reset() {
        SetEnabled(true);
        SetCurrentIndex(0);
        m_nDepletionCount = 1;
        for (int i = 0; i < group.Count(); ++i) {
            group[i].depletioncount = 0;
        }
    }

    CUtlLeanVector<ParserResponse> group; // +0x00
    bool m_bEnabled;                      // +0x10
    uint8_t m_nReserved11;                // +0x11 guess: use not known
    uint8_t m_nCurrentIndex;              // +0x12
    uint8_t m_nDepletionCount;            // +0x13
    bool m_bDepleteBeforeRepeat : 1;      // +0x14 guess: position of the five flags
    bool m_bHasFirst : 1;
    bool m_bHasLast : 1;
    bool m_bSequential : 1;
    bool m_bNoRepeat : 1;
};
#pragma pack(pop)
static_assert(offsetof(ResponseGroup, m_nCurrentIndex) == 0x12, "ResponseGroup::m_nCurrentIndex");
static_assert(sizeof(ResponseGroup) == 0x15, "ResponseGroup size");

// src: public SDK CUtlVectorConservative< unsigned short >; six indices in place from the destructors of Rule and Criteria
typedef CUtlLeanVectorFixedGrowable<unsigned short, 6> ResponseIndexVector_t; // guess: name

struct Criteria {
    ~Criteria(); // server.dll:0xbd98d0, client.dll:0xbf55f0

    uint8_t m_Opaque00[0x20]; // +0x00 // RULE-EXCEPTION: filler-member, name, value, weight and matcher; the shipped order is not proven
    ResponseIndexVector_t subcriteria; // +0x20
};
static_assert(sizeof(Criteria) == 0x30, "Criteria size");

#pragma pack(push, 1)
struct Rule {
    ~Rule(); // server.dll:0xbd9920, client.dll:0xbf5640

    bool IsEnabled() const { return m_bEnabled; }
    void Enable(); // guess: name; server.dll:0xbd9ac0

    ResponseIndexVector_t m_Criteria;  // +0x00
    ResponseIndexVector_t m_Responses; // +0x10
    const char* m_szContext;           // +0x20 guess: position
    uint32_t m_nReserved28;            // +0x28 guess: use not known
    uint8_t m_nForceWeight;            // +0x2c guess: position
    bool m_bApplyContextToWorld : 1;   // +0x2d
    bool m_bMatchOnce : 1;
    bool m_bEnabled : 1;
    bool m_bEnableOnReset : 1;         // guess: name and use, server.dll:0xbd7b79
};
#pragma pack(pop)
static_assert(offsetof(Rule, m_Responses) == 0x10, "Rule::m_Responses");
static_assert(sizeof(Rule) == 0x2e, "Rule size"); // server.dll:0xbd96c5

// src: public SDK (a map from the hash of a name, with a second map from the hash back to the name); the bucket of 0x50 bytes and
//      GetElementName, expanded in server.dll:0xbd9570
template <typename T, typename I = unsigned short>
class CResponseDict : public CUtlMap<unsigned int, T, I> {
public:
    CResponseDict();

    const char* GetElementName(I i) const {
        unsigned int k = this->Key(i);
        unsigned short slot = m_ReverseMap.FindKey(k);
        if (slot == m_ReverseMap.InvalidIndex())
            return "";
        return m_ReverseMap[slot];
    }

private:
    CUtlMap<unsigned int, const char*> m_ReverseMap;
};

// src: public SDK; 256 buckets of rules
struct ResponseRulePartition {
    typedef CResponseDict<Rule*> tRuleDict;
    typedef uint32_t tIndex; // an integer that can be used to find any rule in the dict

    enum {
        N_RESPONSE_PARTITIONS = 256,
        kIDX_ELEM_MASK = 0x1FFF, // 0xFFF in the public SDK; server.dll:0xbd7b34
    };

    void RemoveAll();                              // server.dll:0xbd9640, client.dll:0xbf53f0
    int Count();                                   // server.dll:0xbd9510
    const char* GetElementName(const tIndex& i) const; // server.dll:0xbd9570, client.dll:0xbf5320

    unsigned int BucketFromIdx(const tIndex& idx) const { return idx >> 16; }
    unsigned int PartFromIdx(const tIndex& idx) const { return idx & kIDX_ELEM_MASK; }
    static tIndex InvalidIdx() { return (tIndex)-1; }

    Rule& operator[](tIndex idx) { return *m_RuleParts[BucketFromIdx(idx)][PartFromIdx(idx)]; }

    tIndex First() {
        for (int bucket = 0; bucket < N_RESPONSE_PARTITIONS; bucket++) {
            if (m_RuleParts[bucket].Count() > 0)
                return bucket << 16;
        }
        return InvalidIdx();
    }

    tIndex Next(const tIndex& idx) {
        int bucket = BucketFromIdx(idx);
        unsigned int elem = PartFromIdx(idx);
        if (elem + 1 < m_RuleParts[bucket].Count())
            return idx + 1;
        while (++bucket < N_RESPONSE_PARTITIONS) {
            if (m_RuleParts[bucket].Count() > 0)
                return bucket << 16;
        }
        return InvalidIdx();
    }

    bool IsValid(const tIndex& idx) const {
        if (idx == -1)
            return false;
        int bucket = idx >> 16;
        unsigned int elem = idx & kIDX_ELEM_MASK;
        return bucket < N_RESPONSE_PARTITIONS && elem < m_RuleParts[bucket].Count();
    }

private:
    tRuleDict m_RuleParts[N_RESPONSE_PARTITIONS];
};
static_assert(sizeof(ResponseRulePartition) == 0x5000, "ResponseRulePartition size");
