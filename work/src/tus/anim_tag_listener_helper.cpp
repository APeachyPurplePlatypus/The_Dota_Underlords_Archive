// src: RTTI (5x CAnimTagListenerHelper<T> 2-DLL open twins = 10 rows / 1,780 B:
//            server.dll:0x721b10/client.dll:0x60bca0, 0x7acc30/0x79e540, 0x7acac0/0x79e3d0,
//            0x434af0/0x086e80, 0x434980/0x086dc0).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, /d2OptimizeMagicStatics-).

#include "source2/anim_tag_listener_helper.h"

template class CAnimTagListenerHelper<ISequenceFinishedAnimTag>;
template class CAnimTagListenerHelper<IPostGraphIKTag>;
template class CAnimTagListenerHelper<IPostGraphIKChainBlendTag>;
template class CAnimTagListenerHelper<IClothSettingsAnimTag>;
template class CAnimTagListenerHelper<IParticleAnimTag>;
