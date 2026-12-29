#pragma once
// src: RTTI (.?AVCAnimGraphSaveRestoreOps@@ in client.dll:0x5e2c80)
// Canonical Source 2 CAnimGraphSaveRestoreOps header (standalone, 0 overlap with frozen headers).

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "studio_sequence.h"
#include "tier1/utlvector.h"

struct CTransform; // mathlib/transform_simd.h
class Vector;

// guess: name; 0x10-byte active-sequence record returned by IAnimGraphSavePrimary::GetActiveSequences (+0xc8)
struct CAnimGraphActiveSequence {
    HSequence m_hSequence; // +0x00 (passed to CStudioHdr::GetSequenceBounds)
    float m_flCycle;       // +0x04 guess: name
    float m_flPrevCycle;   // +0x08 guess: name
    float m_flWeight;      // +0x0c guess: name
};
static_assert(sizeof(CAnimGraphActiveSequence) == 0x10, "CAnimGraphActiveSequence size");

// src: server.dll:0x3f1430..0x3f15bf, client.dll:0x2b1810..0x2b199f (save_animgraph_recording);
//      ref-counted recorder object returned by IAnimGraphSavePrimary slot 41 (+0x148).
//      guess: class and uncalled slot names.
class IAnimGraphRecorder {
public:
    virtual ~IAnimGraphRecorder() {}           // slot 0 (+0x00): deleting destructor on Release() == 0
    virtual void StartRecording() = 0;         // slot 1 (+0x08): guess: uncalled vtable slot before IsRecording
    virtual void StopRecording() = 0;          // slot 2 (+0x10): guess: uncalled vtable slot before IsRecording
    virtual void ResetRecording() = 0;         // slot 3 (+0x18): guess: uncalled vtable slot before IsRecording
    virtual bool IsRecording() const = 0;      // slot 4 (+0x20): src: server.dll:0x3f1447, client.dll:0x2b1827

    // volatile: atomic reference count modified via _InterlockedIncrement / _InterlockedExchangeAdd
    volatile long m_nRefCount;                 // +0x08

    void AddRef() { _InterlockedIncrement(&m_nRefCount); }
    int Release() {
        int nRefs = _InterlockedDecrement(&m_nRefCount);
        if (nRefs == 0)
            delete this;
        return nRefs;
    }
};
static_assert(offsetof(IAnimGraphRecorder, m_nRefCount) == 0x08, "IAnimGraphRecorder::m_nRefCount");

// src: server.dll:0x3f1510..0x3f15bf, client.dll:0x2b18f0..0x2b199f (public SDK CRefPtr<T> copy/assign semantics).
//      guess: class name.
class CAnimGraphRecorderRef {
public:
    CAnimGraphRecorderRef() : m_pRecorder(nullptr) {}
    CAnimGraphRecorderRef(const CAnimGraphRecorderRef& other) : m_pRecorder(nullptr) {
        *this = other.m_pRecorder;
    }
    ~CAnimGraphRecorderRef() {
        if (m_pRecorder)
            m_pRecorder->Release();
    }
    CAnimGraphRecorderRef& operator=(IAnimGraphRecorder* pRecorder) {
        if (pRecorder) {
            pRecorder->AddRef();
            if (m_pRecorder)
                m_pRecorder->Release();
            m_pRecorder = pRecorder;
        }
        return *this;
    }
    IAnimGraphRecorder* operator->() const { return m_pRecorder; }
    IAnimGraphRecorder* Get() const { return m_pRecorder; }
    explicit operator bool() const { return m_pRecorder != nullptr; }

private:
    IAnimGraphRecorder* m_pRecorder;
};

// What a graph is told about its entity. guess: names
class IAnimGraphEntityState {
public:
    virtual void v00();
    virtual void SetWorldTransform(const CTransform& transform); // slot 1 (+0x08); server.dll:0x6f8ca7, 0x6f2fbe
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void SetLookTarget(const Vector& vecTarget); // slot 20 (+0xa0); server.dll:0x6f64b0
};

