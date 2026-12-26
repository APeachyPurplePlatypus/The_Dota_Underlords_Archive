// src: RTTI (.?AV?$CAnimTagListenerHelper@V<Tag>@@@@ in client.dll & server.dll, 5x2 = 10 rows / 1,620 B).
// Reconstructed Source 2 CAnimTagListenerHelper<T> scalar deleting destructors:
//   IParticleAnimTag:          client.dll:0x0870f0 / server.dll:0x4348d0 (162 B x2)
//   IClothSettingsAnimTag:     client.dll:0x0871a0 / server.dll:0x434a40 (162 B x2)
//   ISequenceFinishedAnimTag:  client.dll:0x60beb0 / server.dll:0x721a60 (162 B x2)
//   IPostGraphIKChainBlendTag: client.dll:0x79e320 / server.dll:0x7aca10 (162 B x2)
//   IPostGraphIKTag:           client.dll:0x79e490 / server.dll:0x7acb80 (162 B x2)

#include "source2/anim_tag_listener_helper.h"

template <> CAnimTagListenerHelper<IParticleAnimTag>::CAnimTagListenerHelper() : m_Delegate{} {}
template <> CAnimTagListenerHelper<IClothSettingsAnimTag>::CAnimTagListenerHelper() : m_Delegate{} {}
template <> CAnimTagListenerHelper<ISequenceFinishedAnimTag>::CAnimTagListenerHelper() : m_Delegate{} {}
template <> CAnimTagListenerHelper<IPostGraphIKChainBlendTag>::CAnimTagListenerHelper() : m_Delegate{} {}
template <> CAnimTagListenerHelper<IPostGraphIKTag>::CAnimTagListenerHelper() : m_Delegate{} {}
