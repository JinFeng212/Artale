#pragma once
#include "../../common/define.h"

enum E_JewelCombine_Status
{
	EJCS_None,
	EJCS_Start,
	EJCS_Open,
	EJCS_SelectTab,
	EJCS_Register,
	EJCS_Combine,
	EJCS_CloseResult,
};

class CJewelCombine
{
public:
	CJewelCombine();
	~CJewelCombine();

public:
	UINT_PTR GetFieldJewelRenewal();
	UINT_PTR GetJewelRenewalCtrl();
	UINT_PTR GetJewelRenewal();
	UINT_PTR GetJewelCombineRenewal();
	int GetJewelRenewalTabIndex();
	BOOL SelectCombineTab(int nCount);
	UINT_PTR GetRegisteredItem(int nIdx);
	QWORD GetCombineMethoAmount();
	int GetRegisteredCount();
	int GetRegisteredJewelCount(PItemInfo pItemInfo);
	int GetEqualJewelCount(PItemInfo pItemInfo);
	int GetEmptyJewelSlotIdx();
	PItemInfo GetRegisterableItem(BOOL bUnOpenCheck = FALSE);
	void SelectSlotCombine(UINT_PTR dwBagSlot, PItemInfo pItemInfo);
	void JewelCombineOnUp();
	UINT_PTR GetJewelCombineResultPopup();
	void CloseCombineResultPopup();
	UINT_PTR GetBagSlotRenewal(PItemInfo pItemInfo);
public:
	BOOL OnCombineProc();
	void StartProc();
	BOOL IsCombineFinished() { return m_bCombineFinished; }
private:
	E_JewelCombine_Status m_nCombineStatus;
	BOOL m_bCombineFinished;
	int m_nTabTryIndex;
};

extern CJewelCombine g_JewelCombine;