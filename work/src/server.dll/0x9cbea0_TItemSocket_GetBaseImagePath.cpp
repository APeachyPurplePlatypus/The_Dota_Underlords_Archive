// src: RTTI (.?AV?$TItemSocket@VCProtoItemSocket_Color@@@@,
//            .?AV?$TItemSocket@VCProtoItemSocket_Autograph@@@@,
//            .?AV?$TItemSocket@VCProtoItemSocket_Empty@@@@);
//      called by CItemSocket_Strange::GetImagePath (server.dll:0x9bebf0, client.dll:0x9171a0) and
//      CItemSocket_Spectator::GetImagePath (server.dll:0x9bed00, client.dll:0x9172b0);
//      server.dll:0x9cbea0 (414 B, 3 chunks), server.dll:0x9ccb60 (414 B, 3 chunks),
//      client.dll:0x9235a0 (414 B, 3 chunks), client.dll:0x924260 (414 B, 3 chunks).
// Canonical recipe: game area (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast
//                   /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/econ_attribute_socket.h"
#include "source2/econ_item_socket_empty_g10.h"
#include "source2/econ_item_def.h"
#include "source2/econ_item_schema.h"
#include "source2/econ_item_system.h"
#include "econ_gcmessages.pb.h"

template <class T>
class TItemSocket : public IItemSocket {
public:
    virtual void GetBaseImagePath(SocketDescString* pOutImage, SocketDescString* pOutOverlay) const override;

    T m_Proto;
};

// src: guess - IItemSocket vtable slot 9 (server.dll:0x9cbea0, 0x9ccb60; client.dll:0x9235a0, 0x924260)
template <class T>
void TItemSocket<T>::GetBaseImagePath(SocketDescString* pOutImage, SocketDescString* pOutOverlay) const {
    uint32_t unGemDefIndex = m_Proto.socket().gem_def_index();
    if (unGemDefIndex != 0) {
        const CEconItemDefinition* pItemDef = ItemSystem()->GetItemSchema()->GetItemDefinition(unGemDefIndex, false);
        if (pItemDef) {
            pOutImage->Set(pItemDef->GetInventoryImage());
            pOutOverlay->Set(pItemDef->m_sInventoryImageOverlay.m_pString);
            return;
        }
    }
    pOutImage->Set("");
    pOutOverlay->Set("");
}

template void TItemSocket<CProtoItemSocket_Color>::GetBaseImagePath(SocketDescString*, SocketDescString*) const;
template void TItemSocket<CProtoItemSocket_Autograph>::GetBaseImagePath(SocketDescString*, SocketDescString*) const;
