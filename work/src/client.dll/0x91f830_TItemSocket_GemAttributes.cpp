// src: RTTI .?AV?$TItemSocket@VCProtoItemSocket_*@@@@ (vtable slots 24 and 26),
//      str "gem quality" (0xeb5a90), str "gem not removable" (0xeaf3e0)
// TItemSocket<TProto> gem attribute queries, one real instantiation per socket proto type.
//   GetGemQuality (slot 24, 326 B each; each instantiation has its own function-local handle):
//     client.dll 0x923a80 Empty, 0x923bd0 Strange, 0x923d20 Spectator, 0x923e70 AssetModifier,
//                0x923fc0 Effect, 0x924110 Color, 0x924740 Autograph
//     server.dll 0x9cc380, 0x9cc4d0, 0x9cc620, 0x9cc770, 0x9cc8c0, 0x9cca10, 0x9cd040 (same order)
//   IsGemNotRemovable (slot 26, 358 B): the seven instantiations are one folded function,
//     client.dll 0x91f830 / server.dll 0x9c9540 (shared handle in IsGemDefNotRemovable).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast
//         + /I work/protos/gen (generated econ_gcmessages.pb.h).

#include "include/w180_item_socket.h"

template int TItemSocket<CProtoItemSocket_Empty>::GetGemQuality() const;
template int TItemSocket<CProtoItemSocket_Strange>::GetGemQuality() const;
template int TItemSocket<CProtoItemSocket_Spectator>::GetGemQuality() const;
template int TItemSocket<CProtoItemSocket_AssetModifier>::GetGemQuality() const;
template int TItemSocket<CProtoItemSocket_Effect>::GetGemQuality() const;
template int TItemSocket<CProtoItemSocket_Color>::GetGemQuality() const;
template int TItemSocket<CProtoItemSocket_Autograph>::GetGemQuality() const;

template bool TItemSocket<CProtoItemSocket_Empty>::IsGemNotRemovable() const;
