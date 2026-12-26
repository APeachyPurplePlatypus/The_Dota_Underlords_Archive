// src: RTTI class hierarchies and scalar deleting destructors of the listed classes (client/server/host game modules).
// Each instance below derives from its RTTI base chain; member layout past the nearest base with a known size is not
// recovered, so the bytes between are typed unk<offset> members checked by static_assert against the shipped delete size.
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);

// src: RTTI CCoJob
class CCoJob {
public:
  virtual ~CCoJob();
};
// src: RTTI GCSDK::CJob
namespace GCSDK {
class CJob : public CCoJob {
public:
  virtual ~CJob() {}
  CJob();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
  uint64_t unk78;
  uint64_t unk80;
  uint64_t unk88;
  uint64_t unk90;
  uint64_t unk98;
  uint64_t unka0;
  uint64_t unka8;
  uint64_t unkb0;
  uint64_t unkb8;
  uint64_t unkc0;
  uint64_t unkc8;
  uint64_t unkd0;
  uint64_t unkd8;
  uint64_t unke0;
  uint64_t unke8;
  uint64_t unkf0;
  uint64_t unkf8;
  uint64_t unk100;
  uint64_t unk108;
  uint64_t unk110;
  uint64_t unk118;
  uint64_t unk120;
  uint64_t unk128;
};
}
// src: RTTI GCSDK::CSharedObjectTypeCache
namespace GCSDK {
class CSharedObjectTypeCache {
public:
  virtual ~CSharedObjectTypeCache();
};
}
// src: RTTI GCSDK::CGCClientSharedObjectTypeCache
namespace GCSDK {
class CGCClientSharedObjectTypeCache : public GCSDK::CSharedObjectTypeCache {
public:
  virtual ~CGCClientSharedObjectTypeCache() {}
  CGCClientSharedObjectTypeCache();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
};
}
// src: RTTI panorama::IUIPanelClient
namespace panorama {
class IUIPanelClient {
public:
  virtual ~IUIPanelClient();
};
}
// src: RTTI panorama::CPanel2D
namespace panorama {
class CPanel2D : public panorama::IUIPanelClient {
public:
  virtual ~CPanel2D();
};
}
// src: RTTI panorama::CButton
namespace panorama {
class CButton : public panorama::CPanel2D {
public:
  virtual ~CButton() {}
};
}
// src: RTTI panorama::CToggleButton
namespace panorama {
class CToggleButton : public panorama::CButton {
public:
  virtual ~CToggleButton() {}
  CToggleButton();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
};
}
// src: RTTI panorama::CStyleProperty
namespace panorama {
class CStyleProperty {
public:
  virtual ~CStyleProperty() {}
};
}
// src: RTTI panorama::CStylePropertyBorder
namespace panorama {
class CStylePropertyBorder : public panorama::CStyleProperty {
public:
  virtual ~CStylePropertyBorder() {}
  CStylePropertyBorder();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
};
}
// src: RTTI panorama::CStylePropertyClip
namespace panorama {
class CStylePropertyClip : public panorama::CStyleProperty {
public:
  virtual ~CStylePropertyClip() {}
  CStylePropertyClip();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
};
}
// src: RTTI panorama::CStylePropertyImageShadow
namespace panorama {
class CStylePropertyImageShadow : public panorama::CStyleProperty {
public:
  virtual ~CStylePropertyImageShadow() {}
  CStylePropertyImageShadow();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
};
}
// src: RTTI panorama::CMovieControlPopupBase
namespace panorama {
class CMovieControlPopupBase : public panorama::CPanel2D {
public:
  virtual ~CMovieControlPopupBase() {}
  CMovieControlPopupBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
};
}
// src: RTTI panorama::CDropDownMenu
namespace panorama {
class CDropDownMenu : public panorama::CPanel2D {
public:
  virtual ~CDropDownMenu() {}
  CDropDownMenu();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
};
}
// src: RTTI panorama::CImagePanel
namespace panorama {
class CImagePanel : public panorama::CPanel2D {
public:
  virtual ~CImagePanel();
};
}
// src: RTTI panorama::CAnimatedImageStrip
namespace panorama {
class CAnimatedImageStrip : public panorama::CImagePanel {
public:
  virtual ~CAnimatedImageStrip() {}
  CAnimatedImageStrip();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
  uint64_t unk78;
  uint64_t unk80;
  uint64_t unk88;
  uint64_t unk90;
  uint64_t unk98;
  uint64_t unka0;
  uint64_t unka8;
  uint64_t unkb0;
  uint64_t unkb8;
  uint64_t unkc0;
  uint64_t unkc8;
  uint64_t unkd0;
  uint64_t unkd8;
  uint64_t unke0;
  uint64_t unke8;
};
}
// src: RTTI panorama::CSlider
namespace panorama {
class CSlider : public panorama::CPanel2D {
public:
  virtual ~CSlider() {}
  CSlider();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
};
}
// src: RTTI panorama::CProgressBarWithMiddle
namespace panorama {
class CProgressBarWithMiddle : public panorama::CPanel2D {
public:
  virtual ~CProgressBarWithMiddle() {}
  CProgressBarWithMiddle();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
};
}
// src: RTTI panorama::CDragZoom
namespace panorama {
class CDragZoom : public panorama::CPanel2D {
public:
  virtual ~CDragZoom() {}
  CDragZoom();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
  uint64_t unk78;
};
}
// src: RTTI ConCommandBase
class ConCommandBase {
public:
  virtual ~ConCommandBase() {}
  ConCommandBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
};
// src: RTTI CSHA1
class CSHA1 {
public:
  virtual ~CSHA1() {}
  CSHA1();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
  uint64_t unk78;
  uint64_t unk80;
  uint64_t unk88;
  uint64_t unk90;
  uint64_t unk98;
  uint64_t unka0;
  uint64_t unka8;
  uint64_t unkb0;
  uint64_t unkb8;
};

