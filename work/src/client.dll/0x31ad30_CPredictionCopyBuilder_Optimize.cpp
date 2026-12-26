// src: str "Applying overrides for %s 0x%p\n", "ApplyOverrides_R: failed to find field '%s' in class '%s'\n"; called before every use of
//      the flattened lists of a data map (58 sites, PrepareDataMap of the public Source SDK)
#include "source2/client_prediction_field_table.h"
#include "source2/predictioncopy.h"

// client.dll:0x31ad30 (588 B)
void CPredictionCopyBuilder::Optimize(datamap_t* pMap) {
    if (pMap->baseMap)
        Optimize(pMap->baseMap);

    if (pMap->m_pOptimizedDataMap)
        return;

    BuildFlattenedLists(pMap);

    if (m_bForceRebuild)
        Msg("Applying overrides for %s 0x%p\n", pMap->dataClassName, pMap);

    {
        CUtlVector<PredictionCopyOverride_t> overrides;
        CollectOverrides(pMap, overrides);
        for (int i = 0; i < overrides.Count(); ++i) {
            const PredictionCopyOverride_t& override = overrides[i];
            if (!ApplyOverride(pMap, override.m_strFieldName.Get(), override))
                Msg("ApplyOverrides_R: failed to find field '%s' in class '%s'\n", override.m_strFieldName.Get(), pMap->dataClassName);
        }
    }

    int nPackedOffset = 0;
    BuildPackedOffsets(pMap, nPackedOffset);
    CollapseMutations(pMap);

    if (m_bForceRebuild)
        PrintDataMapFields(pMap);
}
