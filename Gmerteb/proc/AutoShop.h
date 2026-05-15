#pragma once
#include "../../common/define.h"
#include "../core/Shop.h"

enum E_BOOST_REWARD_STATUS
{
	E_BOOST_DUTY_CHECK,
	E_BOOST_DUTY_BOOST,
	E_BOOST_DUTY_OPEN,
	E_BOOST_DUTY_CLOSE,
	E_BOOST_DUTY_FINISH
};

enum E_CHARGE_AUTO_PLAY_TIME
{
	e_ChargeAutoPlayTime_Use,
	e_ChargeAutoPlayTime_Close,
	e_ChargeAutoPlayTime_Num,
};

enum E_INVEN_PROC_STATUS
{
	e_InvenProcStatus_None,
	e_InvenProcStatus_ReturnTown,
	e_InvenProcStatus_SelectTown,
	e_InvenProcStatus_Teleport,
	e_InvenProcStatus_TeleConfirm,
	e_InvenProcStatus_CloseMoveComplete,
	e_InvenProcStatus_Open,
	e_InvenProcStatus_UseRetureSheet,
	e_InvenProcStatus_OpenShop,
	e_InvenProcStatus_ChangeGoodsTab,
	e_InvenProcStatus_BuyReturnSheet,
	e_InvenProcStatus_CloseShop,
	e_InvenProcStatus_Disassemble,
	e_InvenProcStatus_Sell,
	e_InvenProcStatus_Close,
	e_InvenProcStatus_Num,
};

enum E_DISASSEMBLE_STATUS
{
	e_DisassembleStatus_Open,
	e_DisassembleStatus_Start,
	e_DisassembleStatus_Confirm,
	e_DisassembleStatus_OpenAutoSetting,
	e_DisassembleStatus_Dissasem,
	e_DisassembleStatus_Deactivate,
	e_DisassembleStatus_Unique,
	e_DisassembleStatus_Result,
	e_DisassembleStatus_Close,
	e_DisassembleStatus_Num,
};

enum E_SELL_STATUS
{
	e_SellStatus_Open,
	e_SellStatus_Start,
	e_SellStatus_SellItem,
	e_SellStatus_OpenAutoSetting,
	e_SellStatus_Deactivate,
	e_SellStatus_Confirm,
	e_SellStatus_PotionTab,
	e_SellStatus_Potion2,
	e_SellStatus_Potion3,
	e_SellStatus_SetPotionLevel,
	e_SellStatus_ReConfirm,
	e_SellStatus_Close,
	e_SellStatus_Sell,
	e_SellStatus_Num,
};

enum E_BUY_STATUS
{
	e_BuyStatus_None,
	e_BuyStatus_Open,
	e_BuyStatus_ChangeMain,
	e_BuyStatus_ChangeHpSub,
	e_BuyStatus_ChangeMpSub,
	e_BuyStatus_ChangeGoodsSub,
	e_BuyStatus_BuyHp,
	e_BuyStatus_BuyMp,
	e_BuyStatus_ReturnSheet,
	e_BuyStatus_Close,
	e_BuyStatus_Num,
};

enum E_BUY_DG_SHEET_STATUS
{
	e_DGBuyStatus_None,
	e_DGBuyStatus_Check,
	e_DGBuyStatus_ReCheck,
	e_DGBuyStatus_Open,
	e_DGBuyStatus_Buy,
	e_DGBuyStatus_Close
};

enum E_MINITICKET_STATUS
{
	e_MiniTicketStatus_Init,
	e_MiniTicketStatus_OpenShop,
	e_MiniTicketStatus_ChangeMainTab,
	e_MiniTicketStatus_ChangeSubTab,
	e_MiniTicketStatus_InsertCard,
	e_MiniTicketStatus_ClickAllBuy,
	e_MiniTicketStatus_ClickPrepareConfirm,
	e_MiniTicketStatus_ClickBuy,
	e_MiniTicketStatus_ClickBuyConfirm,
	e_MiniTicketStatus_ClickSuccessConfirm,
	e_MiniTicketStatus_CloseCashShop,
};

enum E_CHOICEBOX_STATUS
{
	e_ChoiceBoxStatus_Decide,
	e_ChoiceBoxStatus_Open,
	e_ChoiceBoxStatus_ItemPopup,
	e_ChoiceBoxStatus_Check,
	e_ChoiceBoxStatus_IncreaseMax,
	e_ChoiceBoxStatus_Click,
	e_ChoiceBoxStatus_Close,
};

enum E_RANDOMBOX_STATUS
{
	e_RandomBoxStatus_Decide,
	e_RandomBoxStatus_Open,
	e_RandomBoxStatus_Close,
};