// src: RTTI GCSDK::CJob, scalar deleting destructor FUN_a89f90
GCSDK::CJob::CJob() {}
static_assert(sizeof(GCSDK::CJob) == 304, "GCSDK::CJob size");
static_assert(offsetof(GCSDK::CJob, unk08) == 8, "GCSDK::CJob::unk08");
static_assert(offsetof(GCSDK::CJob, unk10) == 16, "GCSDK::CJob::unk10");
static_assert(offsetof(GCSDK::CJob, unk18) == 24, "GCSDK::CJob::unk18");
static_assert(offsetof(GCSDK::CJob, unk20) == 32, "GCSDK::CJob::unk20");
static_assert(offsetof(GCSDK::CJob, unk28) == 40, "GCSDK::CJob::unk28");
static_assert(offsetof(GCSDK::CJob, unk30) == 48, "GCSDK::CJob::unk30");
static_assert(offsetof(GCSDK::CJob, unk38) == 56, "GCSDK::CJob::unk38");
static_assert(offsetof(GCSDK::CJob, unk40) == 64, "GCSDK::CJob::unk40");
static_assert(offsetof(GCSDK::CJob, unk48) == 72, "GCSDK::CJob::unk48");
static_assert(offsetof(GCSDK::CJob, unk50) == 80, "GCSDK::CJob::unk50");
static_assert(offsetof(GCSDK::CJob, unk58) == 88, "GCSDK::CJob::unk58");
static_assert(offsetof(GCSDK::CJob, unk60) == 96, "GCSDK::CJob::unk60");
static_assert(offsetof(GCSDK::CJob, unk68) == 104, "GCSDK::CJob::unk68");
static_assert(offsetof(GCSDK::CJob, unk70) == 112, "GCSDK::CJob::unk70");
static_assert(offsetof(GCSDK::CJob, unk78) == 120, "GCSDK::CJob::unk78");
static_assert(offsetof(GCSDK::CJob, unk80) == 128, "GCSDK::CJob::unk80");
static_assert(offsetof(GCSDK::CJob, unk88) == 136, "GCSDK::CJob::unk88");
static_assert(offsetof(GCSDK::CJob, unk90) == 144, "GCSDK::CJob::unk90");
static_assert(offsetof(GCSDK::CJob, unk98) == 152, "GCSDK::CJob::unk98");
static_assert(offsetof(GCSDK::CJob, unka0) == 160, "GCSDK::CJob::unka0");
static_assert(offsetof(GCSDK::CJob, unka8) == 168, "GCSDK::CJob::unka8");
static_assert(offsetof(GCSDK::CJob, unkb0) == 176, "GCSDK::CJob::unkb0");
static_assert(offsetof(GCSDK::CJob, unkb8) == 184, "GCSDK::CJob::unkb8");
static_assert(offsetof(GCSDK::CJob, unkc0) == 192, "GCSDK::CJob::unkc0");
static_assert(offsetof(GCSDK::CJob, unkc8) == 200, "GCSDK::CJob::unkc8");
static_assert(offsetof(GCSDK::CJob, unkd0) == 208, "GCSDK::CJob::unkd0");
static_assert(offsetof(GCSDK::CJob, unkd8) == 216, "GCSDK::CJob::unkd8");
static_assert(offsetof(GCSDK::CJob, unke0) == 224, "GCSDK::CJob::unke0");
static_assert(offsetof(GCSDK::CJob, unke8) == 232, "GCSDK::CJob::unke8");
static_assert(offsetof(GCSDK::CJob, unkf0) == 240, "GCSDK::CJob::unkf0");
static_assert(offsetof(GCSDK::CJob, unkf8) == 248, "GCSDK::CJob::unkf8");
static_assert(offsetof(GCSDK::CJob, unk100) == 256, "GCSDK::CJob::unk100");
static_assert(offsetof(GCSDK::CJob, unk108) == 264, "GCSDK::CJob::unk108");
static_assert(offsetof(GCSDK::CJob, unk110) == 272, "GCSDK::CJob::unk110");
static_assert(offsetof(GCSDK::CJob, unk118) == 280, "GCSDK::CJob::unk118");
static_assert(offsetof(GCSDK::CJob, unk120) == 288, "GCSDK::CJob::unk120");
static_assert(offsetof(GCSDK::CJob, unk128) == 296, "GCSDK::CJob::unk128");
// src: RTTI GCSDK::CGCClientSharedObjectTypeCache, scalar deleting destructor FUN_aa28a0
GCSDK::CGCClientSharedObjectTypeCache::CGCClientSharedObjectTypeCache() {}
static_assert(sizeof(GCSDK::CGCClientSharedObjectTypeCache) == 56, "GCSDK::CGCClientSharedObjectTypeCache size");
static_assert(offsetof(GCSDK::CGCClientSharedObjectTypeCache, unk08) == 8, "GCSDK::CGCClientSharedObjectTypeCache::unk08");
static_assert(offsetof(GCSDK::CGCClientSharedObjectTypeCache, unk10) == 16, "GCSDK::CGCClientSharedObjectTypeCache::unk10");
static_assert(offsetof(GCSDK::CGCClientSharedObjectTypeCache, unk18) == 24, "GCSDK::CGCClientSharedObjectTypeCache::unk18");
static_assert(offsetof(GCSDK::CGCClientSharedObjectTypeCache, unk20) == 32, "GCSDK::CGCClientSharedObjectTypeCache::unk20");
static_assert(offsetof(GCSDK::CGCClientSharedObjectTypeCache, unk28) == 40, "GCSDK::CGCClientSharedObjectTypeCache::unk28");
static_assert(offsetof(GCSDK::CGCClientSharedObjectTypeCache, unk30) == 48, "GCSDK::CGCClientSharedObjectTypeCache::unk30");
// src: RTTI panorama::CToggleButton, scalar deleting destructor FUN_affb40
panorama::CToggleButton::CToggleButton() {}
static_assert(sizeof(panorama::CToggleButton) == 56, "panorama::CToggleButton size");
static_assert(offsetof(panorama::CToggleButton, unk08) == 8, "panorama::CToggleButton::unk08");
static_assert(offsetof(panorama::CToggleButton, unk10) == 16, "panorama::CToggleButton::unk10");
static_assert(offsetof(panorama::CToggleButton, unk18) == 24, "panorama::CToggleButton::unk18");
static_assert(offsetof(panorama::CToggleButton, unk20) == 32, "panorama::CToggleButton::unk20");
static_assert(offsetof(panorama::CToggleButton, unk28) == 40, "panorama::CToggleButton::unk28");
static_assert(offsetof(panorama::CToggleButton, unk30) == 48, "panorama::CToggleButton::unk30");
// src: RTTI panorama::CStylePropertyBorder, scalar deleting destructor FUN_b40510
panorama::CStylePropertyBorder::CStylePropertyBorder() {}
static_assert(sizeof(panorama::CStylePropertyBorder) == 72, "panorama::CStylePropertyBorder size");
static_assert(offsetof(panorama::CStylePropertyBorder, unk08) == 8, "panorama::CStylePropertyBorder::unk08");
static_assert(offsetof(panorama::CStylePropertyBorder, unk10) == 16, "panorama::CStylePropertyBorder::unk10");
static_assert(offsetof(panorama::CStylePropertyBorder, unk18) == 24, "panorama::CStylePropertyBorder::unk18");
static_assert(offsetof(panorama::CStylePropertyBorder, unk20) == 32, "panorama::CStylePropertyBorder::unk20");
static_assert(offsetof(panorama::CStylePropertyBorder, unk28) == 40, "panorama::CStylePropertyBorder::unk28");
static_assert(offsetof(panorama::CStylePropertyBorder, unk30) == 48, "panorama::CStylePropertyBorder::unk30");
static_assert(offsetof(panorama::CStylePropertyBorder, unk38) == 56, "panorama::CStylePropertyBorder::unk38");
static_assert(offsetof(panorama::CStylePropertyBorder, unk40) == 64, "panorama::CStylePropertyBorder::unk40");
// src: RTTI panorama::CStylePropertyClip, scalar deleting destructor FUN_b41110
panorama::CStylePropertyClip::CStylePropertyClip() {}
static_assert(sizeof(panorama::CStylePropertyClip) == 80, "panorama::CStylePropertyClip size");
static_assert(offsetof(panorama::CStylePropertyClip, unk08) == 8, "panorama::CStylePropertyClip::unk08");
static_assert(offsetof(panorama::CStylePropertyClip, unk10) == 16, "panorama::CStylePropertyClip::unk10");
static_assert(offsetof(panorama::CStylePropertyClip, unk18) == 24, "panorama::CStylePropertyClip::unk18");
static_assert(offsetof(panorama::CStylePropertyClip, unk20) == 32, "panorama::CStylePropertyClip::unk20");
static_assert(offsetof(panorama::CStylePropertyClip, unk28) == 40, "panorama::CStylePropertyClip::unk28");
static_assert(offsetof(panorama::CStylePropertyClip, unk30) == 48, "panorama::CStylePropertyClip::unk30");
static_assert(offsetof(panorama::CStylePropertyClip, unk38) == 56, "panorama::CStylePropertyClip::unk38");
static_assert(offsetof(panorama::CStylePropertyClip, unk40) == 64, "panorama::CStylePropertyClip::unk40");
static_assert(offsetof(panorama::CStylePropertyClip, unk48) == 72, "panorama::CStylePropertyClip::unk48");
// src: RTTI panorama::CStylePropertyImageShadow, scalar deleting destructor FUN_b49860
panorama::CStylePropertyImageShadow::CStylePropertyImageShadow() {}
static_assert(sizeof(panorama::CStylePropertyImageShadow) == 56, "panorama::CStylePropertyImageShadow size");
static_assert(offsetof(panorama::CStylePropertyImageShadow, unk08) == 8, "panorama::CStylePropertyImageShadow::unk08");
static_assert(offsetof(panorama::CStylePropertyImageShadow, unk10) == 16, "panorama::CStylePropertyImageShadow::unk10");
static_assert(offsetof(panorama::CStylePropertyImageShadow, unk18) == 24, "panorama::CStylePropertyImageShadow::unk18");
static_assert(offsetof(panorama::CStylePropertyImageShadow, unk20) == 32, "panorama::CStylePropertyImageShadow::unk20");
static_assert(offsetof(panorama::CStylePropertyImageShadow, unk28) == 40, "panorama::CStylePropertyImageShadow::unk28");
static_assert(offsetof(panorama::CStylePropertyImageShadow, unk30) == 48, "panorama::CStylePropertyImageShadow::unk30");
// src: RTTI panorama::CMovieControlPopupBase, scalar deleting destructor FUN_b55db0
panorama::CMovieControlPopupBase::CMovieControlPopupBase() {}
static_assert(sizeof(panorama::CMovieControlPopupBase) == 56, "panorama::CMovieControlPopupBase size");
static_assert(offsetof(panorama::CMovieControlPopupBase, unk08) == 8, "panorama::CMovieControlPopupBase::unk08");
static_assert(offsetof(panorama::CMovieControlPopupBase, unk10) == 16, "panorama::CMovieControlPopupBase::unk10");
static_assert(offsetof(panorama::CMovieControlPopupBase, unk18) == 24, "panorama::CMovieControlPopupBase::unk18");
static_assert(offsetof(panorama::CMovieControlPopupBase, unk20) == 32, "panorama::CMovieControlPopupBase::unk20");
static_assert(offsetof(panorama::CMovieControlPopupBase, unk28) == 40, "panorama::CMovieControlPopupBase::unk28");
static_assert(offsetof(panorama::CMovieControlPopupBase, unk30) == 48, "panorama::CMovieControlPopupBase::unk30");
// src: RTTI panorama::CDropDownMenu, scalar deleting destructor FUN_b5e420
panorama::CDropDownMenu::CDropDownMenu() {}
static_assert(sizeof(panorama::CDropDownMenu) == 56, "panorama::CDropDownMenu size");
static_assert(offsetof(panorama::CDropDownMenu, unk08) == 8, "panorama::CDropDownMenu::unk08");
static_assert(offsetof(panorama::CDropDownMenu, unk10) == 16, "panorama::CDropDownMenu::unk10");
static_assert(offsetof(panorama::CDropDownMenu, unk18) == 24, "panorama::CDropDownMenu::unk18");
static_assert(offsetof(panorama::CDropDownMenu, unk20) == 32, "panorama::CDropDownMenu::unk20");
static_assert(offsetof(panorama::CDropDownMenu, unk28) == 40, "panorama::CDropDownMenu::unk28");
static_assert(offsetof(panorama::CDropDownMenu, unk30) == 48, "panorama::CDropDownMenu::unk30");
// src: RTTI panorama::CAnimatedImageStrip, scalar deleting destructor FUN_b63cb0
panorama::CAnimatedImageStrip::CAnimatedImageStrip() {}
static_assert(sizeof(panorama::CAnimatedImageStrip) == 240, "panorama::CAnimatedImageStrip size");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk08) == 8, "panorama::CAnimatedImageStrip::unk08");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk10) == 16, "panorama::CAnimatedImageStrip::unk10");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk18) == 24, "panorama::CAnimatedImageStrip::unk18");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk20) == 32, "panorama::CAnimatedImageStrip::unk20");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk28) == 40, "panorama::CAnimatedImageStrip::unk28");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk30) == 48, "panorama::CAnimatedImageStrip::unk30");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk38) == 56, "panorama::CAnimatedImageStrip::unk38");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk40) == 64, "panorama::CAnimatedImageStrip::unk40");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk48) == 72, "panorama::CAnimatedImageStrip::unk48");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk50) == 80, "panorama::CAnimatedImageStrip::unk50");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk58) == 88, "panorama::CAnimatedImageStrip::unk58");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk60) == 96, "panorama::CAnimatedImageStrip::unk60");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk68) == 104, "panorama::CAnimatedImageStrip::unk68");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk70) == 112, "panorama::CAnimatedImageStrip::unk70");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk78) == 120, "panorama::CAnimatedImageStrip::unk78");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk80) == 128, "panorama::CAnimatedImageStrip::unk80");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk88) == 136, "panorama::CAnimatedImageStrip::unk88");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk90) == 144, "panorama::CAnimatedImageStrip::unk90");
static_assert(offsetof(panorama::CAnimatedImageStrip, unk98) == 152, "panorama::CAnimatedImageStrip::unk98");
static_assert(offsetof(panorama::CAnimatedImageStrip, unka0) == 160, "panorama::CAnimatedImageStrip::unka0");
static_assert(offsetof(panorama::CAnimatedImageStrip, unka8) == 168, "panorama::CAnimatedImageStrip::unka8");
static_assert(offsetof(panorama::CAnimatedImageStrip, unkb0) == 176, "panorama::CAnimatedImageStrip::unkb0");
static_assert(offsetof(panorama::CAnimatedImageStrip, unkb8) == 184, "panorama::CAnimatedImageStrip::unkb8");
static_assert(offsetof(panorama::CAnimatedImageStrip, unkc0) == 192, "panorama::CAnimatedImageStrip::unkc0");
static_assert(offsetof(panorama::CAnimatedImageStrip, unkc8) == 200, "panorama::CAnimatedImageStrip::unkc8");
static_assert(offsetof(panorama::CAnimatedImageStrip, unkd0) == 208, "panorama::CAnimatedImageStrip::unkd0");
static_assert(offsetof(panorama::CAnimatedImageStrip, unkd8) == 216, "panorama::CAnimatedImageStrip::unkd8");
static_assert(offsetof(panorama::CAnimatedImageStrip, unke0) == 224, "panorama::CAnimatedImageStrip::unke0");
static_assert(offsetof(panorama::CAnimatedImageStrip, unke8) == 232, "panorama::CAnimatedImageStrip::unke8");
// src: RTTI panorama::CSlider, scalar deleting destructor FUN_b735c0
panorama::CSlider::CSlider() {}
static_assert(sizeof(panorama::CSlider) == 112, "panorama::CSlider size");
static_assert(offsetof(panorama::CSlider, unk08) == 8, "panorama::CSlider::unk08");
static_assert(offsetof(panorama::CSlider, unk10) == 16, "panorama::CSlider::unk10");
static_assert(offsetof(panorama::CSlider, unk18) == 24, "panorama::CSlider::unk18");
static_assert(offsetof(panorama::CSlider, unk20) == 32, "panorama::CSlider::unk20");
static_assert(offsetof(panorama::CSlider, unk28) == 40, "panorama::CSlider::unk28");
static_assert(offsetof(panorama::CSlider, unk30) == 48, "panorama::CSlider::unk30");
static_assert(offsetof(panorama::CSlider, unk38) == 56, "panorama::CSlider::unk38");
static_assert(offsetof(panorama::CSlider, unk40) == 64, "panorama::CSlider::unk40");
static_assert(offsetof(panorama::CSlider, unk48) == 72, "panorama::CSlider::unk48");
static_assert(offsetof(panorama::CSlider, unk50) == 80, "panorama::CSlider::unk50");
static_assert(offsetof(panorama::CSlider, unk58) == 88, "panorama::CSlider::unk58");
static_assert(offsetof(panorama::CSlider, unk60) == 96, "panorama::CSlider::unk60");
static_assert(offsetof(panorama::CSlider, unk68) == 104, "panorama::CSlider::unk68");
// src: RTTI panorama::CProgressBarWithMiddle, scalar deleting destructor FUN_ba2680
panorama::CProgressBarWithMiddle::CProgressBarWithMiddle() {}
static_assert(sizeof(panorama::CProgressBarWithMiddle) == 72, "panorama::CProgressBarWithMiddle size");
static_assert(offsetof(panorama::CProgressBarWithMiddle, unk08) == 8, "panorama::CProgressBarWithMiddle::unk08");
static_assert(offsetof(panorama::CProgressBarWithMiddle, unk10) == 16, "panorama::CProgressBarWithMiddle::unk10");
static_assert(offsetof(panorama::CProgressBarWithMiddle, unk18) == 24, "panorama::CProgressBarWithMiddle::unk18");
static_assert(offsetof(panorama::CProgressBarWithMiddle, unk20) == 32, "panorama::CProgressBarWithMiddle::unk20");
static_assert(offsetof(panorama::CProgressBarWithMiddle, unk28) == 40, "panorama::CProgressBarWithMiddle::unk28");
static_assert(offsetof(panorama::CProgressBarWithMiddle, unk30) == 48, "panorama::CProgressBarWithMiddle::unk30");
static_assert(offsetof(panorama::CProgressBarWithMiddle, unk38) == 56, "panorama::CProgressBarWithMiddle::unk38");
static_assert(offsetof(panorama::CProgressBarWithMiddle, unk40) == 64, "panorama::CProgressBarWithMiddle::unk40");
// src: RTTI panorama::CDragZoom, scalar deleting destructor FUN_ba8dc0
panorama::CDragZoom::CDragZoom() {}
static_assert(sizeof(panorama::CDragZoom) == 128, "panorama::CDragZoom size");
static_assert(offsetof(panorama::CDragZoom, unk08) == 8, "panorama::CDragZoom::unk08");
static_assert(offsetof(panorama::CDragZoom, unk10) == 16, "panorama::CDragZoom::unk10");
static_assert(offsetof(panorama::CDragZoom, unk18) == 24, "panorama::CDragZoom::unk18");
static_assert(offsetof(panorama::CDragZoom, unk20) == 32, "panorama::CDragZoom::unk20");
static_assert(offsetof(panorama::CDragZoom, unk28) == 40, "panorama::CDragZoom::unk28");
static_assert(offsetof(panorama::CDragZoom, unk30) == 48, "panorama::CDragZoom::unk30");
static_assert(offsetof(panorama::CDragZoom, unk38) == 56, "panorama::CDragZoom::unk38");
static_assert(offsetof(panorama::CDragZoom, unk40) == 64, "panorama::CDragZoom::unk40");
static_assert(offsetof(panorama::CDragZoom, unk48) == 72, "panorama::CDragZoom::unk48");
static_assert(offsetof(panorama::CDragZoom, unk50) == 80, "panorama::CDragZoom::unk50");
static_assert(offsetof(panorama::CDragZoom, unk58) == 88, "panorama::CDragZoom::unk58");
static_assert(offsetof(panorama::CDragZoom, unk60) == 96, "panorama::CDragZoom::unk60");
static_assert(offsetof(panorama::CDragZoom, unk68) == 104, "panorama::CDragZoom::unk68");
static_assert(offsetof(panorama::CDragZoom, unk70) == 112, "panorama::CDragZoom::unk70");
static_assert(offsetof(panorama::CDragZoom, unk78) == 120, "panorama::CDragZoom::unk78");
// src: RTTI ConCommandBase, scalar deleting destructor FUN_bf9b20
ConCommandBase::ConCommandBase() {}
static_assert(sizeof(ConCommandBase) == 48, "ConCommandBase size");
static_assert(offsetof(ConCommandBase, unk08) == 8, "ConCommandBase::unk08");
static_assert(offsetof(ConCommandBase, unk10) == 16, "ConCommandBase::unk10");
static_assert(offsetof(ConCommandBase, unk18) == 24, "ConCommandBase::unk18");
static_assert(offsetof(ConCommandBase, unk20) == 32, "ConCommandBase::unk20");
static_assert(offsetof(ConCommandBase, unk28) == 40, "ConCommandBase::unk28");
// src: RTTI CSHA1, scalar deleting destructor FUN_c1ab20
CSHA1::CSHA1() {}
static_assert(sizeof(CSHA1) == 192, "CSHA1 size");
static_assert(offsetof(CSHA1, unk08) == 8, "CSHA1::unk08");
static_assert(offsetof(CSHA1, unk10) == 16, "CSHA1::unk10");
static_assert(offsetof(CSHA1, unk18) == 24, "CSHA1::unk18");
static_assert(offsetof(CSHA1, unk20) == 32, "CSHA1::unk20");
static_assert(offsetof(CSHA1, unk28) == 40, "CSHA1::unk28");
static_assert(offsetof(CSHA1, unk30) == 48, "CSHA1::unk30");
static_assert(offsetof(CSHA1, unk38) == 56, "CSHA1::unk38");
static_assert(offsetof(CSHA1, unk40) == 64, "CSHA1::unk40");
static_assert(offsetof(CSHA1, unk48) == 72, "CSHA1::unk48");
static_assert(offsetof(CSHA1, unk50) == 80, "CSHA1::unk50");
static_assert(offsetof(CSHA1, unk58) == 88, "CSHA1::unk58");
static_assert(offsetof(CSHA1, unk60) == 96, "CSHA1::unk60");
static_assert(offsetof(CSHA1, unk68) == 104, "CSHA1::unk68");
static_assert(offsetof(CSHA1, unk70) == 112, "CSHA1::unk70");
static_assert(offsetof(CSHA1, unk78) == 120, "CSHA1::unk78");
static_assert(offsetof(CSHA1, unk80) == 128, "CSHA1::unk80");
static_assert(offsetof(CSHA1, unk88) == 136, "CSHA1::unk88");
static_assert(offsetof(CSHA1, unk90) == 144, "CSHA1::unk90");
static_assert(offsetof(CSHA1, unk98) == 152, "CSHA1::unk98");
static_assert(offsetof(CSHA1, unka0) == 160, "CSHA1::unka0");
static_assert(offsetof(CSHA1, unka8) == 168, "CSHA1::unka8");
static_assert(offsetof(CSHA1, unkb0) == 176, "CSHA1::unkb0");
static_assert(offsetof(CSHA1, unkb8) == 184, "CSHA1::unkb8");
