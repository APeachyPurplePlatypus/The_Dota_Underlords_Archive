// src: FUN_007f5f30 family (func_* entity: tag a member with two small constants, return true)
struct Tag_t { int m_n; };
void FUN_008044c0(Tag_t* p, int a, int b, int c);
class CFuncBase
{
public:
	char m_pad[0x4a8];
	Tag_t m_tag;
};
class CFuncConveyor : public CFuncBase
{
public:
	bool Init();
};
bool CFuncConveyor::Init()
{
	FUN_008044c0(&m_tag, 3, 4, 0);
	return true;
}
class CFuncVehicleClip : public CFuncBase
{
public:
	bool Init();
};
bool CFuncVehicleClip::Init()
{
	FUN_008044c0(&m_tag, 3, 15, 0);
	return true;
}
