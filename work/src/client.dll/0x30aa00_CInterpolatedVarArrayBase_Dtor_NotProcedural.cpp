// src: RTTI (.?AV?$CInterpolatedVarArrayBase@VQAngle@@$0A@$0A@V?$CGlobalInterpolationLerpFuncs@VQAngle@@@@@@ and the same
//      with VVector@@ and VCNetworkViewOffsetVector@@; client.dll vtables 0xd977a0, 0xe60158, 0xe1d3f8).
// Destructor of the instances whose third template argument is false: they do not own m_pValue. The instances with true
// (client.dll:0x2590a0) free it.
#include "source2/interpolated_var.h"

class QAngle;
class Vector;
class CNetworkViewOffsetVector;

// client.dll:0x30aa00
template CInterpolatedVarArrayBase<QAngle, false, false, CGlobalInterpolationLerpFuncs<QAngle>>::~CInterpolatedVarArrayBase();
// client.dll:0x619260
template CInterpolatedVarArrayBase<CNetworkViewOffsetVector, false, false, CGlobalInterpolationLerpFuncs<CNetworkViewOffsetVector>>::~CInterpolatedVarArrayBase();
// client.dll:0x7e2d90
template CInterpolatedVarArrayBase<Vector, false, false, CGlobalInterpolationLerpFuncs<Vector>>::~CInterpolatedVarArrayBase();
