#pragma once
// src: disasm server.dll:0xb12210 (both constructors), 0xb0fbf0 (the parser of the tangents), 0xb0f280 (the bezier index of an
//      added sample); public Source SDK expressionsample.h CExpressionSample. guess: the names that are not in the public SDK

#include <stdint.h>

class CUtlString;

struct BezierTangents_t {
    BezierTangents_t() {
        m_flInSlope = 0.0f;
        m_flOutSlope = 0.0f;
        m_flInWeight = 0.1f;
        m_flOutWeight = 0.1f;
        m_bUnified = m_bUnweighted = true;
    }
    bool Parse(const CUtlString& text); // src: server.dll:0xb0fbf0

    float m_flInSlope;   // +0x00
    float m_flInWeight;  // +0x04
    float m_flOutSlope;  // +0x08
    float m_flOutWeight; // +0x0c
    bool m_bUnified;     // +0x10
    bool m_bUnweighted;  // +0x11
};
static_assert(sizeof(BezierTangents_t) == 0x14, "BezierTangents_t size");

struct CurveSample_t {
    enum { NO_BEZIER = -1 };

    CurveSample_t(float flTime, float flValue)
        : m_flTime(flTime), m_flValue(flValue), m_nCurveType(0), m_nBezier(NO_BEZIER), m_bSelected(0) {}
    CurveSample_t(const CurveSample_t& other)
        : m_flTime(other.m_flTime), m_flValue(other.m_flValue), m_nCurveType(other.m_nCurveType), m_nBezier(other.m_nBezier),
          m_bSelected(other.m_bSelected) {}

    float m_flTime;          // +0x00
    float m_flValue;         // +0x04
    uint16_t m_nCurveType;   // +0x08
    int16_t m_nBezier : 15;  // +0x0a index into the bezier tangents of the curve
    int16_t m_bSelected : 1; // +0x0a bit 15
};
static_assert(sizeof(CurveSample_t) == 0xc, "CurveSample_t size");
