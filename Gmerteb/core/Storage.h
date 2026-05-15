#pragma once
#include "../../common/define.h"

enum E_Storage_Status
{
	e_Storage_None,
	e_Storage_Check,
	e_Storage_Start,

	e_Storage_OpenShop,
	e_Storage_BuySheet,
	e_Storage_UseSheet,
	e_Storage_CheckTownReturn,

	e_Storage_Move,
	e_Storage_Open,
	e_Storage_SelectNPC,
	e_Storage_AutoMove,
	e_Storage_ConfirmMove,
	e_Storage_Moving,
	e_Storage_ContactNPC,
	e_Storage_Deposit,
	e_Storage_InputMoney,
	e_Storage_ConfirmDeposit,
	e_Storage_SelectTown,
	e_Storage_Close
};

enum E_MoveNPC_Status
{
	e_MNPC_None,
	e_MNPC_Start,
	e_MNPC_Move,
	e_MNPC_QuestMove,
	e_MNPC_Open,
	e_MNPC_SelectNPC,

	e_MNPC_Teleport,
	e_MNPC_SelectMap,

	e_MNPC_AutoMove,
	e_MNPC_ConfirmMove,
	e_MNPC_Moving,
	e_MNPC_RandomTel1,
	e_MNPC_RandomTel2,
	e_MNPC_Close
};

class CStorage
{
public:
	CStorage();
	~CStorage();

public:
	UINT_PTR GetStorageNPCNavigationListItem();
	UINT_PTR GetFirstNPCNavigationListItem();
	void SetFirstNPCItem();
	void SetStorageNPCItem();
	void SetSelectNPC(UINT_PTR dwListItem, BOOL bActive);
	void AutoMoveOnUp();
	void MoveConfirmOnUp();
	void ContactStorageNPC(UINT_PTR dwNearestNPC);
	UINT_PTR FieldGetStorage();
	void DepositMoneyOnUp();
	void DepositRedMesoOnUp();
	UINT_PTR FieldGetStoragePopup();
	UINT_PTR GetStoragePopupCtrl();
	UINT_PTR GetMoneyTransactionCtrl();
	void SelectNumberButton(int nNumberCnt);
	QWORD GetStorageDepositMoney();
	void SetMaxDepositMoney();
	void ConfirmDeposit();
	void SetCacheValue(QWORD qwValue);
	QWORD GetStorageGoldMoney();
	QWORD GetStorageBonusGold();
	void CloseStorage();
	void StopMoveNPCProc();
	BOOL IsStorageSaved() { return m_bStrageDeposited; }
	void SetStorageSaved(BOOL bSaved);

	void StartProc();
	void StartProc2();

private:
	E_Storage_Status m_nStatus;
	E_MoveNPC_Status m_nMoveNPCStatus;
	__int64	m_qwAmountToDeposit;
	__int64	m_qwBonusToDeposit;
	BOOL	m_bStrageDeposited;

public:
	BOOL OnProc();
	BOOL OnMoveNpcProc();
	E_MoveNPC_Status GetCurMoveNPCStatus() { return m_nMoveNPCStatus; }
	BOOL IsMovingNPC();
	BOOL IsCircleStarted();
	BOOL OnStarforce75Proc();
};

extern CStorage g_Storage;