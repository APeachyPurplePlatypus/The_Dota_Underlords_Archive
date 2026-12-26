// src: guess - destructor deleting 13 heap-allocated trivial CUtlVector pointers (host.dll:0x1bdf70, 1439 B)
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).
#include "source2/tier1/utlvector.h"

struct CDACUnitVectorGroup {
    CUtlVector<int>* m_pVec00;
    CUtlVector<int>* m_pVec08;
    CUtlVector<int>* m_pVec10;
    CUtlVector<int>* m_pVec18;
    CUtlVector<int>* m_pVec20;
    CUtlVector<int>* m_pVec28;
    CUtlVector<int>* m_pVec30;
    CUtlVector<int>* m_pVec38;
    CUtlVector<int>* m_pVec40;
    CUtlVector<int>* m_pVec48;
    CUtlVector<int>* m_pVec50;
    CUtlVector<int>* m_pVec58;
    CUtlVector<int>* m_pVec60;

    ~CDACUnitVectorGroup();
};
static_assert(sizeof(CDACUnitVectorGroup) == 0x68, "CDACUnitVectorGroup size");

CDACUnitVectorGroup::~CDACUnitVectorGroup() {
    delete m_pVec00;
    delete m_pVec08;
    delete m_pVec10;
    delete m_pVec18;
    delete m_pVec20;
    delete m_pVec28;
    delete m_pVec30;
    delete m_pVec38;
    delete m_pVec40;
    delete m_pVec48;
    delete m_pVec50;
    delete m_pVec58;
    delete m_pVec60;
}
