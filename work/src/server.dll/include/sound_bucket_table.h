#pragma once
// A hash table with a fixed number of 16-bit buckets and an entry vector. Two translation units of the sound operator code
// (server.dll:0x57b00 and 0x57e70, between the snd_sos_* registrations) each hold one file-static table that nothing else
// refers to. guess: all names, and the entry type (the bodies only free the entries).
#include <stdint.h>

#include "../../../include/source2/tier1/utlvector.h"

const int k_nSoundBucketCount = 0x8000;
const uint16_t k_nEmptySoundBucket = 0xffff;

struct SoundBucketTable_t {
    explicit SoundBucketTable_t(int nBuckets) {
        m_vecBuckets.SetCount(nBuckets);
        m_vecEntries.Purge();
        for (int i = 0; i < m_vecBuckets.Count(); i++)
            m_vecBuckets[i] = k_nEmptySoundBucket;
    }

    CUtlVector<uint16_t> m_vecBuckets; // +0x00
    CUtlVector<uint64_t> m_vecEntries; // +0x18
};
static_assert(sizeof(SoundBucketTable_t) == 0x30, "SoundBucketTable_t size");
