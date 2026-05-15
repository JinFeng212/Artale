#pragma once
#include "../../common/define.h"

enum E_TREASUREBOX_50_STATUS
{
	e_TreasureBox50_Decide,
	e_TreasureBox50_Open,
	e_TreasureBox50_ClickBox,
	e_TreasureBox50_BuyBox,
	e_TreasureBox50_Fail,
	e_TreasureBox50_Forbidden,
	e_TreasureBox50_Close,
	e_TreasureBox50_CloseDialog,
	e_TreasureBox50_Equip,
	e_TreasureBox50_Finish
};

class CAutoBuyTreasureOnce
{
public:
	CAutoBuyTreasureOnce();
	~CAutoBuyTreasureOnce();

public:
	void InitStatus(BOOL bInitCount);
	BOOL IsOpeningTreasureBox50();
	BOOL IsBuyed() { return m_bBuyedOnce; }
	void SetBuyed(BOOL bBuyed) { m_bBuyedOnce = bBuyed; }

	void StartSubWeaponTreasure();
	BOOL OnOpenTreasureBox50Proc();			// 
	BOOL OnOpenSubWeaponTreasureProc();
	BOOL IsSubWeaponFashion();
	BOOL OnOpenSuperTreasureBoxProc();
private:
	E_TREASUREBOX_50_STATUS m_nTreasureBox50Status;
	E_TREASUREBOX_50_STATUS m_nSuperBoxStatus;
	E_TREASUREBOX_50_STATUS m_nTreasureSubBoxStatus;
	BOOL	m_bBuyedOnce;
	BOOL	m_bSuperBuyed;
};

extern CAutoBuyTreasureOnce g_AutoBuyTreasureOnce;

