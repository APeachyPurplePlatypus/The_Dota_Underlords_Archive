// src: RTTI (.?AVC_PointWorldText@@ in client.dll:0x87b700)
// Reconstructed C_PointWorldText compiler-implicit scalar deleting destructor.

#include "../../include/source2/client_point_world_text.h"

namespace PointWorldTextVtable {
template <typename T>
T* Emit() {
    return new T;
}
template C_PointWorldText* Emit<C_PointWorldText>();
} // namespace PointWorldTextVtable
