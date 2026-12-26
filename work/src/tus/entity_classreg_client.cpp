// src: str (shipped client/server entity class names in client.dll 0x001c20..);
//      Reconstructed Source 2 entity class-registration static initializers (client.dll).
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/d2OptimizeMagicStatics-`).

namespace ClientEntityClassReg {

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

void Register_C_PointClientUIDialog() { // src: client.dll:0x001c20 str "C_PointClientUIDialog" / "CPointClientUIDialog"
    static CClassReg s_reg("C_PointClientUIDialog", "CPointClientUIDialog");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PointClientUIHUD() { // src: client.dll:0x001f80 str "C_PointClientUIHUD" / "CPointClientUIHUD"
    static CClassReg s_reg("C_PointClientUIHUD", "CPointClientUIHUD");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PointClientUIWorldPanel() { // src: client.dll:0x002270 str "C_PointClientUIWorldPanel" / "CPointClientUIWorldPanel"
    static CClassReg s_reg("C_PointClientUIWorldPanel", "CPointClientUIWorldPanel");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PointClientUIWorldTextPanel() { // src: client.dll:0x002760 str "C_PointClientUIWorldTextPanel" / "CPointClientUIWorldTextPanel"
    static CClassReg s_reg("C_PointClientUIWorldTextPanel", "CPointClientUIWorldTextPanel");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PointHintUi() { // src: client.dll:0x002940 str "C_PointHintUi" / "CPointHintUi"
    static CClassReg s_reg("C_PointHintUi", "CPointHintUi");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PointEntity() { // src: client.dll:0x021840 str "C_PointEntity" / "CPointEntity"
    static CClassReg s_reg("C_PointEntity", "CPointEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EnvClock() { // src: client.dll:0x021b00 str "C_EnvClock" / "CEnvClock"
    static CClassReg s_reg("C_EnvClock", "CEnvClock");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EnvCombinedLightProbeVolume() { // src: client.dll:0x021de0 str "C_EnvCombinedLightProbeVolume" / "CEnvCombinedLightProbeVolume"
    static CClassReg s_reg("C_EnvCombinedLightProbeVolume", "CEnvCombinedLightProbeVolume");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EnvCubemap() { // src: client.dll:0x0221f0 str "C_EnvCubemap" / "CEnvCubemap"
    static CClassReg s_reg("C_EnvCubemap", "CEnvCubemap");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EnvCubemapBox() { // src: client.dll:0x022280 str "C_EnvCubemapBox" / "CEnvCubemapBox"
    static CClassReg s_reg("C_EnvCubemapBox", "CEnvCubemapBox");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EnvCubemapFog() { // src: client.dll:0x022760 str "C_EnvCubemapFog" / "CEnvCubemapFog"
    static CClassReg s_reg("C_EnvCubemapFog", "CEnvCubemapFog");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EnvLightProbeVolume() { // src: client.dll:0x022af0 str "C_EnvLightProbeVolume" / "CEnvLightProbeVolume"
    static CClassReg s_reg("C_EnvLightProbeVolume", "CEnvLightProbeVolume");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EnvSky() { // src: client.dll:0x022de0 str "C_EnvSky" / "CEnvSky"
    static CClassReg s_reg("C_EnvSky", "CEnvSky");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EnvTimeOfDay2() { // src: client.dll:0x0231e0 str "C_EnvTimeOfDay2" / "CEnvTimeOfDay2"
    static CClassReg s_reg("C_EnvTimeOfDay2", "CEnvTimeOfDay2");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_TonemapController2() { // src: client.dll:0x023500 str "C_TonemapController2" / "CTonemapController2"
    static CClassReg s_reg("C_TonemapController2", "CTonemapController2");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EnvVolumetricFogController() { // src: client.dll:0x023870 str "C_EnvVolumetricFogController" / "CEnvVolumetricFogController"
    static CClassReg s_reg("C_EnvVolumetricFogController", "CEnvVolumetricFogController");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EnvVolumetricFogVolume() { // src: client.dll:0x023bb0 str "C_EnvVolumetricFogVolume" / "CEnvVolumetricFogVolume"
    static CClassReg s_reg("C_EnvVolumetricFogVolume", "CEnvVolumetricFogVolume");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_FogController() { // src: client.dll:0x0240a0 str "C_FogController" / "CFogController"
    static CClassReg s_reg("C_FogController", "CFogController");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_InfoVisibilityBox() { // src: client.dll:0x0241f0 str "C_InfoVisibilityBox" / "CInfoVisibilityBox"
    static CClassReg s_reg("C_InfoVisibilityBox", "CInfoVisibilityBox");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_LightEntity() { // src: client.dll:0x024620 str "C_LightEntity" / "CLightEntity"
    static CClassReg s_reg("C_LightEntity", "CLightEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_LightSpotEntity() { // src: client.dll:0x024780 str "C_LightSpotEntity" / "CLightSpotEntity"
    static CClassReg s_reg("C_LightSpotEntity", "CLightSpotEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_LightOrthoEntity() { // src: client.dll:0x024840 str "C_LightOrthoEntity" / "CLightOrthoEntity"
    static CClassReg s_reg("C_LightOrthoEntity", "CLightOrthoEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_LightDirectionalEntity() { // src: client.dll:0x024900 str "C_LightDirectionalEntity" / "CLightDirectionalEntity"
    static CClassReg s_reg("C_LightDirectionalEntity", "CLightDirectionalEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_LightEnvironmentEntity() { // src: client.dll:0x0249c0 str "C_LightEnvironmentEntity" / "CLightEnvironmentEntity"
    static CClassReg s_reg("C_LightEnvironmentEntity", "CLightEnvironmentEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PointCamera() { // src: client.dll:0x0253b0 str "C_PointCamera" / "CPointCamera"
    static CClassReg s_reg("C_PointCamera", "CPointCamera");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PostProcessingVolume() { // src: client.dll:0x0256b0 str "C_PostProcessingVolume" / "CPostProcessingVolume"
    static CClassReg s_reg("C_PostProcessingVolume", "CPostProcessingVolume");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EnvDeferredLight() { // src: client.dll:0x02eb90 str "C_EnvDeferredLight" / "CEnvDeferredLight"
    static CClassReg s_reg("C_EnvDeferredLight", "CEnvDeferredLight");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_BaseAnimating() { // src: client.dll:0x02fd80 str "C_BaseAnimating" / "CBaseAnimating"
    static CClassReg s_reg("C_BaseAnimating", "CBaseAnimating");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_BaseAnimatingOverlay() { // src: client.dll:0x030750 str "C_BaseAnimatingOverlay" / "CBaseAnimatingOverlay"
    static CClassReg s_reg("C_BaseAnimatingOverlay", "CBaseAnimatingOverlay");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_BaseModelEntity() { // src: client.dll:0x030c80 str "C_BaseModelEntity" / "CBaseModelEntity"
    static CClassReg s_reg("C_BaseModelEntity", "CBaseModelEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_ModelPointEntity() { // src: client.dll:0x030d60 str "C_ModelPointEntity" / "CModelPointEntity"
    static CClassReg s_reg("C_ModelPointEntity", "CModelPointEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_BreakableProp() { // src: client.dll:0x031040 str "C_BreakableProp" / "CBreakableProp"
    static CClassReg s_reg("C_BreakableProp", "CBreakableProp");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_DAC_Wearable() { // src: client.dll:0x0326a0 str "C_DAC_Wearable" / "CDAC_Wearable"
    static CClassReg s_reg("C_DAC_Wearable", "CDAC_Wearable");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_DACGameRulesProxy() { // src: client.dll:0x037350 str "C_DACGameRulesProxy" / "CDACGameRulesProxy"
    static CClassReg s_reg("C_DACGameRulesProxy", "CDACGameRulesProxy");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_DynamicProp() { // src: client.dll:0x039c80 str "C_DynamicProp" / "CDynamicProp"
    static CClassReg s_reg("C_DynamicProp", "CDynamicProp");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_ParticleSystem() { // src: client.dll:0x03b590 str "C_ParticleSystem" / "CParticleSystem"
    static CClassReg s_reg("C_ParticleSystem", "CParticleSystem");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PathParticleRope() { // src: client.dll:0x03b7d0 str "C_PathParticleRope" / "CPathParticleRope"
    static CClassReg s_reg("C_PathParticleRope", "CPathParticleRope");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_World() { // src: client.dll:0x03edf0 str "C_World" / "CWorld"
    static CClassReg s_reg("C_World", "CWorld");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_BaseVRHandAttachment() { // src: client.dll:0x03f0b0 str "C_BaseVRHandAttachment" / "CBaseVRHandAttachment"
    static CClassReg s_reg("C_BaseVRHandAttachment", "CBaseVRHandAttachment");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_BaseCombatWeapon() { // src: client.dll:0x03f2e0 str "C_BaseCombatWeapon" / "CBaseCombatWeapon"
    static CClassReg s_reg("C_BaseCombatWeapon", "CBaseCombatWeapon");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_BaseViewModel() { // src: client.dll:0x03f970 str "C_BaseViewModel" / "CBaseViewModel"
    static CClassReg s_reg("C_BaseViewModel", "CBaseViewModel");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_Beam() { // src: client.dll:0x03fb00 str "C_Beam" / "CBeam"
    static CClassReg s_reg("C_Beam", "CBeam");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_AI_BaseNPC() { // src: client.dll:0x03fc30 str "C_AI_BaseNPC" / "CAI_BaseNPC"
    static CClassReg s_reg("C_AI_BaseNPC", "CAI_BaseNPC");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_BaseCombatCharacter() { // src: client.dll:0x03fdd0 str "C_BaseCombatCharacter" / "CBaseCombatCharacter"
    static CClassReg s_reg("C_BaseCombatCharacter", "CBaseCombatCharacter");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_BaseDoor() { // src: client.dll:0x040160 str "C_BaseDoor" / "CBaseDoor"
    static CClassReg s_reg("C_BaseDoor", "CBaseDoor");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_BaseEntity() { // src: client.dll:0x040660 str "C_BaseEntity" / "CBaseEntity"
    static CClassReg s_reg("C_BaseEntity", "CBaseEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_BaseFlex() { // src: client.dll:0x040fd0 str "C_BaseFlex" / "CBaseFlex"
    static CClassReg s_reg("C_BaseFlex", "CBaseFlex");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_BasePlayer() { // src: client.dll:0x0418e0 str "C_BasePlayer" / "CBasePlayer"
    static CClassReg s_reg("C_BasePlayer", "CBasePlayer");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_BaseToggle() { // src: client.dll:0x041d40 str "C_BaseToggle" / "CBaseToggle"
    static CClassReg s_reg("C_BaseToggle", "CBaseToggle");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_BaseButton() { // src: client.dll:0x041e00 str "C_BaseButton" / "CBaseButton"
    static CClassReg s_reg("C_BaseButton", "CBaseButton");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_ButtonTimed() { // src: client.dll:0x042020 str "C_ButtonTimed" / "CButtonTimed"
    static CClassReg s_reg("C_ButtonTimed", "CButtonTimed");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_ColorCorrection() { // src: client.dll:0x0424a0 str "C_ColorCorrection" / "CColorCorrection"
    static CClassReg s_reg("C_ColorCorrection", "CColorCorrection");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_ColorCorrectionVolume() { // src: client.dll:0x042530 str "C_ColorCorrectionVolume" / "CColorCorrectionVolume"
    static CClassReg s_reg("C_ColorCorrectionVolume", "CColorCorrectionVolume");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_DynamicLight() { // src: client.dll:0x0427f0 str "C_DynamicLight" / "CDynamicLight"
    static CClassReg s_reg("C_DynamicLight", "CDynamicLight");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EntityDissolve() { // src: client.dll:0x0428d0 str "C_EntityDissolve" / "CEntityDissolve"
    static CClassReg s_reg("C_EntityDissolve", "CEntityDissolve");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EntityFlame() { // src: client.dll:0x042960 str "C_EntityFlame" / "CEntityFlame"
    static CClassReg s_reg("C_EntityFlame", "CEntityFlame");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EnvDOFController() { // src: client.dll:0x042c10 str "C_EnvDOFController" / "CEnvDOFController"
    static CClassReg s_reg("C_EnvDOFController", "CEnvDOFController");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EnvProjectedTexture() { // src: client.dll:0x042cf0 str "C_EnvProjectedTexture" / "CEnvProjectedTexture"
    static CClassReg s_reg("C_EnvProjectedTexture", "CEnvProjectedTexture");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EnvScreenOverlay() { // src: client.dll:0x042dd0 str "C_EnvScreenOverlay" / "CEnvScreenOverlay"
    static CClassReg s_reg("C_EnvScreenOverlay", "CEnvScreenOverlay");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EnvScreenEffect() { // src: client.dll:0x042e60 str "C_EnvScreenEffect" / "CEnvScreenEffect"
    static CClassReg s_reg("C_EnvScreenEffect", "CEnvScreenEffect");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_FuncAreaPortalWindow() { // src: client.dll:0x042f90 str "C_FuncAreaPortalWindow" / "CFuncAreaPortalWindow"
    static CClassReg s_reg("C_FuncAreaPortalWindow", "CFuncAreaPortalWindow");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_FuncBrush() { // src: client.dll:0x043070 str "C_FuncBrush" / "CFuncBrush"
    static CClassReg s_reg("C_FuncBrush", "CFuncBrush");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_FuncCombineBarrier() { // src: client.dll:0x043140 str "C_FuncCombineBarrier" / "CFuncCombineBarrier"
    static CClassReg s_reg("C_FuncCombineBarrier", "CFuncCombineBarrier");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_FuncElectrifiedVolume() { // src: client.dll:0x0431d0 str "C_FuncElectrifiedVolume" / "CFuncElectrifiedVolume"
    static CClassReg s_reg("C_FuncElectrifiedVolume", "CFuncElectrifiedVolume");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_Func_LOD() { // src: client.dll:0x043260 str "C_Func_LOD" / "CFunc_LOD"
    static CClassReg s_reg("C_Func_LOD", "CFunc_LOD");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_FuncOccluder() { // src: client.dll:0x043340 str "C_FuncOccluder" / "CFuncOccluder"
    static CClassReg s_reg("C_FuncOccluder", "CFuncOccluder");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_FuncRotating() { // src: client.dll:0x0433d0 str "C_FuncRotating" / "CFuncRotating"
    static CClassReg s_reg("C_FuncRotating", "CFuncRotating");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_MaterialModifyControl() { // src: client.dll:0x0438a0 str "C_MaterialModifyControl" / "CMaterialModifyControl"
    static CClassReg s_reg("C_MaterialModifyControl", "CMaterialModifyControl");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PhysBox() { // src: client.dll:0x044060 str "C_PhysBox" / "CPhysBox"
    static CClassReg s_reg("C_PhysBox", "CPhysBox");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_Breakable() { // src: client.dll:0x0440f0 str "C_Breakable" / "CBreakable"
    static CClassReg s_reg("C_Breakable", "CBreakable");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PhysicsProp() { // src: client.dll:0x044180 str "C_PhysicsProp" / "CPhysicsProp"
    static CClassReg s_reg("C_PhysicsProp", "CPhysicsProp");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PlayerResource() { // src: client.dll:0x044370 str "C_PlayerResource" / "CPlayerResource"
    static CClassReg s_reg("C_PlayerResource", "CPlayerResource");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PostProcessController() { // src: client.dll:0x044410 str "C_PostProcessController" / "CPostProcessController"
    static CClassReg s_reg("C_PostProcessController", "CPostProcessController");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_BasePropDoor() { // src: client.dll:0x0444e0 str "C_BasePropDoor" / "CBasePropDoor"
    static CClassReg s_reg("C_BasePropDoor", "CBasePropDoor");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_RagdollManager() { // src: client.dll:0x0446a0 str "C_RagdollManager" / "CRagdollManager"
    static CClassReg s_reg("C_RagdollManager", "CRagdollManager");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_RopeKeyframe() { // src: client.dll:0x044a60 str "C_RopeKeyframe" / "CRopeKeyframe"
    static CClassReg s_reg("C_RopeKeyframe", "CRopeKeyframe");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_SceneEntity() { // src: client.dll:0x045190 str "C_SceneEntity" / "CSceneEntity"
    static CClassReg s_reg("C_SceneEntity", "CSceneEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_ShadowControl() { // src: client.dll:0x0453b0 str "C_ShadowControl" / "CShadowControl"
    static CClassReg s_reg("C_ShadowControl", "CShadowControl");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_Team() { // src: client.dll:0x045970 str "C_Team" / "CTeam"
    static CClassReg s_reg("C_Team", "CTeam");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_BaseTrigger() { // src: client.dll:0x045a40 str "C_BaseTrigger" / "CBaseTrigger"
    static CClassReg s_reg("C_BaseTrigger", "CBaseTrigger");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_TriggerCamera() { // src: client.dll:0x045c10 str "C_TriggerCamera" / "CTriggerCamera"
    static CClassReg s_reg("C_TriggerCamera", "CTriggerCamera");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_TriggerVolume() { // src: client.dll:0x045cd0 str "C_TriggerVolume" / "CTriggerVolume"
    static CClassReg s_reg("C_TriggerVolume", "CTriggerVolume");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_TriggerLerpObject() { // src: client.dll:0x045d60 str "C_TriggerLerpObject" / "C_BaseTrigger"
    static CClassReg s_reg("C_TriggerLerpObject", "C_BaseTrigger");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EnvDetailController() { // src: client.dll:0x04c570 str "C_EnvDetailController" / "CEnvDetailController"
    static CClassReg s_reg("C_EnvDetailController", "CEnvDetailController");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_GenericFlexCycler() { // src: client.dll:0x04cd40 str "C_GenericFlexCycler" / "CGenericFlexCycler"
    static CClassReg s_reg("C_GenericFlexCycler", "CGenericFlexCycler");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_GameRulesProxy() { // src: client.dll:0x04e1f0 str "C_GameRulesProxy" / "CGameRulesProxy"
    static CClassReg s_reg("C_GameRulesProxy", "CGameRulesProxy");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PointHMDAnchor() { // src: client.dll:0x051980 str "C_PointHMDAnchor" / "CPointHMDAnchor"
    static CClassReg s_reg("C_PointHMDAnchor", "CPointHMDAnchor");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PointHMDAnchorOverride() { // src: client.dll:0x051ee0 str "C_PointHMDAnchorOverride" / "CPointHMDAnchorOverride"
    static CClassReg s_reg("C_PointHMDAnchorOverride", "CPointHMDAnchorOverride");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PoseController() { // src: client.dll:0x051fc0 str "C_PoseController" / "CPoseController"
    static CClassReg s_reg("C_PoseController", "CPoseController");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PointValueRemapper() { // src: client.dll:0x052120 str "C_PointValueRemapper" / "CPointValueRemapper"
    static CClassReg s_reg("C_PointValueRemapper", "CPointValueRemapper");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PointWorldText() { // src: client.dll:0x052560 str "C_PointWorldText" / "CPointWorldText"
    static CClassReg s_reg("C_PointWorldText", "CPointWorldText");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PropHMDAvatar() { // src: client.dll:0x052d60 str "C_PropHMDAvatar" / "CPropHMDAvatar"
    static CClassReg s_reg("C_PropHMDAvatar", "CPropHMDAvatar");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PropVRHand() { // src: client.dll:0x053d70 str "C_PropVRHand" / "CPropVRHand"
    static CClassReg s_reg("C_PropVRHand", "CPropVRHand");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PropVRTrackedObject() { // src: client.dll:0x0543a0 str "C_PropVRTrackedObject" / "CPropVRTrackedObject"
    static CClassReg s_reg("C_PropVRTrackedObject", "CPropVRTrackedObject");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_ServerRagdoll() { // src: client.dll:0x055070 str "C_ServerRagdoll" / "CRagdollProp"
    static CClassReg s_reg("C_ServerRagdoll", "CRagdollProp");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_ServerRagdollAttached() { // src: client.dll:0x055100 str "C_ServerRagdollAttached" / "CRagdollPropAttached"
    static CClassReg s_reg("C_ServerRagdollAttached", "CRagdollPropAttached");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_SkyCamera() { // src: client.dll:0x0556e0 str "C_SkyCamera" / "CSkyCamera"
    static CClassReg s_reg("C_SkyCamera", "CSkyCamera");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_SoundOpvarSetPointEntity() { // src: client.dll:0x055a00 str "C_SoundOpvarSetPointEntity" / "CSoundOpvarSetPointEntity"
    static CClassReg s_reg("C_SoundOpvarSetPointEntity", "CSoundOpvarSetPointEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_SoundOpvarSetAABBEntity() { // src: client.dll:0x055b80 str "C_SoundOpvarSetAABBEntity" / "CSoundOpvarSetAABBEntity"
    static CClassReg s_reg("C_SoundOpvarSetAABBEntity", "CSoundOpvarSetAABBEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_SoundOpvarSetOBBEntity() { // src: client.dll:0x055c40 str "C_SoundOpvarSetOBBEntity" / "CSoundOpvarSetOBBEntity"
    static CClassReg s_reg("C_SoundOpvarSetOBBEntity", "CSoundOpvarSetOBBEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_SpriteOriented() { // src: client.dll:0x056c10 str "C_SpriteOriented" / "CSpriteOriented"
    static CClassReg s_reg("C_SpriteOriented", "CSpriteOriented");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_Sprite() { // src: client.dll:0x056ca0 str "C_Sprite" / "CSprite"
    static CClassReg s_reg("C_Sprite", "CSprite");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_VRHandModelOverride() { // src: client.dll:0x0593c0 str "C_VRHandModelOverride" / "CVRHandModelOverride"
    static CClassReg s_reg("C_VRHandModelOverride", "CVRHandModelOverride");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_PrecipitationBlocker() { // src: client.dll:0x05aac0 str "C_PrecipitationBlocker" / "CPrecipitationBlocker"
    static CClassReg s_reg("C_PrecipitationBlocker", "CPrecipitationBlocker");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_CClient_Precipitation() { // src: client.dll:0x05ab60 str "CClient_Precipitation" / "CPrecipitation"
    static CClassReg s_reg("CClient_Precipitation", "CPrecipitation");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EnvWind() { // src: client.dll:0x05ad00 str "C_EnvWind" / "CEnvWind"
    static CClassReg s_reg("C_EnvWind", "CEnvWind");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EconEntity() { // src: client.dll:0x05d620 str "C_EconEntity" / "CEconEntity"
    static CClassReg s_reg("C_EconEntity", "CEconEntity");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_BaseAttributableItem() { // src: client.dll:0x05d6b0 str "C_BaseAttributableItem" / "CBaseAttributableItem"
    static CClassReg s_reg("C_BaseAttributableItem", "CBaseAttributableItem");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_EconWearable() { // src: client.dll:0x05f8e0 str "C_EconWearable" / "CEconWearable"
    static CClassReg s_reg("C_EconWearable", "CEconWearable");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_TFWearableItem() { // src: client.dll:0x05fa90 str "C_TFWearableItem" / "CTFWearableItem"
    static CClassReg s_reg("C_TFWearableItem", "CTFWearableItem");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}
void Register_C_DevtestHierarchy() { // src: client.dll:0x0621c0 str "C_DevtestHierarchy" / "CDevtestHierarchy"
    static CClassReg s_reg("C_DevtestHierarchy", "CDevtestHierarchy");
    s_reg.m_pNext = g_pClassRegHead;
    g_pClassRegHead = &s_reg;
}

} // namespace ClientEntityClassReg
