#pragma once
// src: str - server.dll:0xd39490 names both types in the NewNode instantiation.
#include "tier1/utlmap.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

// src: guess - parser rejects zero and compares unsigned 16-bit keys at 0x1987c0.
class EventWeeklyChallengeID_t {
public:
    EventWeeklyChallengeID_t() : m_nValue(0) {}
    bool operator<(const EventWeeklyChallengeID_t& other) const { return m_nValue < other.m_nValue; }
    uint16_t m_nValue;
};

// src: str - server.dll:0x197c90 parses the key names at 0xd31350..0xd31410.
// src: guess - C++ member spellings and signedness. Copy constructor at 0x1f0c20
// copies each scalar individually and 0x1f1120 copies 24-byte vectors of 4-byte hints.
struct EventWeeklyChallenge_t {
    EventWeeklyChallenge_t()
        : m_nPuzzleID(0), m_nStreetFightID(0), m_nPuzzleSlotID(0), m_nStreetFightSlotID(0),
          m_nChallengeSlotID(0), m_nClaimID(0) {}
    EventWeeklyChallenge_t(const EventWeeklyChallenge_t& other);

    uint32_t m_nPuzzleID;
    uint32_t m_nStreetFightID;
    EventWeeklyChallengeID_t m_ID;
    uint16_t m_nPuzzleSlotID;
    uint16_t m_nStreetFightSlotID;
    uint16_t m_nChallengeSlotID;
    uint16_t m_nClaimID;

    // src: guess - the parser opens the nonogram subkey at 0x198117.
    struct Nonogram_t {
        Nonogram_t() : m_strSolution(""), m_strSolutionImage("") {}
        CUtlString m_strSolution;
        CUtlString m_strSolutionImage;
        int m_nWidth;
        int m_nHeight;
        CUtlVector<CUtlVector<int> > m_RowHints;
        CUtlVector<CUtlVector<int> > m_ColumnHints;
    } m_Nonogram;

    uint32_t m_nTimeEnd;
};
static_assert(sizeof(EventWeeklyChallenge_t) == 0x68, "weekly challenge layout");

typedef CUtlMap<EventWeeklyChallengeID_t, EventWeeklyChallenge_t, int,
                CDefLess<EventWeeklyChallengeID_t> > EventWeeklyChallengeMap_t;
