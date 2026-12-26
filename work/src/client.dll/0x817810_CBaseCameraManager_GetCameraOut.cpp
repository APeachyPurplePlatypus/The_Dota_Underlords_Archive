// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
// src: RTTI CBaseCameraManager (FUN_817810)
struct CCameraInfo;
struct CCameraOut { CCameraOut() {} float m_v[3]; };
void ConvertCamera( const CCameraInfo *pInfo, CCameraOut *pOut );
struct CBaseCameraManager {
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual void v08();
	virtual void v09();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual const CCameraInfo *GetCameraInfo();
};
CCameraOut *GetCameraOut( CBaseCameraManager *pMgr ) { static CCameraOut s_out; ConvertCamera( pMgr->GetCameraInfo(), &s_out ); return &s_out; }
