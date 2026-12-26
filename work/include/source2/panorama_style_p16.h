#pragma once
// Standalone Source 2 client panorama style property declarations (Phase 16 Track B).
// src: RTTI (.?AVCStylePropertyTransform3D@panorama@@, .?AVCStylePropertyTransformOrigin@panorama@@,
//            .?AVCStylePropertyExitSound@panorama@@, .?AVCStylePropertyForegroundColor@panorama@@,
//            .?AVCTransform3D@panorama@@ in client.dll);
//      verified against client.dll:0xb3de30 (292 B, 7ch, exact-refs), 0xb4c9f0 (454 B, 5ch),
//      0xb46470 (82 B, 1ch, exact-refs), 0xb49ea0 (172 B, 9ch), 0xb4d320 (177 B, 6ch),
//      0xb3d270 (169 B, 5ch), and 0xb4c790 (125 B, 3ch).
// Canonical recipe: area=panorama (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`;
//                   reads panorama_style_border.h, tier0_memalloc.h, tier1/utlvector.h read-only; 0 opaque filler).

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_memalloc.h"
#include "source2/panorama_style_border.h"
#include "source2/tier1/utlvector.h"
#include "source2/mathlib_vmatrix.h"

namespace panorama {

class IUIPanel;

// src: RTTI (.?AVCTransform3D@panorama@@, client.dll:0xcc3170 vtable, Clone at slot 3 +0x18)
class CTransform3D {
public:
    virtual ~CTransform3D() = 0;
    virtual void v01() = 0;
    virtual VMatrix GetTransformMatrix(float flParentWidth, float flParentHeight) const = 0; // slot 2 (+0x10) guess: name; client.dll:0xb52bb6
    virtual CTransform3D* Clone() const = 0; // slot 3 (+0x18)
    virtual void ApplyUIScale(const Vector& vecScale) = 0; // slot 4 (+0x20) guess: name; client.dll:0xb4cf90
};

// guess: names. The parts of a transform matrix, in the order of client.dll:0xbae440 and 0xbaebf0.
struct DecomposedMatrix_t {
    Vector m_vecTranslation; // +0x00
    Vector m_vecScale;       // +0x0c
    Vector m_vecSkew;        // +0x18
    Quaternion m_qRotation;  // +0x24
};
static_assert(sizeof(DecomposedMatrix_t) == 0x34, "DecomposedMatrix_t size");

void DecomposeTransformMatrix(DecomposedMatrix_t& parts, VMatrix matrix);            // src: client.dll:0xbae440 guess: name
VMatrix ComposeTransformMatrix(const DecomposedMatrix_t& parts);                     // src: client.dll:0xbaebf0 guess: name
VMatrix InterpolateTransformMatrix(VMatrix matFrom, VMatrix matTo, float flProgress); // src: client.dll:0xbaea40 guess: name

// src: client.dll:0xb3de30, 0xb4c9f0 (CUtlMemory variant with direct g_pMemAlloc->Free dtor & EnsureCapacity)
template <class T>
class CUtlMemoryFree : public CUtlMemory<T, int> {
public:
    ~CUtlMemoryFree() { PurgeDirect(); }

    void EnsureCapacityExact(int num) {
        if (this->m_nAllocationCount >= num)
            return;
        int nExt = this->m_nGrowSize & CUtlMemory<T, int>::EXTERNAL_FLAGS;
        if (nExt & ~CUtlMemory<T, int>::EXTERNAL_CONST_BUFFER_MARKER)
            return;
        this->m_pMemory = static_cast<T*>(UtlMemory_Realloc(
            this->m_pMemory, nExt == 0,
            static_cast<int64_t>(num) * sizeof(T),
            static_cast<int64_t>(this->m_nAllocationCount) * sizeof(T)));
        if (this->m_nGrowSize & CUtlMemory<T, int>::EXTERNAL_FLAGS) {
            this->m_nGrowSize &= CUtlMemory<T, int>::GROW_MASK;
        }
        this->m_nAllocationCount = num;
    }

