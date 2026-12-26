// src: RTTI .?AV?$_Func_class@_NPEBVCNavArea@@@std@@; server.dll:0x44da20 (296 B, 3 chunks)
//      Called by CNavVolume::operator= (0x44d5d0), CNavVolumeMarkupVolume ops (0x44d320),
//      and CNavVolumeBreadthFirstSearch ops (0x44d680).
#define GAME_DLL
#include <functional>

class CNavArea;

void NavAreaFilterSwap(std::function<bool(const CNavArea*)>& a, std::function<bool(const CNavArea*)>& b) {
    a.swap(b);
}
