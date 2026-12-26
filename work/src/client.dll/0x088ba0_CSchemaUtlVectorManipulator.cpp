// src: RTTI (.?AV?$CSchemaUtlVectorManipulator@V?$CUtlVector@VCUtlSymbolLarge@@V?$CUtlMemory@VCUtlSymbolLarge@@H@@@@VCUtlSymbolLarge@@@@,
//            .?AV?$CSchemaUtlVectorManipulator@V?$CUtlVector@Uragdollelement_t@@V?$CUtlMemory@Uragdollelement_t@@H@@@@Uragdollelement_t@@@@,
//            .?AV?$CSchemaUtlVectorManipulator@V?$CUtlVector@Uthinkfunc_t@@V?$CUtlMemory@Uthinkfunc_t@@H@@@@Uthinkfunc_t@@@@,
//            .?AV?$CSchemaUtlVectorManipulator@V?$CUtlVector@Uinteractions_data_t@@V?$CUtlMemory@Uinteractions_data_t@@H@@@@Uinteractions_data_t@@@@,
//            .?AV?$CSchemaUtlVectorManipulator@V?$CUtlVector@Uhandposepair_t@@V?$CUtlMemory@Uhandposepair_t@@H@@@@Uhandposepair_t@@@@,
//            .?AV?$CSchemaUtlVectorManipulator@V?$CUtlVector@Vmatrix3x4a_t@@V?$CUtlMemory@Vmatrix3x4a_t@@H@@@@Vmatrix3x4a_t@@@@)
// Reconstructed Source 2 CSchemaUtlVectorManipulator<VecT, ElemT>::RemoveMultiple
// (client.dll:0x088ba0 [84 B], 0x3019c0 [91 B], 0x29c570 [97 B], 0x97e120 [101 B], 0x852ea0 [89 B], 0x97e2f0 [98 B], plus all element-size instantiations across client.dll + server.dll).
// Compiler: MSVC 14.29 (`--profile valve`)

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/server_entities.h"
#include "source2/entity_thinkfunc.h"
#include "source2/game_vector_element_types.h"
#include "source2/handposepair.h"
#include "source2/interactions_data.h"
#include "source2/networked_ik_target_context.h"
#include "source2/server_lerpdata.h"
#include "source2/server_response_context.h"
#include "source2/tier1/utlvector.h"


// Ground-truth Source 2 element structs (from work/schemas/client.dll.json & server.dll.json)
static_assert(sizeof(Relationship_t) == 20, "Relationship_t size");
static_assert(sizeof(ResponseContext_t) == 24, "ResponseContext_t size");
static_assert(sizeof(thinkfunc_t) == 32, "thinkfunc_t size");
static_assert(sizeof(ragdollelement_t) == 40, "ragdollelement_t size");
static_assert(sizeof(matrix3x4a_t) == 48, "matrix3x4a_t size");
static_assert(sizeof(lerpdata_t) == 52, "lerpdata_t size");
static_assert(sizeof(CNetworkedIKProceduralTargetContext) == 64, "CNetworkedIKProceduralTargetContext size");
static_assert(sizeof(interactions_data_t) == 112, "interactions_data_t size");
static_assert(sizeof(handposepair_t) == 232, "handposepair_t size");

template <typename VecT, typename ElemT>
class CSchemaUtlVectorManipulator {
public:
    virtual void RemoveMultiple(void* pVector, int nIndex, int nCount) {
        static_cast<VecT*>(pVector)->RemoveMultiple(nIndex, nCount);
    }
};

template class CSchemaUtlVectorManipulator<CUtlVector<uint8_t>, uint8_t>;
template class CSchemaUtlVectorManipulator<CUtlVector<uint16_t>, uint16_t>;
template class CSchemaUtlVectorManipulator<CUtlVector<uint32_t>, uint32_t>;
template class CSchemaUtlVectorManipulator<CUtlVector<CUtlSymbolLarge>, CUtlSymbolLarge>;
template class CSchemaUtlVectorManipulator<CUtlVector<Vector>, Vector>;
template class CSchemaUtlVectorManipulator<CUtlVector<Quaternion>, Quaternion>;
template class CSchemaUtlVectorManipulator<CUtlVector<Relationship_t>, Relationship_t>;
template class CSchemaUtlVectorManipulator<CUtlVector<ResponseContext_t>, ResponseContext_t>;
template class CSchemaUtlVectorManipulator<CUtlVector<thinkfunc_t>, thinkfunc_t>;
template class CSchemaUtlVectorManipulator<CUtlVector<ragdollelement_t>, ragdollelement_t>;
template class CSchemaUtlVectorManipulator<CUtlVector<matrix3x4a_t>, matrix3x4a_t>;
template class CSchemaUtlVectorManipulator<CUtlVector<lerpdata_t>, lerpdata_t>;
template class CSchemaUtlVectorManipulator<CUtlVector<CNetworkedIKProceduralTargetContext>, CNetworkedIKProceduralTargetContext>;
template class CSchemaUtlVectorManipulator<CUtlVector<interactions_data_t>, interactions_data_t>;
template class CSchemaUtlVectorManipulator<CUtlVector<handposepair_t>, handposepair_t>;