    void PurgeDirect() {
        if (!this->IsExternallyAllocated()) {
            if (this->m_pMemory) {
                g_pMemAlloc->Free(this->m_pMemory);
                this->m_pMemory = nullptr;
            }
            this->m_nAllocationCount = 0;
        }
    }
};

// src: RTTI (.?AVCStylePropertyTransform3D@panorama@@, client.dll:0xcc4368 vtable, sizeof == 0x78)
class CStylePropertyTransform3D : public CStyleProperty {
public:
    CStylePropertyTransform3D() {}
    CStylePropertyTransform3D(const CStylePropertyTransform3D& other); // src: client.dll:0xb4e0c0
    ~CStylePropertyTransform3D() override;                 // src: client.dll:0xb3de30 (292 B, 7ch, exact-refs)
    void Merge(CStylePropertyTransform3D* pTarget) const;  // src: client.dll:0xb4c9f0 (454 B, 5ch)
    void Interpolate(IUIPanel* pPanel, const CStyleProperty* pTargetProperty, float flProgress); // src: client.dll:0xb4cbf0 (slot 3)
    void ApplyUIScale(const Vector& vecOldScale, const Vector& vecScale); // src: client.dll:0xb4cf90 (slot 10) guess: name
    VMatrix GetTransformMatrix(float flParentWidth, float flParentHeight) const; // src: client.dll:0xb52ad0 guess: name

    CUtlVector<CTransform3D*> m_vecTransforms;      // +0x10..+0x28
    mutable float m_flCachedWidth;                          // +0x28
    mutable float m_flCachedHeight;                         // +0x2c
    mutable bool m_bMatrixDirty;                            // +0x30
    mutable VMatrix m_CachedMatrix;                         // +0x34..+0x74
    bool m_bHasCachedMatrix;                        // +0x74
    bool m_bIsInterpolating;                        // +0x75
};
static_assert(offsetof(CStylePropertyTransform3D, m_vecTransforms) == 0x10, "CStylePropertyTransform3D::m_vecTransforms");
static_assert(offsetof(CStylePropertyTransform3D, m_bMatrixDirty) == 0x30, "CStylePropertyTransform3D::m_bMatrixDirty");
static_assert(offsetof(CStylePropertyTransform3D, m_CachedMatrix) == 0x34, "CStylePropertyTransform3D::m_CachedMatrix");
static_assert(offsetof(CStylePropertyTransform3D, m_bIsInterpolating) == 0x75, "CStylePropertyTransform3D::m_bIsInterpolating");
static_assert(sizeof(CStylePropertyTransform3D) == 0x78, "CStylePropertyTransform3D size");

// src: RTTI (.?AVCStylePropertyTransformOrigin@panorama@@, client.dll:0xcc88f8 vtable, sizeof == 0x28)
class CStylePropertyTransformOrigin : public CStyleProperty {
public:
    CStylePropertyTransformOrigin() {}
    explicit CStylePropertyTransformOrigin(CStyleSymbol eSym) : CStyleProperty(eSym) {}
    void Merge(CStylePropertyTransformOrigin* pTarget) const; // src: client.dll:0xb46470 (82 B, 1ch, exact-refs)
    void Interpolate(IUIPanel* pPanel, const CStyleProperty* pTargetProperty, float flProgress); // src: client.dll:0xb46530 (slot 3)

    CStyleLength m_X;       // +0x10
    CStyleLength m_Y;       // +0x18
    bool m_bParentRelative; // +0x20
};
static_assert(offsetof(CStylePropertyTransformOrigin, m_X) == 0x10, "CStylePropertyTransformOrigin::m_X");
static_assert(offsetof(CStylePropertyTransformOrigin, m_Y) == 0x18, "CStylePropertyTransformOrigin::m_Y");
static_assert(offsetof(CStylePropertyTransformOrigin, m_bParentRelative) == 0x20, "CStylePropertyTransformOrigin::m_bParentRelative");
static_assert(sizeof(CStylePropertyTransformOrigin) == 0x28, "CStylePropertyTransformOrigin size");

// src: client.dll:0xb49ea0, 0xb4d320 (CUtlString element inside style property string lists)
class CStyleUtlString {
public:
    CStyleUtlString() : m_pString(nullptr) {}
    CStyleUtlString(const CStyleUtlString& rhs) : m_pString(nullptr) {
        Set(rhs.Get());
    }

