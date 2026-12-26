#pragma once
// src: disasm server.dll:0xb0f280 / client.dll:0xa43a50 (173 B x2, CCurveSampleData::AddSample).
// Standalone Source 2 choreography curve sample data header (0 ODR, reads no frozen headers).

#include <stddef.h>
#include <stdint.h>

void* operator new(size_t nSize); // src: server.dll:0x993470

struct CurveSamplePoint_t {
    float m_flTime;          // +0x00
    float m_flValue;         // +0x04
    uint16_t m_nCurveType;   // +0x08
    int16_t m_nEdgeIndex:15; // +0x0a bits 0..14
    int16_t m_bSelected:1;   // +0x0a bit 15
};
static_assert(sizeof(CurveSamplePoint_t) == 12, "CurveSamplePoint_t size");

struct CurveEdgeControl_t {
    float m_flLeftTime;   // +0x00
    float m_flLeftValue;  // +0x04
    float m_flRightTime;  // +0x08
    float m_flRightValue; // +0x0c
};
static_assert(sizeof(CurveEdgeControl_t) == 0x10, "CurveEdgeControl_t size");

struct CurveSampleVector_t {
    int32_t m_nCount;            // +0x00
    uint32_t m_nPad04;           // +0x04
    CurveSamplePoint_t* m_pData; // +0x08
    int32_t m_nAllocCount;       // +0x10
    int32_t m_nGrowSize;         // +0x14

    int32_t AddToTail(const CurveSamplePoint_t& pt); // src: server.dll:0xb0cc20
};
static_assert(offsetof(CurveSampleVector_t, m_pData) == 0x08, "CurveSampleVector_t::m_pData offset");

struct CurveEdgeVector_t {
    int32_t m_nCount;              // +0x00
    uint32_t m_nPad04;             // +0x04
    CurveEdgeControl_t* m_pMemory; // +0x08
    int32_t m_nAllocCount;         // +0x10
    int32_t m_nGrowSize;           // +0x14

    CurveEdgeVector_t() : m_nCount(0), m_pMemory(nullptr), m_nAllocCount(0), m_nGrowSize(0) {}

    int32_t AddToTail(const CurveEdgeControl_t& ctrl); // src: server.dll:0xb0f330
};
static_assert(sizeof(CurveEdgeVector_t) == 0x18, "CurveEdgeVector_t size");

class CCurveSampleData {
public:
    virtual ~CCurveSampleData();
    int32_t AddSample(const CurveSamplePoint_t& pt, const CurveEdgeControl_t* pEdge);

    CurveSampleVector_t m_Samples;  // +0x08..+0x20
    float m_flDefaultValue;         // +0x20
    float m_flMinValue;             // +0x24
    float m_flMaxValue;             // +0x28
    uint32_t m_nCurveFlags;         // +0x2c
    void* m_pLeftEdgeInfo;          // +0x30
    void* m_pRightEdgeInfo;         // +0x38
    CurveEdgeVector_t* m_pEdgeList; // +0x40
};
static_assert(offsetof(CCurveSampleData, m_Samples) == 0x08, "CCurveSampleData::m_Samples offset");
static_assert(offsetof(CCurveSampleData, m_pEdgeList) == 0x40, "CCurveSampleData::m_pEdgeList offset");
