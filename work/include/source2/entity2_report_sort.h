#pragma once
// src: server.dll:0xb2f46b (str "Top-%u "), server.dll:0xb1bad0, client.dll:0xa4a0d0
// Source 2 entity2 report entry descending count sort (std::sort on EntityReportEntry_t).

#include <stddef.h>
#include <stdint.h>

struct EntityReportEntry_t {
    int32_t m_nCount;          // +0x00
    int32_t m_nCategoryOrPad;  // +0x04
    const char* m_pszName;     // +0x08
};
static_assert(sizeof(EntityReportEntry_t) == 0x10, "EntityReportEntry_t size");

struct EntityReportCountGreater {
    bool operator()(const EntityReportEntry_t& a, const EntityReportEntry_t& b) const {
        return a.m_nCount > b.m_nCount;
    }
};

void SortEntityReportEntries(EntityReportEntry_t* pFirst, EntityReportEntry_t* pLast);
