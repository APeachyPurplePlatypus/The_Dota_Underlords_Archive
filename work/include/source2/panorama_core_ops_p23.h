#pragma once
// src: RTTI (.?AVCPanel2D@panorama@@, .?AVCTextInputHandler@panorama@@ in client.dll);
//      verified against client.dll:0xaf6e80, 0xb91270, 0xbac7f0, 0xbb2ad0, 0xbb3740,
//                       0xbb6390, 0xbb63b0.
// Standalone Source 2 Panorama core panel constructors, class actions & dialog helpers header
// (reads frozen panorama_panel2d.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/panorama_panel2d.h"

namespace panorama {

// ---------------------------------------------------------------------------
// 1. CPanel2DActionOps (0xaf6e80 59 B, 0xaf6ec0 56 B; inherits frozen CPanel2D)
// ---------------------------------------------------------------------------
class IUIPanelClassActionView {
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
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147();
    virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151();
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163();
    virtual void v164(); virtual void v165(); virtual void v166(); virtual void v167();
    virtual void v168(); virtual void v169(); virtual void v170(); virtual void v171();
    virtual void v172(); virtual void v173(); virtual void v174(); virtual void v175();
    virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179();
    virtual void v180(); virtual void v181(); virtual void v182(); virtual void v183();
    virtual void v184(); virtual void v185(); virtual void v186(); virtual void v187();
    virtual void v188(); virtual void v189(); virtual void v190(); virtual void v191();
    virtual void v192(); virtual void v193(); virtual void v194(); virtual void v195();
    virtual void v196(); virtual void v197(); virtual void v198(); virtual void v199();
    virtual void v200(); virtual void v201(); virtual void v202(); virtual void v203();
    virtual void v204(); virtual void v205(); virtual void v206(); virtual void v207();
    virtual void v208(); virtual void v209(); virtual void v210(); virtual void v211();
    virtual void v212(); virtual void v213(); virtual void v214(); virtual void v215();
    virtual void v216(); virtual void v217(); virtual void v218(); virtual void v219();
    virtual void v220(); virtual void v221(); virtual void v222(); virtual void v223();
    virtual void v224(); virtual void v225(); virtual void v226();
    virtual void ApplySymbolAttrA(CPanoramaSymbol sym); // slot 227 (+0x718)
    virtual void v228(); virtual void v229(); virtual void v230(); virtual void v231();
    virtual void v232(); virtual void v233(); virtual void v234(); virtual void v235();
    virtual void v236(); virtual void v237(); virtual void v238(); virtual void v239();
    virtual void v240(); virtual void v241(); virtual void v242(); virtual void v243();
    virtual void v244(); virtual void v245(); virtual void v246(); virtual void v247();
    virtual void v248(); virtual void v249(); virtual void v250(); virtual void v251();
    virtual void v252(); virtual void v253(); virtual void v254(); virtual void v255();
    virtual void v256(); virtual void v257(); virtual void v258(); virtual void v259();
    virtual void v260(); virtual void v261(); virtual void v262(); virtual void v263();
    virtual void v264(); virtual void v265(); virtual void v266(); virtual void v267();
    virtual void v268(); virtual void v269(); virtual void v270(); virtual void v271();
    virtual void v272(); virtual void v273(); virtual void v274(); virtual void v275();
    virtual void v276(); virtual void v277(); virtual void v278(); virtual void v279();
    virtual void v280(); virtual void v281(); virtual void v282(); virtual void v283();
    virtual void v284(); virtual void v285(); virtual void v286(); virtual void v287();
    virtual void v288(); virtual void v289(); virtual void v290(); virtual void v291();
    virtual void v292(); virtual void v293(); virtual void v294(); virtual void v295();
    virtual void v296(); virtual void v297(); virtual void v298(); virtual void v299();
    virtual void v300(); virtual void v301(); virtual void v302(); virtual void v303();
    virtual void v304(); virtual void v305(); virtual void v306(); virtual void v307();
    virtual void v308(); virtual void v309(); virtual void v310(); virtual void v311();
    virtual void v312(); virtual void v313();
    virtual void ApplySymbolAttrB(const CPanoramaSymbol& sym); // slot 314 (+0x9d0)
};

class CPanel2DActionOps : public CPanel2D {
public:
    bool OnSymbolActionB(void* pUnused, const char* pszName); // 59 B (0xaf6e80)
};
static_assert(sizeof(CPanel2DActionOps) == sizeof(CPanel2D), "CPanel2DActionOps size");

// ---------------------------------------------------------------------------
// 2. CTextInputHandler ctor (0xbb3740 33 B)
// ---------------------------------------------------------------------------
class CPanel2DInitArgBase : public CPanel2D {
public:
    CPanel2DInitArgBase(void* pInitArg, const char* pszId); // src: client.dll:0xaf5db0
};
static_assert(sizeof(CPanel2DInitArgBase) == sizeof(CPanel2D), "CPanel2DInitArgBase size");

class CTextInputHandler : public CPanel2DInitArgBase {
public:
    CTextInputHandler(void* pInitArg, const char* pszId); // 33 B
    ~CTextInputHandler() override;
};
static_assert(sizeof(CTextInputHandler) == 0x20, "CTextInputHandler size");

// ---------------------------------------------------------------------------
// 4. Debug style comparator, axis scroll dispatch, video audio stream & FileOpenDialog ops
//    (0xb91270 79 B, 0xbac7f0 36 B, 0xbb2ad0 40 B, 0xbb6390 30 B, 0xbb63b0 30 B)
// ---------------------------------------------------------------------------
extern const char* GetDebugStyleName(const void* pNode); // src: client.dll:0xbae410
int32_t CompareDebugStyleNames(const void* pA, const void* pB); // 79 B

extern void UpdateAxisScrollOffset(uint32_t* pSlot, uint32_t* pState, int32_t nAxis, void* pArg1, void* pArg2); // src: client.dll:0xbac820
struct CAxisScrollGrid {
    uint32_t m_aAxisOffsets[11]; // +0x00..+0x2c
    uint32_t m_nScrollState;     // +0x2c

    void DispatchAxisScroll(int32_t nAxis, void* pArg1, void* pArg2); // 36 B
};
static_assert(offsetof(CAxisScrollGrid, m_nScrollState) == 0x2c, "CAxisScrollGrid::m_nScrollState");

class CVideoAudioStream {
public:
    void InitStream(); // src: client.dll:0xbb2d50
    CVideoAudioStream(); // 40 B

    void* m_pOwner;         // +0x00
    void* m_pDecoder;       // +0x08
    int32_t m_nSampleRate;  // +0x10
    int32_t m_nChannels;    // +0x14
    void* m_pBufferHead;    // +0x18
    void* m_pBufferTail;    // +0x20
};
static_assert(offsetof(CVideoAudioStream, m_pBufferTail) == 0x20, "CVideoAudioStream::m_pBufferTail");

class CFileOpenDialogOps {
public:
    void NavigateUpDir();    // src: client.dll:0xbb4800
    void PopulateDirList();  // src: client.dll:0xbb6c40
    void ClearSelection();   // src: client.dll:0xbb7ed0
    void RefreshView();      // src: client.dll:0xbb8270

    bool OnNavigateUp(); // 30 B (0xbb6390)
    bool OnRefresh();    // 30 B (0xbb63b0)
};

} // namespace panorama