class IAnimGraphSavePrimary {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void Update(float flTime, bool bUnknown, float flTickInterval); // slot 12 (+0x60) guess: name; server.dll:0x6f308d
    virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual void Refresh(int nUnknown1, int nUnknown2, uint8_t nUnknown3); // slot 17 (+0x88) guess: name; server.dll:0x7b608b passes 0, 0, 255
    virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24();
    virtual const CUtlVector<CAnimGraphActiveSequence>& GetActiveSequences() const; // slot 25 (+0xc8) guess: name; server.dll:0x6fe142, client.dll:0x5f8ef2
    virtual void v26(); virtual void v27();
    virtual void v28();
    virtual class IAnimTagManager* GetTagManager(); // slot 29 (+0xe8) guess: name; server.dll:0x6fef73, 0x78a9e1
    virtual void v30();
    virtual IAnimGraphEntityState* GetEntityState(); // slot 31 (+0xf8) guess: name; server.dll:0x6f8c96, 0x6f2fad, 0x6f6506
   
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40();
    virtual CAnimGraphRecorderRef GetRecorder(); // slot 41 (+0x148) src: server.dll:0x3f1430, client.dll:0x2b1810; guess: name
    virtual void v42(); virtual void v43();
    virtual void v44();
    virtual void RestoreGraph(void* pRestore); // slot 45 (+0x168)
    virtual void v46(); virtual void v47();
    virtual void RestoreForPrediction(int nFlags, bool b); // slot 48 (+0x180) guess: name; client.dll:0x7cc8d5
    virtual void SaveForPrediction(int nFlags);            // slot 49 (+0x188) guess: name; client.dll:0x7cc058
    virtual void ResetForPrediction();                     // slot 50 (+0x190) guess: name; client.dll:0x7cc6e9
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58();
    virtual void v59(); virtual void v60();
    virtual class IChoreoAnimNodeInstance* FindNodeByTypeID(unsigned int nTypeID); // slot 61 (+0x1e8) guess: name; server.dll:0x7e7390, 0x7e748c
};

class IAnimGraphRefCounted {
public:
    virtual ~IAnimGraphRefCounted() {} // slot 0 (+0x00)
    // volatile: atomic reference count modified via _InterlockedIncrement / _InterlockedExchangeAdd (client.dll:0x5e2c91)
    volatile long m_nRefCount;         // +0x08 (within secondary base -> +0x10 in derived)

    // public Source SDK tier1/refcount.h
    void AddRef() { _InterlockedIncrement(&m_nRefCount); }
    int Release() {
        int nRefs = _InterlockedDecrement(&m_nRefCount);
        if (nRefs == 0)
            delete this;
        return nRefs;
    }
};

class CAnimGraphSaveableInstance : public IAnimGraphSavePrimary, public IAnimGraphRefCounted {
public:
};
static_assert(offsetof(CAnimGraphSaveableInstance, m_nRefCount) == 0x10, "CAnimGraphSaveableInstance::m_nRefCount");

// Holds a counted reference to the graph while it is used. guess: name
class CAnimGraphInstanceRef {
public:
    explicit CAnimGraphInstanceRef(CAnimGraphSaveableInstance* pGraph) : m_pGraph(nullptr) {
        if (pGraph) {
            pGraph->AddRef();
            m_pGraph = pGraph;
        }
    }
    ~CAnimGraphInstanceRef() {
        if (m_pGraph)
            m_pGraph->Release();
    }
    CAnimGraphInstanceRef(const CAnimGraphInstanceRef&) = delete;
    CAnimGraphInstanceRef& operator=(const CAnimGraphInstanceRef&) = delete;
    CAnimGraphSaveableInstance* operator->() const { return m_pGraph; }
    CAnimGraphSaveableInstance* Get() const { return m_pGraph; }
    explicit operator bool() const { return m_pGraph != nullptr; }

private:
    CAnimGraphSaveableInstance* m_pGraph;
};

struct CAnimGraphFieldSlot {
    CAnimGraphSaveableInstance** m_ppGraph; // +0x00
};

class CAnimGraphSaveRestoreOps {
public:
    void Restore(const CAnimGraphFieldSlot* pSlot, void* pRestore); // src: client.dll:0x5e2c80
};
