// src: FUN_7fb390 RTTI CGameInstructorSaveRestoreBlockHandler
class CRestore { public:
 virtual void V0();
 virtual void V1();
 virtual void V2();
 virtual void V3();
 virtual void V4();
 virtual void V5();
 virtual void V6();
 virtual void V7();
 virtual void V8();
 virtual void V9();
 virtual void V10();
 virtual void V11();
 virtual void V12();
 virtual void V13();
 virtual void V14();
 virtual unsigned short V15();
};
extern unsigned short g_us;
class CGameInstructorSaveRestoreBlockHandler { public: void* unk0; bool m_b; void F(CRestore* r); };
static_assert(__builtin_offsetof(CGameInstructorSaveRestoreBlockHandler, m_b) == 0x8, "layout");
unsigned short g_us;
void CGameInstructorSaveRestoreBlockHandler::F(CRestore* r) { m_b = r->V15() == g_us; }