enum E_NEW_TREASUREBOX_STATUS
{
	e_NewTreasureBox_Decide,
	e_NewTreasureBox_Open,
	e_NewTreasureBox_ClickBox,
	e_NewTreasureBox_BuyBox,
	e_NewTreasureBox_Close,
	e_NewTreasureBox_Fail,
	e_NewTreasureBox_CloseDialog
};

class CAutoShop
{
public:
	CAutoShop();
	~CAutoShop();

public:
	void InitDisassembleStatus(BOOL bFinished = FALSE);
	void InitStatus();
	BOOL OnProc();

	void BuyReturnSheet();
	BOOL IsSellAutoSettingValid(BOOL bDissasem = FALSE);
	BOOL OnChargeAutoPlayTimeProc();
	BOOL ChangeItemSellSetting();
	BOOL OnUseMesoTicketProc();
	BOOL OnBuySubWeaponProc();
	ShopItemInfo* GetGoldLeafItemToBuy(int& nCount);
	BOOL OnBuyShopItemProc();
	void InitShopSettingChange();
	BOOL IsOpeningNewTreasureBox();
	BOOL OnInvenProc();
	BOOL OnBuyPotionProc();
private:
	BOOL OnRestRewardProc();
	BOOL OnConnectionRewardProc();
	BOOL OnRecvPostProc();
	BOOL OnDailyDutyRewardProc();
	BOOL OnDutyRewardProc();
	BOOL OnDisassembleProc();
	BOOL OnSellItemProc();
	BOOL OnSellNormalAbrasiveProc();
	int GetBuyHpPotionCount();
	int GetBuyMpPotionCount();
	int GetBuyPotionLevel(E_PotionBuyType nBuyType);
	BOOL OnSkillPointProc();
	BOOL OnMountSkillProc();
	BOOL OnTreasureBoxProc();

	BOOL OnOpenNewTreasureBoxProc();			// 3000만 메소짜리 11개상자를 여는 프로크
	int GetJobSelectBoxIndexByJob(DWORD dwJob);
	BOOL OnOpenQuestRewardBoxProc();
	BOOL OpenBoxPackageProc();
	BOOL OpenChoiceBoxPackageProc();
	BOOL OnOpenQuestRewardRandomBoxProc();
	BOOL OnBuyFeverBuffProc();
	BOOL OnExpandSlotProc();
	BOOL OnBuyMiniTicketProc();
	BOOL OnQuestThemeRewardProc();
	BOOL OpenBoostDutyProc();

	UINT_PTR GetInactiveSellButtton(DWORD& dwBtnOffset);
	UINT_PTR GetDeactivateSellButton();
	UINT_PTR GetInactiveDisassemButtton();
	UINT_PTR GetDeactivateDisassemButton();
private:
	E_CHARGE_AUTO_PLAY_TIME m_nChargeStatus;
	E_INVEN_PROC_STATUS		m_nInvenProcStatus;
	E_DISASSEMBLE_STATUS	m_nDisassembleStatus;
	E_SELL_STATUS			m_nSellStatus;
	E_SELL_STATUS			m_nAbrasiveSellState;
	E_BUY_STATUS			m_nBuyStatus;
	E_BUY_STATUS			m_nGoldBuyStatus;
	E_BUY_DG_SHEET_STATUS			m_nGoldLeafStatus;
	int						m_nInvenProcCount;
	E_TREASURE_STATUS		m_nTreasureStatus;
	E_MINITICKET_STATUS		m_nMiniTicketStatus;
	E_CHOICEBOX_STATUS		m_nChoiceBoxStatus;
	E_RANDOMBOX_STATUS		m_nRandomBoxStatus;
	E_CHOICEBOX_STATUS		m_nChoiceBoxPackage;
	BOOL					m_bBuyReturnSheet;
	E_NEW_TREASUREBOX_STATUS m_nNewTreasureBoxStatus;
	E_BOOST_REWARD_STATUS	m_nBoostStatus;

	BOOL					m_bClassOptionChoiceBox;
	BOOL					m_bIsJobSelectBox;
	BOOL					m_bIsWhiteWeaponBox;
	int						m_nAbrasiveCheckCount;
	QWORD					m_dwPrevSellTick;
	QWORD					m_dwLastAbrasiveSellTick;
	BOOL					m_bNewTreasureBoxBuyed;
	BOOL					m_bDisassembledOnce;

	int						m_nSellBtnCount;
	int						m_arySellButtonList[30];

	int						m_nDisassemBtnCount;
	int						m_aryDisassemButtonList[30];

	BOOL					m_bChangedSellItemSetting;
	BOOL					m_bChangedDisassemItemSetting;
	ShopItemInfo* m_pSubWBoxItemInfo;
	PShopItemInfo m_pGoldLeafBuyItem;
};

extern CAutoShop g_AutoShop;
