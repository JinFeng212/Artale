#pragma once
#include "../../common/define.h"

struct _stStarForceInfo
{
	DWORD		dwID;
	WCHAR		szName[MEDIUM_STRING_LEN];	
	int			nRecommendLevel;
	int			nStarForce;
//	BOOL		bGood;
};
class CStarForce
{
public:
	CStarForce();
	~CStarForce();

	int GetRecommendedStarforceLevel();
	BOOL IsInStarForce(UINT_PTR dwCurStarForce);
	BOOL IsOpenedDlg();
	BOOL OpenStarForceDlg();
	BOOL CloseStarForceDlg();
	BOOL RefreshStarForceList();
	BOOL EnterStarForceField(DWORD dwWorldId);

	_stStarForceInfo* GetStarForceField(int nStarForce);
	_stStarForceInfo* GetEnterableBestStarForce();
	void SelectStarforceWithWorldID(DWORD dwWorldID);
	void ShowMoreStarforceGroup();
	void PartyJoin();
	void SendPartyJoinRequest();
	UINT_PTR GetStarForceWarpPartyPopup();
	BOOL IsShowOnlyPublicMode();
	void ToggleOnlyPublicState();
	static void PrintStarForceList();
	UINT_PTR GetStarForceWarpPopupControl();
	BOOL SelectCanPartyJoinMode();
private:
	UINT_PTR GetStarForceWarpPopupField();
};
extern CStarForce g_StarForce;
