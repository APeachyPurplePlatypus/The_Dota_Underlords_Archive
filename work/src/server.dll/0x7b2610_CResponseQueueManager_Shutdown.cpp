// src: FUN_007b2610 (CResponseQueueManager member: tear down owned object)
struct CQueueImpl;
void FUN_007b2510(CQueueImpl* p);
class CResponseQueueManager
{
public:
	char m_pad[0x18];
	CQueueImpl* m_pImpl;
	void Shutdown();
};
void CResponseQueueManager::Shutdown()
{
	if (m_pImpl)
	{
		FUN_007b2510(m_pImpl);
		m_pImpl = 0;
	}
}
