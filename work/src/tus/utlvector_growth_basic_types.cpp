// CUtlVector<T>::InsertMultipleBefore for tier1 and math element types.
// Element types: the RTTI names of the classes whose virtual functions call each function (or a recorded caller).
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlsymbol.h"
#include "source2/tier1_containers.h"
#include "source2/mathlib_types.h"

class CBaseEntity;

// src: server.dll:0xa1290, client.dll:0x88c60: RTTI CSchemaUtlVectorManipulator<CUtlVector<CUtlString>> (server 0xc2cd0, client 0x88c00);
//      host.dll:0x1bd6d0: called by the recorded LoadUtlStringVectorFromKV3(CUtlVector<CUtlString>&) (host 0x1b1190).
//      CUtlSymbolLarge and DACBoardPosition_t vectors were folded into the server function.
template int CUtlVector<CUtlString>::InsertMultipleBefore(int, int);

// src: server.dll:0x201ab0, client.dll:0x6b4d10: RTTI CSchemaUtlVectorManipulator<CUtlVector<CUtlSymbol>> (server 0xa73e70, client 0x97e470)
template int CUtlVector<CUtlSymbol>::InsertMultipleBefore(int, int);

// src: server.dll:0x20ebc0, client.dll:0xeccc0: RTTI CSchemaUtlVectorManipulator<CUtlVector<CHandle<CBaseEntity>>> (server 0x3d4d80) and
//      CUtlVectorDataOps<CUtlVector<CHandle<C_BaseEntity>>> (client 0x60dc90); other handle types and CEntityIndex were folded in
template int CUtlVector<CHandle<CBaseEntity>>::InsertMultipleBefore(int, int);

// src: server.dll:0x2300e0, client.dll:0x2ea840: RTTI CUtlVectorDataOps of the CNetworkUtlVectorBase<Vector> members, e.g.
//      CAnimGraphNetworkedVariables::m_NetVectorVariables (server 0x4138f0, client 0x2d4750)
template int CUtlVector<Vector>::InsertMultipleBefore(int, int);

// src: server.dll:0x4166a0, client.dll:0x2ea4c0: RTTI CSchemaUtlVectorManipulator<CUtlVector<Quaternion>> (server 0xa6e650, client 0x928b80)
template int CUtlVector<Quaternion>::InsertMultipleBefore(int, int);

// src: server.dll:0x416580, client.dll:0x2ea3a0: RTTI CSchemaUtlVectorManipulator<CUtlVector<bool>> (server 0x445160) and CUtlVectorDataOps of
//      CAnimGraphNetworkedVariables::m_NetBoolVariables (client 0x2d4ff0); uint8 vectors were folded in
template int CUtlVector<bool>::InsertMultipleBefore(int, int);

// src: server.dll:0x2da1d0: called by CSaveRestoreFileData slots 0 and 2 (0x7274c0, 0x7276b0) on the CUtlVector<unsigned char> that the assert
//      text of their map names (saverestore_file_data.h); client.dll:0x283fd0: RTTI CSchemaUtlVectorManipulator<CUtlVector<unsigned char>>
//      (0x97e270)
template void CUtlVector<uint8_t>::GrowVector(int);
