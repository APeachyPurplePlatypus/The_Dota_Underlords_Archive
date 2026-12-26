#pragma once
// src: schema CInterpolatedValue (server.dll / client.dll, sizeof 0x14: m_flStartTime, m_flEndTime, m_flStartValue,
//      m_flEndValue, m_nInterpType); public SDK game/shared/interpolatortypes.h / util_shared.h CInterpolatedValue
//      (default constructor zeroes the five members; schema class ops client.dll:0x30ea90).
#include <stddef.h>
#include <stdint.h>

class CInterpolatedValue {
public:
    CInterpolatedValue() : m_flStartTime(0.0f), m_flEndTime(0.0f), m_flStartValue(0.0f), m_flEndValue(0.0f), m_nInterpType(0) {}

    float m_flStartTime;   // +0x00
    float m_flEndTime;     // +0x04
    float m_flStartValue;  // +0x08
    float m_flEndValue;    // +0x0c
    int32_t m_nInterpType; // +0x10
};
static_assert(sizeof(CInterpolatedValue) == 0x14, "CInterpolatedValue size");
