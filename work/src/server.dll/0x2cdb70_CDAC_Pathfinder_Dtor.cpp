// src: RTTI (`.?AVCDAC_Pathfinder@@`, `.?AVIGameSystem@@`) - CDAC_Pathfinder destructor deleting 8x8 grid of 0x38B entries and HashMapLeanBufOwner_t at +0x318 (1 chunk, 232 B)
//   server.dll @ 0x2cdb70 (232B)
#include "source2/tier1/utlvector.h"

struct PathfinderCell_t {
    uint64_t m_nodeData[4];
    CUtlVector<uint64_t> m_vecLinks;
};

static_assert(sizeof(PathfinderCell_t) == 0x38, "PathfinderCell_t size");

struct HashMapLeanBufOwner_t {
    uint8_t m_state[0x60];
    ~HashMapLeanBufOwner_t();
};

class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class CDAC_Pathfinder : public IGameSystem {
public:
    virtual ~CDAC_Pathfinder();

    uint64_t m_u08[2];                      // +0x08..+0x18
    PathfinderCell_t* m_cells[8][8];        // +0x18..+0x218
    uint64_t m_work[0x20];                  // +0x218..+0x318
    HashMapLeanBufOwner_t m_owner;          // +0x318
};

CDAC_Pathfinder::~CDAC_Pathfinder() {
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            delete m_cells[i][j];
        }
    }
}

static_assert(offsetof(CDAC_Pathfinder, m_cells) == 0x18, "m_cells offset");
static_assert(offsetof(CDAC_Pathfinder, m_owner) == 0x318, "m_owner offset");
