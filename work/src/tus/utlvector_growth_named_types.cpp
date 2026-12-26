// CUtlVector<T>::InsertMultipleBefore for element types that the RTTI names of the calling classes give.
#include "source2/interactions_data.h"
#include "source2/networked_ik_target_context.h"
#include "source2/saverestore_element_types.h"
#include "source2/server_phys_magnet_objects.h"
#include "source2/tier1/utlvector.h"

// src: server.dll:0x827600, client.dll:0x853330: RTTI CUtlVectorDataOps<CUtlVector<interactions_data_t>> (server 0x826b00, client 0x852080)
template int CUtlVector<interactions_data_t>::InsertMultipleBefore(int, int);

// src: server.dll:0x8274a0, client.dll:0x8531d0: RTTI CUtlVectorDataOps<CUtlVector<prevent_interaction_t>> (server 0x826d30, client 0x8522b0)
template int CUtlVector<prevent_interaction_t>::InsertMultipleBefore(int, int);

// src: server.dll:0x814540: RTTI CUtlVectorDataOps<CUtlVector<modifiedconvars_t>> (0x814180)
template int CUtlVector<modifiedconvars_t>::InsertMultipleBefore(int, int);

// src: server.dll:0x7720c0, client.dll:0x72a350: RTTI CUtlVectorDataOps<CUtlVector<SaveRestoreBlockHeader_t>> (server 0x76fb20, client 0x721dd0)
template int CUtlVector<SaveRestoreBlockHeader_t>::InsertMultipleBefore(int, int);

// src: server.dll:0x7784e0, client.dll:0x788210: RTTI CUtlVectorDataOps<CUtlVector<globalentity_t>> (server 0x76f8f0, client 0x77f5c0)
template int CUtlVector<globalentity_t>::InsertMultipleBefore(int, int);

// src: server.dll:0x445230: RTTI CUtlVectorDataOps<CUtlVector<magnetted_objects_t>> (0x907550)
template int CUtlVector<magnetted_objects_t>::InsertMultipleBefore(int, int);

// src: server.dll:0x44b620: RTTI CSchemaUtlVectorManipulator<CUtlVector<CNetworkedIKProceduralTargetContext>> (0x44b210)
template int CUtlVector<CNetworkedIKProceduralTargetContext>::InsertMultipleBefore(int, int);
