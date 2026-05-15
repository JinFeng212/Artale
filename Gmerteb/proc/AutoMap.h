#pragma once
#include "../../common/define.h"

enum E_NoTeleportStatus
{
	e_NoTeleportStatus_Decide,
	e_NoTeleportStatus_OpenShop,
	e_NoTeleportStatus_ChangeMain,
	e_NoTeleportStatus_ChangeHpSub,
	e_NoTeleportStatus_ChangeMpSub,
	e_NoTeleportStatus_ChangeGoodsSub,
	e_NoTeleportStatus_BuyReturnSheet,
	e_NoTeleportStatus_CloseShop,
	e_NoTeleportStatus_UseRetureSheet,

	e_NoTeleportStatus_OpenStarForce,
	e_NoTeleportStatus_EnterStarForce,
};

class CAutoMap
{
public:
	CAutoMap();
	~CAutoMap();

public:
	void InitStatus();
	BOOL EscapeClosedArea();
	BOOL OnNoTeleportProc();

	BOOL OnReturnTownProc();
	void ReturnTown();
private:
	E_NoTeleportStatus	m_nNoTeleportStatus;

	BOOL m_bReturnTown;
};

extern CAutoMap g_AutoMap;

