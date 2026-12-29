// src: guess - register a tracked entry once per generation in its bucket's active list (client.dll:0x2d3040, 297 B).
#include "source2/scene_bucket.h"

void CBucketTable::Register(CTrackedEntry* pEntry)
{
    if (pEntry->m_nGeneration == g_BucketTable.m_nGenerations[pEntry->m_nBucket])
        return;

    int generation = g_BucketTable.m_nGenerations[pEntry->m_nBucket];
    auto& entries = g_BucketTable.m_vecLists[pEntry->m_nBucket][generation & 1];
    pEntry->m_nIndex = entries.AddToTail(pEntry);
    pEntry->m_nGeneration = generation;
}
