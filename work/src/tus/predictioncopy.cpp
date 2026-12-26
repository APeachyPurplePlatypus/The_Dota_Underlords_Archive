// src: RTTI (CPredictionCopyUtlVector, CUtlVectorPredictionCopyDataOps,
//            CReferencedFieldPredictionCopyDataOps);
//      str `C:\buildworker\dac_rel_win64\build\src\public\tier2\fieldpath.h`
// Reconstructed Source 2 Translation Unit: game/client/predictioncopy.cpp
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, zero `/d2`).

// Unproven references: 1 in each FindField (the search in one data map, client.dll:0x319a90).
#include "source2/predictioncopy.h"

// Out-of-line CUtlVector helpers present in client.dll (prevent inline expansion into SetCount/CopyElementsFrom)
extern template void CUtlVector<uint8_t, CUtlMemory<uint8_t, int>>::GrowVector(int);
extern template int CUtlVector<bool, CUtlMemory<bool, int>>::InsertMultipleBefore(int, int);
extern template int CUtlVector<float, CUtlMemory<float, int>>::InsertMultipleBefore(int, int);
extern template int CUtlVector<Vector, CUtlMemory<Vector, int>>::InsertMultipleBefore(int, int);
extern template int CUtlVector<Quaternion, CUtlMemory<Quaternion, int>>::InsertMultipleBefore(int, int);

// ---- CComponentAccessor & CReferencedFieldAccessor constructors ----

CComponentAccessor::CComponentAccessor( // src: client.dll:0x613600 (388B)
    const CFieldPath* pPath, const PredictionFieldDesc_t* pDesc, const PredictionSide_t* pSide, bool bSpew) {
    m_Path = *pPath;
    m_bSpew = bSpew;
    m_nStorageType = pSide->m_pBuffer->GetStorageType();
    m_pBuffer = pSide->m_pBuffer;
    if (m_nStorageType == 1) {
        m_pField = pDesc->m_pField;
        m_pPackedOffset = static_cast<int32_t*>(m_pBuffer->GetFieldPtr(&m_Path, m_pField->m_nFieldSizeInBytes));
    } else {
        m_pField = nullptr;
        m_pPackedOffset = nullptr;
    }
}

template <typename T>
CReferencedFieldAccessor<T>::CReferencedFieldAccessor( // src: client.dll:0x254dd0 (412B)
    const CFieldPath* pPath, datamap_t* pMap, const PredictionFieldDesc_t* pDesc, const PredictionSide_t* pSide, bool bSpew) {
    m_Path = *pPath;
    m_pMap = pMap;
    m_bSpew = bSpew;
    m_nStorageType = pSide->m_pBuffer->GetStorageType();
    m_pBuffer = pSide->m_pBuffer;
    if (m_nStorageType == 1) {
        m_pField = pDesc->m_pField;
        m_pFieldPtr = nullptr;
        m_pPackedHeader = static_cast<PackedRefHeader_t*>(m_pBuffer->GetFieldPtr(&m_Path, m_pField->m_nFieldSizeInBytes));
    } else {
        m_pFieldPtr = static_cast<T**>(pSide->m_pSideData);
        m_pField = nullptr;
        m_pPackedHeader = nullptr;
    }
}
template CReferencedFieldAccessor<CGameSceneNode>::CReferencedFieldAccessor(const CFieldPath*, datamap_t*, const PredictionFieldDesc_t*, const PredictionSide_t*, bool);

// ---- Exact RTTI template aliases ----

using PredNetBoolVec_t = CNetworkUtlVectorBase<bool, CAnimGraphNetworkedVariables::NetworkVar_m_PredNetBoolVariables, -1>;
using PredNetByteVec_t = CNetworkUtlVectorBase<uint8_t, CAnimGraphNetworkedVariables::NetworkVar_m_PredNetByteVariables, -1>;
using PredNetIntVec_t = CNetworkUtlVectorBase<int32_t, CAnimGraphNetworkedVariables::NetworkVar_m_PredNetIntVariables, -1>;
using PredNetFloatVec_t = CNetworkUtlVectorBase<float, CAnimGraphNetworkedVariables::NetworkVar_m_PredNetFloatVariables, -1>;
using PredNetVectorVec_t = CNetworkUtlVectorBase<Vector, CAnimGraphNetworkedVariables::NetworkVar_m_PredNetVectorVariables, -1>;
using PredNetQuatVec_t = CNetworkUtlVectorBase<Quaternion, CAnimGraphNetworkedVariables::NetworkVar_m_PredNetQuaternionVariables, -1>;
using MyWeaponsVec_t = CNetworkUtlVectorBase<CHandle<C_BaseCombatWeapon>, C_BaseCombatCharacter::NetworkVar_m_hMyWeapons, -1>;
using AnimOverlayVec_t = CUtlVectorEmbeddedNetworkVar<CAnimationLayer, C_BaseAnimatingOverlayController::NetworkVar_m_AnimOverlay, -1>;

