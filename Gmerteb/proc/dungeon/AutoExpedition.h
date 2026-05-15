#pragma once
#include "../../../common/define.h"

enum E_Expedition_Status
{
	e_ExpeditionStatus_Decide,
	e_ExpeditionStatus_EnterDungeon,
	e_ExpeditionStatus_SelDGType,
	e_ExpeditionStatus_SelMode,
	e_ExpeditionStatus_Enter,
	e_ExpeditionStatus_Hunt,
	e_ExpeditionStatus_Finish,
};

enum E_Expedition_Type
{
	e_ExpeditionType_Zakum,
	e_ExpeditionType_Hontail,
	e_ExpeditionType_PinkBean,
	e_ExpeditionType_Female,
};

enum E_Exp_Circuit_Status
{
	e_Exp_Watch,
	e_Exp_Logout,
	e_Exp_SelCharac,
	e_Exp_StartGame,
	e_Exp_WaitLogin,
	e_Exp_Hunt,
	e_Exp_Finish
};

class CAutoExpedition
{
public:
	CAutoExpedition();
	~CAutoExpedition();

public:
	void InitStatus();
	BOOL IsExpeditionOpenTime(int &nStep);
	BOOL IsEnterable();
	BOOL IsExpditionCircuitRunning();
	void SetEnteredCount(int nEnterCount) { m_nEnterDungeonCount = nEnterCount; }
	BOOL OnProc();
	BOOL OnCircuitExpProc();

private:
	E_Expedition_Status m_nStatus;
	E_Expedition_Type	m_nType;
	DWORD	m_dwZakumFailCount;
	DWORD	m_dwHontailFailCount;
	DWORD	m_dwPinkBeanFailCount;
	DWORD	m_dwFemaleFailCount;

	DWORD	m_nEnterDungeonCount;
	int		m_nExpeditionStep;
	int		m_nTryEnterCount;

	E_Exp_Circuit_Status m_nExpStatus;
	int	m_nCurExpCharacIdx;
	int m_nPrevLoginedCharacIdx;

	int m_nExpModeStep;
	BOOL m_bExpCircuitFinished;
};

extern CAutoExpedition g_AutoExpedition;