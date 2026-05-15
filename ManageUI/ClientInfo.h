#pragma once

class CEmulatorInfo;
class CMClientSocket;

class CClientInfo
{
public:
	CClientInfo();
	CClientInfo(CMClientSocket* pClientSocket);
	~CClientInfo();

public:
	void Init();
	
	CMClientSocket* GetClientSocket();
	void SetClientSocket(CMClientSocket* pClientSocket);

	CString GetComName();
	void SetComName(CString sComputerName);

	CString GetCpuName();
	void SetCpuName(CString sCpuName);

	double GetCpuUsage();
	void SetCpuUsage(double dCpuUsage);

	__int64 GetMemoryFree();
	void SetMemoryFree(__int64 nMemoryUsage);

	__int64 GetMemoryTotal();
	void SetMemoryTotal(__int64 nMemoryTotal);

	CString GetGpuName();
	void SetGpuName(CString sGpuName);

	int GetGpuUsage();
	void SetGpuUsage(int nGpuUsage);

	int GetGpuMemoryUsage();
	void SetGpuMemoryUsage(int nGpuMemoryUsage);

	int GetGpuMemoryTotal();
	void SetGpuMemoryTotal(int nGpuMemoryTotal);
	
	CEmulatorInfo* GetEmulatorByNo(int nEmulNo, int nSubNo);
	CEmulatorInfo* AddEmulator(CEmulatorInfo* pEmulator);
	CEmulatorInfo* ModifyEmulator(CEmulatorInfo* pEmulator);
	void DeleteEmulator(int nEmulNo);
	void CleanEmulator();

	int GetEmulatorCount();
	CEmulatorInfo* GetEmulatorByIndex(int nIndex);

	int GetHunttingCount();
	float GetAverageLevel();
	__int64 GetSumMoney(BOOL bRedMoney = FALSE);
	__int64 GetGoldProduction(BOOL bRedGold = FALSE);
	float GetMemoryPercent();
	float GetGpuMemoryPercent();
	void SetGabageClient() { m_bGabageClient = TRUE; }
	BOOL IsGabageClient() { return m_bGabageClient; }
private:
	CMClientSocket*			m_pClientSocket;
	CString					m_sComName;
	CString					m_sCpuName;
	double					m_dCpuUsage;
	__int64					m_nMemoryFree;
	__int64					m_nMemoryTotal;
	CString					m_sGpuName;
	int						m_nGpuUsage;
	int						m_nGpuMemoryUsage;
	int						m_nGpuMemoryTotal;

	vector<CEmulatorInfo*>	m_aryEmulators;

	BOOL					m_bGabageClient;
};