using UtlBoolVec_t = CUtlVector<bool, CUtlMemory<bool, int>>;
using UtlByteVec_t = CUtlVector<uint8_t, CUtlMemory<uint8_t, int>>;
using UtlIntVec_t = CUtlVector<int32_t, CUtlMemory<int32_t, int>>;
using UtlFloatVec_t = CUtlVector<float, CUtlMemory<float, int>>;
using UtlVectorVec_t = CUtlVector<Vector, CUtlMemory<Vector, int>>;
using UtlQuatVec_t = CUtlVector<Quaternion, CUtlMemory<Quaternion, int>>;

// ---- Explicit instantiations of all matched CPredictionCopyUtlVector methods (zero C4661 warnings) ----
// Source 2 fieldtype_t values (RTTI: $00=1 FLOAT, $02=3 VECTOR, $03=4 QUAT, $04=5 INT, $05=6 BOOL, $07=8 CHAR, $09=10 EMBEDDED, $0N@=13 EHANDLE)

// 12 x 423B constructors (client.dll: 0x2e7a20..0x2ea1b0, 0x613d80, 0x7e82c0; excluding Vector ctors due to struct vs class Vector mangling)
template CPredictionCopyUtlVector<PredNetBoolVec_t, 6>::CPredictionCopyUtlVector(const CFieldPath*, datamap_t*, const PredictionFieldDesc_t*, const PredictionSide_t*, bool);
template CPredictionCopyUtlVector<PredNetByteVec_t, 8>::CPredictionCopyUtlVector(const CFieldPath*, datamap_t*, const PredictionFieldDesc_t*, const PredictionSide_t*, bool);
template CPredictionCopyUtlVector<PredNetIntVec_t, 5>::CPredictionCopyUtlVector(const CFieldPath*, datamap_t*, const PredictionFieldDesc_t*, const PredictionSide_t*, bool);
template CPredictionCopyUtlVector<PredNetFloatVec_t, 1>::CPredictionCopyUtlVector(const CFieldPath*, datamap_t*, const PredictionFieldDesc_t*, const PredictionSide_t*, bool);
template CPredictionCopyUtlVector<PredNetQuatVec_t, 4>::CPredictionCopyUtlVector(const CFieldPath*, datamap_t*, const PredictionFieldDesc_t*, const PredictionSide_t*, bool);
template CPredictionCopyUtlVector<MyWeaponsVec_t, 13>::CPredictionCopyUtlVector(const CFieldPath*, datamap_t*, const PredictionFieldDesc_t*, const PredictionSide_t*, bool);
template CPredictionCopyUtlVector<UtlBoolVec_t, 6>::CPredictionCopyUtlVector(const CFieldPath*, datamap_t*, const PredictionFieldDesc_t*, const PredictionSide_t*, bool);
template CPredictionCopyUtlVector<UtlByteVec_t, 8>::CPredictionCopyUtlVector(const CFieldPath*, datamap_t*, const PredictionFieldDesc_t*, const PredictionSide_t*, bool);
template CPredictionCopyUtlVector<UtlIntVec_t, 5>::CPredictionCopyUtlVector(const CFieldPath*, datamap_t*, const PredictionFieldDesc_t*, const PredictionSide_t*, bool);
template CPredictionCopyUtlVector<UtlFloatVec_t, 1>::CPredictionCopyUtlVector(const CFieldPath*, datamap_t*, const PredictionFieldDesc_t*, const PredictionSide_t*, bool);
template CPredictionCopyUtlVector<UtlQuatVec_t, 4>::CPredictionCopyUtlVector(const CFieldPath*, datamap_t*, const PredictionFieldDesc_t*, const PredictionSide_t*, bool);
template CPredictionCopyUtlVector<AnimOverlayVec_t, 10>::CPredictionCopyUtlVector(const CFieldPath*, datamap_t*, const PredictionFieldDesc_t*, const PredictionSide_t*, bool);

// GetCount (client.dll:0x2e79a0, 114B)
template int32_t CPredictionCopyUtlVector<MyWeaponsVec_t, 13>::GetCount() const;

