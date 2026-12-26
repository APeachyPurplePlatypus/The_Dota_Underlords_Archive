// flags: --profile valve --toolset 14.16; chained function
// src: RTTI CAsyncDataCache<int,CMsgPuzzleLeaderboardHistogramList>, FUN_1fe440
class CAsyncDataCache {
public:
    virtual bool Lookup(const int* pKey, unsigned long long nValue);
    void LookupMany(int nCount, const int* pKeys, const unsigned long long* pValues, bool* pResults);
};
void CAsyncDataCache::LookupMany(int nCount, const int* pKeys, const unsigned long long* pValues, bool* pResults)
{
    for (int i = 0; i < nCount; i++)
        pResults[i] = Lookup(&pKeys[i], pValues[i]);
}
