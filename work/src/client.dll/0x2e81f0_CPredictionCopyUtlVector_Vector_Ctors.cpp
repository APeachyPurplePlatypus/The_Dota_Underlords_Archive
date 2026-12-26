// client.dll:0x2e81f0, 0x2e9af0 - CPredictionCopyUtlVector constructors of the two Vector containers
// (423 B each; the other 12 instantiations are in work/src/tus/predictioncopy.cpp).
// src: RTTI .?AV?$CPredictionCopyUtlVector@V?$CUtlVector@VVector@@V?$CUtlMemory@VVector@@H@@@@$02@@ (vtable client.dll:0xd76fd8),
//      .?AV?$CPredictionCopyUtlVector@V?$CNetworkUtlVectorBase@VVector@@VNetworkVar_m_PredNetVectorVariables@CAnimGraphNetworkedVariables@@$0?0@@$02@@ (vtable client.dll:0xd76df0)
#include "source2/predictioncopy.h"

using PredNetVectorVec_t = CNetworkUtlVectorBase<Vector, CAnimGraphNetworkedVariables::NetworkVar_m_PredNetVectorVariables, -1>;
using UtlVectorVec_t = CUtlVector<Vector, CUtlMemory<Vector, int>>;

// client.dll:0x2e9af0
template CPredictionCopyUtlVector<PredNetVectorVec_t, 3>::CPredictionCopyUtlVector(const CFieldPath*, datamap_t*, const PredictionFieldDesc_t*, const PredictionSide_t*, bool);
// client.dll:0x2e81f0
template CPredictionCopyUtlVector<UtlVectorVec_t, 3>::CPredictionCopyUtlVector(const CFieldPath*, datamap_t*, const PredictionFieldDesc_t*, const PredictionSide_t*, bool);
