#pragma once
// src: RTTI (.?AVCPanoramaSymbol@panorama@@, .?AVCUtlBuffer@@,
//            .?AVIVideoPlayerAudioRenderer@panorama@@ in client.dll);
//      str "string", "int32", "uint32", "float";
//      verified against client.dll:0xb03600, 0xb2bfe0, 0xb2c030, 0xb2c1a0,
//                       0xb7edd0, 0xbb20d0.
// Standalone Source 2 Panorama UI event argument-type descriptors header
// (reads frozen panorama_panel2d.h, panorama_style_helpers_p20.h, and tier1/utlbuffer.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <typeinfo>

#include "source2/panorama_panel2d.h"
#include "source2/panorama_style_helpers_p20.h"
#include "source2/tier1/utlbuffer.h"

namespace panorama {

class IVideoPlayerAudioRenderer {
public:
    virtual ~IVideoPlayerAudioRenderer();
};

void* BuildUIEventDesc_OpenFileForEdit(void* pOutDesc, void* pMeta);     // 71 B
void* BuildUIEventDesc_DragScrollEnd(void* pOutDesc, void* pMeta);       // 71 B
void* BuildUIEventDesc_DragScrollMouseMove(void* pOutDesc, void* pMeta); // 64 B
void* BuildUIEventDesc_SymbolUInt3(void* pOutDesc, void* pMeta);         // 98 B
void* BuildUIEventDesc_HMTLThumbNailImage(void* pOutDesc, void* pMeta);  // 105 B
void* BuildUIEventDesc_VideoPlayerInitAudio(void* pOutDesc, void* pMeta);// 93 B

} // namespace panorama