// SetCount x 7 (client.dll:0x2e7530, 0x2e7d80, 0x2e8550, 0x2e8ee0, 0x2e96d0, 0x613930, 0x7e8200)
template void CPredictionCopyUtlVector<UtlQuatVec_t, 4>::SetCount(int32_t);
template void CPredictionCopyUtlVector<UtlVectorVec_t, 3>::SetCount(int32_t);
template void CPredictionCopyUtlVector<UtlFloatVec_t, 1>::SetCount(int32_t);
template void CPredictionCopyUtlVector<UtlBoolVec_t, 6>::SetCount(int32_t);
template void CPredictionCopyUtlVector<UtlByteVec_t, 8>::SetCount(int32_t);
template void CPredictionCopyUtlVector<MyWeaponsVec_t, 13>::SetCount(int32_t);
template void CPredictionCopyUtlVector<AnimOverlayVec_t, 10>::SetCount(int32_t);

// CopyElementsFrom x 7 (client.dll:0x2e8d20, 0x2e7380, 0x2e7bd0, 0x2e83a0, 0x2e9530, 0x613790, 0x7e8050)
template void CPredictionCopyUtlVector<UtlQuatVec_t, 4>::CopyElementsFrom(const void*, int32_t, bool);
template void CPredictionCopyUtlVector<UtlVectorVec_t, 3>::CopyElementsFrom(const void*, int32_t, bool);
template void CPredictionCopyUtlVector<UtlFloatVec_t, 1>::CopyElementsFrom(const void*, int32_t, bool);
template void CPredictionCopyUtlVector<UtlBoolVec_t, 6>::CopyElementsFrom(const void*, int32_t, bool);
template void CPredictionCopyUtlVector<AnimOverlayVec_t, 10>::CopyElementsFrom(const void*, int32_t, bool);
template void CPredictionCopyUtlVector<MyWeaponsVec_t, 13>::CopyElementsFrom(const void*, int32_t, bool);
template void CPredictionCopyUtlVector<UtlByteVec_t, 8>::CopyElementsFrom(const void*, int32_t, bool);

// CUtlVectorPredictionCopyDataOps::ComputePackedSize (client.dll:0x2dbbe0, 0x2de130, 0x2df4d0, 0x612a80) & FindField (0x612bd0)
template int32_t CUtlVectorPredictionCopyDataOps<MyWeaponsVec_t, 13>::ComputePackedSize(datamap_t*, void*, void*);
template int32_t CUtlVectorPredictionCopyDataOps<UtlVectorVec_t, 3>::ComputePackedSize(datamap_t*, void*, void*);
template int32_t CUtlVectorPredictionCopyDataOps<UtlQuatVec_t, 4>::ComputePackedSize(datamap_t*, void*, void*);
template int32_t CUtlVectorPredictionCopyDataOps<AnimOverlayVec_t, 10>::ComputePackedSize(datamap_t*, void*, void*);
template FindFieldResult_t CUtlVectorPredictionCopyDataOps<AnimOverlayVec_t, 10>::FindField(const void*, datamap_t*, void*, void*);
template FindFieldResult_t CUtlVectorPredictionCopyDataOps<UtlBoolVec_t, 6>::FindField(const void*, datamap_t*, void*, void*); // client.dll:0x2d98c0, also uint8_t
template FindFieldResult_t CUtlVectorPredictionCopyDataOps<UtlIntVec_t, 5>::FindField(const void*, datamap_t*, void*, void*); // client.dll:0x2dbd50, also float and CHandle
template FindFieldResult_t CUtlVectorPredictionCopyDataOps<UtlVectorVec_t, 3>::FindField(const void*, datamap_t*, void*, void*); // client.dll:0x2de2a0
template FindFieldResult_t CUtlVectorPredictionCopyDataOps<UtlQuatVec_t, 4>::FindField(const void*, datamap_t*, void*, void*); // client.dll:0x2df640

// CReferencedFieldPredictionCopyDataOps::TransferData (0x253fa0, 0x785990, 2x931B 3-chunk), ComputePackedSize (0x254af0, 5-chunk 244B), FindField (0x254c10, 88B)
template void CReferencedFieldPredictionCopyDataOps<CGameSceneNode, 10>::TransferData(const CFieldPath*, datamap_t*, PredictionCopyContext_t*);
template void CReferencedFieldPredictionCopyDataOps<CSkeletonInstance, 10>::TransferData(const CFieldPath*, datamap_t*, PredictionCopyContext_t*);
template int32_t CReferencedFieldPredictionCopyDataOps<CSkeletonInstance, 10>::ComputePackedSize(datamap_t*, void*, void*);
template FindFieldResult_t CReferencedFieldPredictionCopyDataOps<CSkeletonInstance, 10>::FindField(const void*, datamap_t*, void*, void*);
