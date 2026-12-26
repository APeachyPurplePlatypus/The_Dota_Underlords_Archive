// src: public Source SDK 2013 game/shared/gamemovement.cpp CreateStuckTable; called by CGameMovement::CheckStuck
//      (client.dll:0x85d6e7), offsets table client.dll:0x10be210.
#include <string.h>
#include "../../include/source2/client_gamemovement.h"

extern Vector rgv3tStuckTable[54]; // src: client.dll:0x10be210

void CreateStuckTable()
{
    float x, y, z;
    int idx;
    int i;
    float zi[3];
    static int firsttime = 1;

    if (!firsttime)
        return;

    firsttime = 0;

    memset(rgv3tStuckTable, 0, sizeof(rgv3tStuckTable));

    idx = 0;
    // Little Moves.
    x = y = 0;
    // Z moves
    for (z = -0.125; z <= 0.125; z += 0.125) {
        rgv3tStuckTable[idx][0] = x;
        rgv3tStuckTable[idx][1] = y;
        rgv3tStuckTable[idx][2] = z;
        idx++;
    }
    x = z = 0;
    // Y moves
    for (y = -0.125; y <= 0.125; y += 0.125) {
        rgv3tStuckTable[idx][0] = x;
        rgv3tStuckTable[idx][1] = y;
        rgv3tStuckTable[idx][2] = z;
        idx++;
    }
    y = z = 0;
    // X moves
    for (x = -0.125; x <= 0.125; x += 0.125) {
        rgv3tStuckTable[idx][0] = x;
        rgv3tStuckTable[idx][1] = y;
        rgv3tStuckTable[idx][2] = z;
        idx++;
    }

    // Remaining multi axis nudges.
    for (x = -0.125; x <= 0.125; x += 0.250) {
        for (y = -0.125; y <= 0.125; y += 0.250) {
            for (z = -0.125; z <= 0.125; z += 0.250) {
                rgv3tStuckTable[idx][0] = x;
                rgv3tStuckTable[idx][1] = y;
                rgv3tStuckTable[idx][2] = z;
                idx++;
            }
        }
    }

    // Big Moves.
    x = y = 0;
    zi[0] = 0.0f;
    zi[1] = 1.0f;
    zi[2] = 6.0f;

    for (i = 0; i < 3; i++) {
        // Z moves
        z = zi[i];
        rgv3tStuckTable[idx][0] = x;
        rgv3tStuckTable[idx][1] = y;
        rgv3tStuckTable[idx][2] = z;
        idx++;
    }

    x = z = 0;

    // Y moves
    for (y = -2.0f; y <= 2.0f; y += 2.0) {
        rgv3tStuckTable[idx][0] = x;
        rgv3tStuckTable[idx][1] = y;
        rgv3tStuckTable[idx][2] = z;
        idx++;
    }
    y = z = 0;
    // X moves
    for (x = -2.0f; x <= 2.0f; x += 2.0f) {
        rgv3tStuckTable[idx][0] = x;
        rgv3tStuckTable[idx][1] = y;
        rgv3tStuckTable[idx][2] = z;
        idx++;
    }

    // Remaining multi axis nudges.
    for (i = 0; i < 3; i++) {
        z = zi[i];

        for (x = -2.0f; x <= 2.0f; x += 2.0f) {
            for (y = -2.0f; y <= 2.0f; y += 2.0) {
                rgv3tStuckTable[idx][0] = x;
                rgv3tStuckTable[idx][1] = y;
                rgv3tStuckTable[idx][2] = z;
                idx++;
            }
        }
    }
}
