// src: server.dll:0x988780, client.dll:0x8a2e10 (ReadUsercmd)
// Source 2 delta-compressed CUserCmd deserialization from bitbuffer.

#include "../../include/source2/usercmd_bitbuf.h"

void ReadUsercmd(bf_read* pBuf, CUserCmdData* pMove, CUserCmdData* pFrom) {
    *pMove = *pFrom;

    if (pBuf->ReadOneBit()) {
        pMove->m_nCommandNumber = static_cast<int>(pBuf->ReadVarInt64());
    } else {
        pMove->m_nCommandNumber = pFrom->m_nCommandNumber + 1;
    }

    if (pBuf->ReadOneBit()) {
        pMove->m_nTickCount = static_cast<int>(pBuf->ReadVarInt64());
    } else {
        pMove->m_nTickCount = pFrom->m_nTickCount + 1;
    }

    if (pBuf->ReadOneBit()) {
        pMove->m_flViewAnglePitch = pBuf->ReadBitFloat();
    }
    if (pBuf->ReadOneBit()) {
        pMove->m_flViewAngleYaw = pBuf->ReadBitFloat();
    }
    if (pBuf->ReadOneBit()) {
        pMove->m_flViewAngleRoll = pBuf->ReadBitFloat();
    }
    if (pBuf->ReadOneBit()) {
        pMove->m_flForwardMove = pBuf->ReadBitFloat();
    }
    if (pBuf->ReadOneBit()) {
        pMove->m_flSideMove = pBuf->ReadBitFloat();
    }
    if (pBuf->ReadOneBit()) {
        pMove->m_flUpMove = pBuf->ReadBitFloat();
    }
    if (pBuf->ReadOneBit()) {
        pMove->m_nButtons = pBuf->ReadVarInt64();
    }
    if (pBuf->ReadOneBit()) {
        pMove->m_nImpulse = static_cast<uint8_t>(pBuf->ReadVarInt64());
    }

    if (pBuf->ReadOneBit()) {
        pMove->m_nWeaponSelect = static_cast<int>(pBuf->ReadVarInt64());
        if (pBuf->ReadOneBit()) {
            pMove->m_nWeaponSubType = static_cast<int>(pBuf->ReadVarInt64());
        }
    }

    pMove->m_nRandomSeed = static_cast<int>(MD5_PseudoRandom(static_cast<unsigned int>(pMove->m_nCommandNumber)) & 0x7fffffffu);

    if (pBuf->ReadOneBit()) {
        pMove->m_nMouseDx = static_cast<int16_t>(pBuf->ReadVarInt64());
    }
    if (pBuf->ReadOneBit()) {
        pMove->m_nMouseDy = static_cast<int16_t>(pBuf->ReadVarInt64());
    }
}
