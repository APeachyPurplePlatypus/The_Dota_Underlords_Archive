// flags: --profile valve --toolset 14.16; chained function (twin: CAsyncDataCache<int,CMsgPuzzleLeaderboardHistogramList> 0x1fe440)
// src: RTTI CEventDataCache, FUN_11f3c0
class CEventDataCache {
public:
    virtual bool Lookup(const unsigned long long* pKey, unsigned long long nValue);
    void LookupMany(int nCount, const unsigned long long* pKeys, const unsigned long long* pValues, bool* pResults);
};
void CEventDataCache::LookupMany(int nCount, const unsigned long long* pKeys, const unsigned long long* pValues, bool* pResults)
{
    for (int i = 0; i < nCount; i++)
        pResults[i] = Lookup(&pKeys[i], pValues[i]);
}