    const char* Get() const { return m_pString ? m_pString : ""; }
    void Set(const char* psz); // src: client.dll:0xbf7c40

    char* m_pString;
};
static_assert(sizeof(CStyleUtlString) == 0x08, "CStyleUtlString size");

// src: client.dll:0xb4d320 (CUtlVector<CUtlString>::AddVectorToTail, 177 B, 6ch)
class CStyleStringVector {
public:
    int Count() const { return m_Size; }
    void GrowVector(int nDelta);                             // src: client.dll:0x0c0370
    int AddVectorToTail(const CStyleStringVector& src);      // src: client.dll:0xb4d320 (177 B, 6ch)

    void CopyFrom(const CStyleStringVector& src) {
        int nSrcCount = src.m_Size;
        if (nSrcCount != 0) {
            GrowVector(nSrcCount);
            for (int i = 0; i < nSrcCount; ++i) {
                CopyConstruct(&m_pMemory[i], src.m_pMemory[i]);
            }
        }
    }

    int m_Size;               // +0x00
    CStyleUtlString* m_pMemory; // +0x08
    int m_nAllocationCount;   // +0x10
    int m_nGrowSize;          // +0x14
};
static_assert(sizeof(CStyleStringVector) == 0x18, "CStyleStringVector size");

// src: RTTI (.?AVCStylePropertyExitSound@panorama@@, client.dll:0xb49ea0, 172 B, 9ch)
class CStylePropertyExitSound : public CStyleProperty {
public:
    void Merge(CStylePropertyExitSound* pTarget) const; // src: client.dll:0xb49ea0 (172 B, 9ch)

    CStyleStringVector m_vecSounds; // +0x10..+0x28
};
static_assert(offsetof(CStylePropertyExitSound, m_vecSounds) == 0x10, "CStylePropertyExitSound::m_vecSounds");
static_assert(sizeof(CStylePropertyExitSound) == 0x28, "CStylePropertyExitSound size");

// src: client.dll:0xb3d270 (out-of-line CUtlVector<T*>::m_Memory.Grow, 169 B, 5ch)
class CStyleTransformEntry;
struct CStylePtrVector : public CUtlVector<CStyleTransformEntry*, CUtlMemory<CStyleTransformEntry*, int>> {
    void GrowMemory(int num); // src: client.dll:0xb3d270 (169 B, 5ch)
};
static_assert(sizeof(CStylePtrVector) == 0x18, "CStylePtrVector size");

// src: client.dll:0xb4c790 (IUIPanel layout metric slots +0x330 width / +0x338 height)
class IUIPanelMetrics {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
    virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
    virtual void v088(); virtual void v089(); virtual void v090(); virtual void v091();
    virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101();
    virtual float GetLayoutWidth() const;  // slot 102 (+0x330)
    virtual float GetLayoutHeight() const; // slot 103 (+0x338)
};

// src: client.dll:0xb4c790 (brush subobject at CStylePropertyForegroundColor+0x10)
struct CStyleColorBrush {
    CStyleColor m_BaseColor;

    void InterpolateWith(float flWidth, float flHeight, const CStyleColorBrush& other, float flProgress); // src: client.dll:0xbaff70
};

// src: RTTI (.?AVCStylePropertyForegroundColor@panorama@@, client.dll:0xb4c790, 125 B, 3ch)
class CStylePropertyForegroundColor : public CStyleProperty {
public:
    void Interpolate(const IUIPanelMetrics* pPanel, const CStylePropertyForegroundColor* pTarget, float flProgress); // src: client.dll:0xb4c790 (125 B, 3ch)

    CStyleColorBrush m_Brush; // +0x10
};
static_assert(offsetof(CStylePropertyForegroundColor, m_Brush) == 0x10, "CStylePropertyForegroundColor::m_Brush");

} // namespace panorama
