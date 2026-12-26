// src: disasm (server.dll:0x81eb80, 72 B)
#include <cstdint>

struct Vector3_81eb80 {
    float x, y, z;
};

extern Vector3_81eb80 g_vecOriginA_81eb80;
extern Vector3_81eb80 g_vecOriginB_81eb80;

class CEntityMove_81eb80 {
public:
    void ApplyMove(Vector3_81eb80 vecA, Vector3_81eb80 vecB);
    void ResetMove();
};

void CEntityMove_81eb80::ResetMove() {
    ApplyMove(g_vecOriginA_81eb80, g_vecOriginB_81eb80);
}
