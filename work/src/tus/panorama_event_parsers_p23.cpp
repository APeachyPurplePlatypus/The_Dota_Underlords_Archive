// Reconstructed Source 2 Translation Unit: panorama_event_parsers_p23.cpp
// src: client.dll:0xb03600, 0xb2bfe0, 0xb2c030, 0xb2c1a0,
//      0xb7edd0, 0xbb20d0.
// Canonical recipe: area=panorama (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/panorama_event_parsers_p23.h"

namespace panorama {

void* BuildUIEventDesc_OpenFileForEdit(void* pOutDesc, void* pMeta) {
    const char* aArgs[4] = { "string", "int32", "int32", "int32" };
    RegisterScrollEventDescriptor(pOutDesc, aArgs, 4, pMeta);
    return pOutDesc;
}

void* BuildUIEventDesc_DragScrollEnd(void* pOutDesc, void* pMeta) {
    const char* aArgs[4] = { "int32", "int32", "float", "float" };
    RegisterScrollEventDescriptor(pOutDesc, aArgs, 4, pMeta);
    return pOutDesc;
}

void* BuildUIEventDesc_DragScrollMouseMove(void* pOutDesc, void* pMeta) {
    const char* aArgs[4] = { "int32", "int32", "int32", "int32" };
    RegisterScrollEventDescriptor(pOutDesc, aArgs, 4, pMeta);
    return pOutDesc;
}

void* BuildUIEventDesc_SymbolUInt3(void* pOutDesc, void* pMeta) {
    const char* aArgs[4] = { typeid(CPanoramaSymbol).name(), "uint32", "uint32", "uint32" };
    RegisterScrollEventDescriptor(pOutDesc, aArgs, 4, pMeta);
    return pOutDesc;
}

void* BuildUIEventDesc_HMTLThumbNailImage(void* pOutDesc, void* pMeta) {
    const char* aArgs[4] = { "int32", typeid(CUtlBuffer).name(), "uint32", "uint32" };
    RegisterScrollEventDescriptor(pOutDesc, aArgs, 4, pMeta);
    return pOutDesc;
}

void* BuildUIEventDesc_VideoPlayerInitAudio(void* pOutDesc, void* pMeta) {
    const char* aArgs[3] = { typeid(IVideoPlayerAudioRenderer).name(), "int32", "int32" };
    RegisterScrollEventDescriptor(pOutDesc, aArgs, 3, pMeta);
    return pOutDesc;
}

} // namespace panorama
