#pragma once
#include "../../common/define.h"

enum E_OptionRoot_Status
{
	EORS_None,
	EORS_Check,
	EORS_Open,
	EORS_ChangeOption,
	EORS_OpenDamageEffect,
	EORS_SetDamageEffect,
	EORS_Finish
};

class CAutoProtect
{
public:
	CAutoProtect();
	~CAutoProtect();

public:
	BOOL OnProc();
	void Pause();
	void Resume();

public:
	BOOL OnPotionProc();
	BOOL OnPotionEquipProc();

	void StartOptionProc();
	BOOL OnChangeOptionProc();
private:
	BOOL m_bStop;

	int			m_nCurOptionIdx;
	int			m_nChangeOptionCount;
	E_OptionRoot_Status m_nOptionStatus;
};

extern CAutoProtect g_AutoProtect;

