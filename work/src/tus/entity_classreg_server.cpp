// src: str (shipped entity class names in server.dll 0x001640.. and client.dll:0x024530);
//      Reconstructed Source 2 entity class-registration static initializers.
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/d2OptimizeMagicStatics-`).

namespace ServerEntityClassReg {

struct CClassReg {
    const char* m_pName;
    const char* m_pDisplayName;
    CClassReg* m_pNext;
    CClassReg(const char* pszName, const char* pszDisplayName) : m_pNext(nullptr) {
        m_pName = pszName;
        m_pDisplayName = pszDisplayName;
    }
};

extern CClassReg* g_pClassRegHead;

void Register_CInfoWorldLayer() { // src: client.dll:0x024530 str "CInfoWorldLayer"
    static CClassReg s_reg("CInfoWorldLayer", "CInfoWorldLayer");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPointClientUIDialog() { // src: server.dll:0x001640 str "CPointClientUIDialog"
    static CClassReg s_reg("CPointClientUIDialog", "CPointClientUIDialog");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPointClientUIWorldPanel() { // src: server.dll:0x001920 str "CPointClientUIWorldPanel"
    static CClassReg s_reg("CPointClientUIWorldPanel", "CPointClientUIWorldPanel");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPointClientUIWorldTextPanel() { // src: server.dll:0x001dc0 str "CPointClientUIWorldTextPanel"
    static CClassReg s_reg("CPointClientUIWorldTextPanel", "CPointClientUIWorldTextPanel");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPointHintUi() { // src: server.dll:0x001f90 str "CPointHintUi"
    static CClassReg s_reg("CPointHintUi", "CPointHintUi");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CDACGameRulesProxy() { // src: server.dll:0x015130 str "CDACGameRulesProxy"
    static CClassReg s_reg("CDACGameRulesProxy", "CDACGameRulesProxy");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CDACPlayer() { // src: server.dll:0x038a10 str "CDACPlayer"
    static CClassReg s_reg("CDACPlayer", "CDACPlayer");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPointEntity() { // src: server.dll:0x051860 str "CPointEntity"
    static CClassReg s_reg("CPointEntity", "CPointEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CEnvClock() { // src: server.dll:0x051b20 str "CEnvClock"
    static CClassReg s_reg("CEnvClock", "CEnvClock");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CEnvCombinedLightProbeVolume() { // src: server.dll:0x051e00 str "CEnvCombinedLightProbeVolume"
    static CClassReg s_reg("CEnvCombinedLightProbeVolume", "CEnvCombinedLightProbeVolume");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CEnvCubemap() { // src: server.dll:0x051f80 str "CEnvCubemap"
    static CClassReg s_reg("CEnvCubemap", "CEnvCubemap");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CEnvCubemapBox() { // src: server.dll:0x052010 str "CEnvCubemapBox"
    static CClassReg s_reg("CEnvCubemapBox", "CEnvCubemapBox");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CEnvCubemapFog() { // src: server.dll:0x052110 str "CEnvCubemapFog"
    static CClassReg s_reg("CEnvCubemapFog", "CEnvCubemapFog");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CEnvLightProbeVolume() { // src: server.dll:0x052420 str "CEnvLightProbeVolume"
    static CClassReg s_reg("CEnvLightProbeVolume", "CEnvLightProbeVolume");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CEnvSky() { // src: server.dll:0x0524e0 str "CEnvSky"
    static CClassReg s_reg("CEnvSky", "CEnvSky");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CEnvTimeOfDay2() { // src: server.dll:0x0528a0 str "CEnvTimeOfDay2"
    static CClassReg s_reg("CEnvTimeOfDay2", "CEnvTimeOfDay2");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CTonemapController2() { // src: server.dll:0x052c60 str "CTonemapController2"
    static CClassReg s_reg("CTonemapController2", "CTonemapController2");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CEnvVolumetricFogController() { // src: server.dll:0x053140 str "CEnvVolumetricFogController"
    static CClassReg s_reg("CEnvVolumetricFogController", "CEnvVolumetricFogController");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CEnvVolumetricFogVolume() { // src: server.dll:0x053430 str "CEnvVolumetricFogVolume"
    static CClassReg s_reg("CEnvVolumetricFogVolume", "CEnvVolumetricFogVolume");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CFogController() { // src: server.dll:0x053970 str "CFogController"
    static CClassReg s_reg("CFogController", "CFogController");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CInfoVisibilityBox() { // src: server.dll:0x053af0 str "CInfoVisibilityBox"
    static CClassReg s_reg("CInfoVisibilityBox", "CInfoVisibilityBox");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CInfoWorldLayer_2() { // src: server.dll:0x053de0 str "CInfoWorldLayer"
    static CClassReg s_reg("CInfoWorldLayer", "CInfoWorldLayer");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CLightEntity() { // src: server.dll:0x053ed0 str "CLightEntity"
    static CClassReg s_reg("CLightEntity", "CLightEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CLightSpotEntity() { // src: server.dll:0x054030 str "CLightSpotEntity"
    static CClassReg s_reg("CLightSpotEntity", "CLightSpotEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CLightOrthoEntity() { // src: server.dll:0x0540f0 str "CLightOrthoEntity"
    static CClassReg s_reg("CLightOrthoEntity", "CLightOrthoEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CLightDirectionalEntity() { // src: server.dll:0x0541b0 str "CLightDirectionalEntity"
    static CClassReg s_reg("CLightDirectionalEntity", "CLightDirectionalEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CLightEnvironmentEntity() { // src: server.dll:0x054270 str "CLightEnvironmentEntity"
    static CClassReg s_reg("CLightEnvironmentEntity", "CLightEnvironmentEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPointCamera() { // src: server.dll:0x054d20 str "CPointCamera"
    static CClassReg s_reg("CPointCamera", "CPointCamera");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPostProcessingVolume() { // src: server.dll:0x055020 str "CPostProcessingVolume"
    static CClassReg s_reg("CPostProcessingVolume", "CPostProcessingVolume");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CBaseAnimating() { // src: server.dll:0x061310 str "CBaseAnimating"
    static CClassReg s_reg("CBaseAnimating", "CBaseAnimating");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CBaseAnimatingOverlay() { // src: server.dll:0x0619c0 str "CBaseAnimatingOverlay"
    static CClassReg s_reg("CBaseAnimatingOverlay", "CBaseAnimatingOverlay");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CBaseModelEntity() { // src: server.dll:0x061be0 str "CBaseModelEntity"
    static CClassReg s_reg("CBaseModelEntity", "CBaseModelEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CModelPointEntity() { // src: server.dll:0x061cb0 str "CModelPointEntity"
    static CClassReg s_reg("CModelPointEntity", "CModelPointEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CBreakableProp() { // src: server.dll:0x0620d0 str "CBreakableProp"
    static CClassReg s_reg("CBreakableProp", "CBreakableProp");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CDynamicProp() { // src: server.dll:0x062370 str "CDynamicProp"
    static CClassReg s_reg("CDynamicProp", "CDynamicProp");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CParticleSystem() { // src: server.dll:0x063f10 str "CParticleSystem"
    static CClassReg s_reg("CParticleSystem", "CParticleSystem");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPathParticleRope() { // src: server.dll:0x063fb0 str "CPathParticleRope"
    static CClassReg s_reg("CPathParticleRope", "CPathParticleRope");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CWorld() { // src: server.dll:0x064f80 str "CWorld"
    static CClassReg s_reg("CWorld", "CWorld");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CBaseVRHandAttachment() { // src: server.dll:0x0659f0 str "CBaseVRHandAttachment"
    static CClassReg s_reg("CBaseVRHandAttachment", "CBaseVRHandAttachment");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CBaseCombatCharacter() { // src: server.dll:0x066160 str "CBaseCombatCharacter"
    static CClassReg s_reg("CBaseCombatCharacter", "CBaseCombatCharacter");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CBaseCombatWeapon() { // src: server.dll:0x066570 str "CBaseCombatWeapon"
    static CClassReg s_reg("CBaseCombatWeapon", "CBaseCombatWeapon");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CBaseEntity() { // src: server.dll:0x0667e0 str "CBaseEntity"
    static CClassReg s_reg("CBaseEntity", "CBaseEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CBaseFlex() { // src: server.dll:0x066f80 str "CBaseFlex"
    static CClassReg s_reg("CBaseFlex", "CBaseFlex");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CBaseViewModel() { // src: server.dll:0x067950 str "CBaseViewModel"
    static CClassReg s_reg("CBaseViewModel", "CBaseViewModel");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CBeam() { // src: server.dll:0x0679e0 str "CBeam"
    static CClassReg s_reg("CBeam", "CBeam");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CFuncConveyor() { // src: server.dll:0x067cc0 str "CFuncConveyor"
    static CClassReg s_reg("CFuncConveyor", "CFuncConveyor");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CFuncRotating() { // src: server.dll:0x067d60 str "CFuncRotating"
    static CClassReg s_reg("CFuncRotating", "CFuncRotating");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CColorCorrection() { // src: server.dll:0x069190 str "CColorCorrection"
    static CClassReg s_reg("CColorCorrection", "CColorCorrection");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CColorCorrectionVolume() { // src: server.dll:0x069250 str "CColorCorrectionVolume"
    static CClassReg s_reg("CColorCorrectionVolume", "CColorCorrectionVolume");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPointCommentaryNode() { // src: server.dll:0x069390 str "CPointCommentaryNode"
    static CClassReg s_reg("CPointCommentaryNode", "CPointCommentaryNode");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CDynamicLight() { // src: server.dll:0x06a9c0 str "CDynamicLight"
    static CClassReg s_reg("CDynamicLight", "CDynamicLight");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CEntityDissolve() { // src: server.dll:0x06ad80 str "CEntityDissolve"
    static CClassReg s_reg("CEntityDissolve", "CEntityDissolve");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CEnvDetailController() { // src: server.dll:0x06b280 str "CEnvDetailController"
    static CClassReg s_reg("CEnvDetailController", "CEnvDetailController");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CEnvDOFController() { // src: server.dll:0x06b320 str "CEnvDOFController"
    static CClassReg s_reg("CEnvDOFController", "CEnvDOFController");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CEnvProjectedTexture() { // src: server.dll:0x06b4f0 str "CEnvProjectedTexture"
    static CClassReg s_reg("CEnvProjectedTexture", "CEnvProjectedTexture");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CEnvScreenOverlay() { // src: server.dll:0x06b5e0 str "CEnvScreenOverlay"
    static CClassReg s_reg("CEnvScreenOverlay", "CEnvScreenOverlay");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CEnvScreenEffect() { // src: server.dll:0x06b890 str "CEnvScreenEffect"
    static CClassReg s_reg("CEnvScreenEffect", "CEnvScreenEffect");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CGenericFlexCycler() { // src: server.dll:0x06d6f0 str "CGenericFlexCycler"
    static CClassReg s_reg("CGenericFlexCycler", "CGenericFlexCycler");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CFuncAreaPortalWindow() { // src: server.dll:0x06de80 str "CFuncAreaPortalWindow"
    static CClassReg s_reg("CFuncAreaPortalWindow", "CFuncAreaPortalWindow");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CBreakable() { // src: server.dll:0x06dfb0 str "CBreakable"
    static CClassReg s_reg("CBreakable", "CBreakable");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CFunc_LOD() { // src: server.dll:0x06e2c0 str "CFunc_LOD"
    static CClassReg s_reg("CFunc_LOD", "CFunc_LOD");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CFuncOccluder() { // src: server.dll:0x06e760 str "CFuncOccluder"
    static CClassReg s_reg("CFuncOccluder", "CFuncOccluder");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CGameRulesProxy() { // src: server.dll:0x06f880 str "CGameRulesProxy"
    static CClassReg s_reg("CGameRulesProxy", "CGameRulesProxy");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CInfoOverlayAccessor() { // src: server.dll:0x0703a0 str "CInfoOverlayAccessor"
    static CClassReg s_reg("CInfoOverlayAccessor", "CInfoOverlayAccessor");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CLightGlow() { // src: server.dll:0x070bc0 str "CLightGlow"
    static CClassReg s_reg("CLightGlow", "CLightGlow");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CMaterialModifyControl() { // src: server.dll:0x075ac0 str "CMaterialModifyControl"
    static CClassReg s_reg("CMaterialModifyControl", "CMaterialModifyControl");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CFuncBrush() { // src: server.dll:0x075df0 str "CFuncBrush"
    static CClassReg s_reg("CFuncBrush", "CFuncBrush");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CFuncCombineBarrier() { // src: server.dll:0x075e90 str "CFuncCombineBarrier"
    static CClassReg s_reg("CFuncCombineBarrier", "CFuncCombineBarrier");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CFuncElectrifiedVolume() { // src: server.dll:0x075f30 str "CFuncElectrifiedVolume"
    static CClassReg s_reg("CFuncElectrifiedVolume", "CFuncElectrifiedVolume");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CRagdollProp() { // src: server.dll:0x07a1b0 str "CRagdollProp"
    static CClassReg s_reg("CRagdollProp", "CRagdollProp");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CRagdollPropAttached() { // src: server.dll:0x07a250 str "CRagdollPropAttached"
    static CClassReg s_reg("CRagdollPropAttached", "CRagdollPropAttached");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPhysBox() { // src: server.dll:0x07a600 str "CPhysBox"
    static CClassReg s_reg("CPhysBox", "CPhysBox");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPhysMagnet() { // src: server.dll:0x07a9f0 str "CPhysMagnet"
    static CClassReg s_reg("CPhysMagnet", "CPhysMagnet");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CBasePlayer() { // src: server.dll:0x07bb20 str "CBasePlayer"
    static CClassReg s_reg("CBasePlayer", "CBasePlayer");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPlayerResource() { // src: server.dll:0x07c1b0 str "CPlayerResource"
    static CClassReg s_reg("CPlayerResource", "CPlayerResource");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPointHMDAnchor() { // src: server.dll:0x07c680 str "CPointHMDAnchor"
    static CClassReg s_reg("CPointHMDAnchor", "CPointHMDAnchor");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPointHMDAnchorOverride() { // src: server.dll:0x07cb10 str "CPointHMDAnchorOverride"
    static CClassReg s_reg("CPointHMDAnchorOverride", "CPointHMDAnchorOverride");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPoseController() { // src: server.dll:0x07ce60 str "CPoseController"
    static CClassReg s_reg("CPoseController", "CPoseController");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPointValueRemapper() { // src: server.dll:0x07d480 str "CPointValueRemapper"
    static CClassReg s_reg("CPointValueRemapper", "CPointValueRemapper");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPointWorldText() { // src: server.dll:0x07d540 str "CPointWorldText"
    static CClassReg s_reg("CPointWorldText", "CPointWorldText");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPostProcessController() { // src: server.dll:0x07d920 str "CPostProcessController"
    static CClassReg s_reg("CPostProcessController", "CPostProcessController");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPropHMDAvatar() { // src: server.dll:0x07dfb0 str "CPropHMDAvatar"
    static CClassReg s_reg("CPropHMDAvatar", "CPropHMDAvatar");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPropVRHand() { // src: server.dll:0x07e100 str "CPropVRHand"
    static CClassReg s_reg("CPropVRHand", "CPropVRHand");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPropVRTrackedObject() { // src: server.dll:0x07e870 str "CPropVRTrackedObject"
    static CClassReg s_reg("CPropVRTrackedObject", "CPropVRTrackedObject");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CPhysicsProp() { // src: server.dll:0x07ee00 str "CPhysicsProp"
    static CClassReg s_reg("CPhysicsProp", "CPhysicsProp");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CRagdollManager() { // src: server.dll:0x07f970 str "CRagdollManager"
    static CClassReg s_reg("CRagdollManager", "CRagdollManager");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CRopeKeyframe() { // src: server.dll:0x080150 str "CRopeKeyframe"
    static CClassReg s_reg("CRopeKeyframe", "CRopeKeyframe");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CSceneEntity() { // src: server.dll:0x080320 str "CSceneEntity"
    static CClassReg s_reg("CSceneEntity", "CSceneEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CShadowControl() { // src: server.dll:0x081140 str "CShadowControl"
    static CClassReg s_reg("CShadowControl", "CShadowControl");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CSkyCamera() { // src: server.dll:0x081ac0 str "CSkyCamera"
    static CClassReg s_reg("CSkyCamera", "CSkyCamera");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CSoundOpvarSetPointEntity() { // src: server.dll:0x081e10 str "CSoundOpvarSetPointEntity"
    static CClassReg s_reg("CSoundOpvarSetPointEntity", "CSoundOpvarSetPointEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CSoundOpvarSetAABBEntity() { // src: server.dll:0x081f70 str "CSoundOpvarSetAABBEntity"
    static CClassReg s_reg("CSoundOpvarSetAABBEntity", "CSoundOpvarSetAABBEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CSoundOpvarSetOBBEntity() { // src: server.dll:0x082110 str "CSoundOpvarSetOBBEntity"
    static CClassReg s_reg("CSoundOpvarSetOBBEntity", "CSoundOpvarSetOBBEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CSpotlightEnd() { // src: server.dll:0x084280 str "CSpotlightEnd"
    static CClassReg s_reg("CSpotlightEnd", "CSpotlightEnd");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CSpriteOriented() { // src: server.dll:0x084520 str "CSpriteOriented"
    static CClassReg s_reg("CSpriteOriented", "CSpriteOriented");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CSprite() { // src: server.dll:0x0845b0 str "CSprite"
    static CClassReg s_reg("CSprite", "CSprite");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CBaseToggle() { // src: server.dll:0x084790 str "CBaseToggle"
    static CClassReg s_reg("CBaseToggle", "CBaseToggle");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CTeam() { // src: server.dll:0x084c80 str "CTeam"
    static CClassReg s_reg("CTeam", "CTeam");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CBaseTrigger() { // src: server.dll:0x084ed0 str "CBaseTrigger"
    static CClassReg s_reg("CBaseTrigger", "CBaseTrigger");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CTriggerVolume() { // src: server.dll:0x085690 str "CTriggerVolume"
    static CClassReg s_reg("CTriggerVolume", "CTriggerVolume");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CTriggerCamera() { // src: server.dll:0x086030 str "CTriggerCamera"
    static CClassReg s_reg("CTriggerCamera", "CTriggerCamera");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CTriggerPlayerMovement() { // src: server.dll:0x0860e0 str "CTriggerPlayerMovement"
    static CClassReg s_reg("CTriggerPlayerMovement", "CTriggerPlayerMovement");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CVRHandModelOverride() { // src: server.dll:0x087cc0 str "CVRHandModelOverride"
    static CClassReg s_reg("CVRHandModelOverride", "CVRHandModelOverride");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CEconEntity() { // src: server.dll:0x087ea0 str "CEconEntity"
    static CClassReg s_reg("CEconEntity", "CEconEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CBaseAttributableItem() { // src: server.dll:0x087f30 str "CBaseAttributableItem"
    static CClassReg s_reg("CBaseAttributableItem", "CBaseAttributableItem");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CEconWearable() { // src: server.dll:0x08a0d0 str "CEconWearable"
    static CClassReg s_reg("CEconWearable", "CEconWearable");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CTFWearableItem() { // src: server.dll:0x08a280 str "CTFWearableItem"
    static CClassReg s_reg("CTFWearableItem", "CTFWearableItem");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CDevtestHierarchy() { // src: server.dll:0x091e00 str "CDevtestHierarchy"
    static CClassReg s_reg("CDevtestHierarchy", "CDevtestHierarchy");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}

} // namespace ServerEntityClassReg
