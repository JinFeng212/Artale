// MajorDlg.cpp : implementation file
//

#include "stdafx.h"
#include "AutoUI.h"
#include "MajorDlg.h"
#include "afxdialogex.h"
#include "../common/CryString.h"
#include "SettingDlg.h"
#include "AutoUIDlg.h"

// CMajorDlg dialog

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNAMIC(CMajorDlg, CDialogEx)

CMajorDlg::CMajorDlg(CWnd* pParent /*=NULL*/)
	: CChildPageDlg(IDD_MAJOR_PAGE, pParent)
{
	m_nServer = 0;
	m_brushRed = new CBrush(RGB(255, 0, 0));
}

CMajorDlg::~CMajorDlg()
{
}

void CMajorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CBO_CONTINENT, m_cboContinent);
	DDX_Control(pDX, IDC_CBO_SERVER, m_cboServer);
	DDX_Control(pDX, IDC_CBO_CHARACTER, m_cboCharacter);
	DDX_Control(pDX, IDC_CBO_CHANNEL1, m_cboChannel1);
	DDX_Control(pDX, IDC_CBO_CHANNEL2, m_cboChannel2);
	DDX_Control(pDX, IDC_CBO_CHANNEL3, m_cboChannel3);
	DDX_Control(pDX, IDC_CBO_REST_REWARD_TYPE, m_cboRestRewardType);
	DDX_Control(pDX, IDC_CBO_CHARACTER_JOB, m_cboCharacterJob);
	DDX_Control(pDX, IDC_CBO_CHARACTER_CHANGE_RANGE, m_ctrlCharacterChangeRange);
	DDX_Control(pDX, IDC_CBO_MAIL_CHARACNO, m_ctrlMailCharacNo);
	DDX_Control(pDX, IDC_CBO_PET_POTION_PER, m_ctrlPetPotionPer);
}


BEGIN_MESSAGE_MAP(CMajorDlg, CDialogEx)
	ON_CBN_SELCHANGE(IDC_CBO_CONTINENT, &CMajorDlg::OnSelchangeCboContinent)
	ON_BN_CLICKED(IDC_BTN_SAVE_THIS_ALL, &CMajorDlg::OnBnClickedBtnSaveThisAll)
	ON_BN_CLICKED(IDC_CHK_USE_TELEPORT_HUNT, &CMajorDlg::OnBnClickedChkUseTeleportHunt)
	ON_BN_CLICKED(IDC_RDO_TELEPORT_ONLY_UPDOWN, &CMajorDlg::OnBnClickedRdoTeleportOnlyUpdown)
	ON_BN_CLICKED(IDC_RDO_TELEPORT_ALLTIME, &CMajorDlg::OnBnClickedRdoTeleportAlltime)
	ON_WM_CTLCOLOR()
	ON_WM_CTLCOLOR()
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_CBN_SELCHANGE(IDC_CBO_PET_POTION_PER, &CMajorDlg::OnCbnSelchangeCboPetPotionPer)
END_MESSAGE_MAP()


// CMajorDlg message handlers


BOOL CMajorDlg::OnInitDialog()
{
	CChildPageDlg::OnInitDialog();

	::SetWindowTheme(GetDlgItem(IDC_CHK_PICK_ALL_ITEM)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_CREATE_ONLY_MALE)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_CREATE_ONLY_FEMALE)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_CREATE_AS_BURNING)->GetSafeHwnd(), L"", L"");

	InitControls();

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}

void CMajorDlg::OnSelchangeCboContinent()
{
	RefreshServerList();
}

void CMajorDlg::InitControls()
{
	CString strItem;

	m_cboRestRewardType.AddString(L"全部");
	m_cboRestRewardType.AddString(L"3階段以下");
	m_cboRestRewardType.AddString(L"4階段以下");
	m_cboRestRewardType.AddString(L"5階段以下");
	m_cboRestRewardType.AddString(L"6階段以下");
	m_cboRestRewardType.AddString(L"7階段以下");
	m_cboRestRewardType.AddString(L"8階段以下");
	m_cboRestRewardType.SetCurSel(0);

	m_ctrlMailCharacNo.AddString(L"全部");
	for (int i = 0;i < 7; i++)
	{
		CString strVal;
		strVal.Format(_T("%d"), i + 1);
		m_ctrlMailCharacNo.AddString(strVal);
	}

//	RefreshServerList();

	gCryString(GD_INT_FORMAT_STR);
	CString strIntFormat = g_strGD_INT_FORMAT_STR;
	for (int i = 0; i < MAX_CHARACTER_SLOT_COUNT; i++)
	{
		strItem.Format(strIntFormat, i + 1);
		m_cboCharacter.AddString(strItem);
	}
	m_cboCharacter.SetCurSel(0);

	for (int i = e_JobType_None; i < e_JobType_Num; i++)
		m_cboCharacterJob.AddString(g_aryCharacterJobString[i]);

	m_cboCharacterJob.SetCurSel(0);

	m_cboChannel1.AddString(_T("None"));
	m_cboChannel2.AddString(_T("None"));
	m_cboChannel3.AddString(_T("None"));
	for (int i = 0; i < MAX_CHANNEL_COUNT; i++)
	{
		strItem.Format(_T("%d"), i + 1);
		m_cboChannel1.AddString(strItem);
		m_cboChannel2.AddString(strItem);
		m_cboChannel3.AddString(strItem);
	}

	for (int i = 0; i < GD_CHARACTER_CHANGE_RANGE; i++)
	{
		strItem.Format(_T("%d"), i + 1);
		m_ctrlCharacterChangeRange.AddString(strItem);
	}
	m_ctrlCharacterChangeRange.SetCurSel(0);

	m_cboChannel1.SetCurSel(0);
	m_cboChannel2.SetCurSel(0);
	m_cboChannel3.SetCurSel(0);

	/*for (int i = e_RestRewardType_Exp; i < e_RestRewardType_Num; i++)
	{
		m_cboRestRewardType.AddString(g_aryRestRewardString[i]);
	}
	m_cboRestRewardType.SetCurSel(0);*/
	SET_CHECK(IDC_RDO_TELEPORT_ALLTIME, FALSE);
	SET_CHECK(IDC_RDO_TELEPORT_ONLY_UPDOWN, TRUE);

	m_ctrlPetPotionPer.AddString(_T("70%"));
	m_ctrlPetPotionPer.AddString(_T("90%"));
	m_ctrlPetPotionPer.SetCurSel(0);
}

void CMajorDlg::RefreshServerList()
{
	m_cboServer.ResetContent();

	int nContinent = m_cboContinent.GetCurSel();
	for (int i = 0; i < MAX_SERVER_COUNT; i++)
	{
		if (_tcslen(g_aryServerString[nContinent][i]) > 0)
			m_cboServer.AddString(g_aryServerString[nContinent][i]);
	}
	m_cboServer.SetCurSel(m_nServer);
}

void CMajorDlg::SaveSetting(AutoSetting* pAutoSetting)
{
	MajorSetting* pMajorSetting = &pAutoSetting->stMajorSetting;
	
	memset(pMajorSetting, 0, sizeof(MajorSetting));

	//pMajorSetting->dwContinent = m_cboContinent.GetCurSel();
	//pMajorSetting->dwServer = m_cboServer.GetCurSel();
	m_nServer = pMajorSetting->dwServer;
	pMajorSetting->dwCharacter = m_cboCharacter.GetCurSel();
	
	pMajorSetting->bFixChannel = GET_CHECK(IDC_CHK_FIX_CHANNEL);
	pMajorSetting->dwChannel1 = m_cboChannel1.GetCurSel();
	pMajorSetting->dwChannel2 = m_cboChannel2.GetCurSel();
	pMajorSetting->dwChannel3 = m_cboChannel3.GetCurSel();
	pMajorSetting->bAutoChangeChannel = GET_CHECK(IDC_CHK_AUTO_CHANGE_CHANNEL);

	pMajorSetting->bMatchless = GET_CHECK(IDC_CHK_MATCHLESS);
	pMajorSetting->bPickAllItem = GET_CHECK(IDC_CHK_PICK_ALL_ITEM);
	pMajorSetting->bAutoEquip = GET_CHECK(IDC_CHK_AUTO_EQUIP);
	pMajorSetting->bAutoSkillPoint = GET_CHECK(IDC_CHK_AUTO_SKILL_POINT);
	pMajorSetting->bAutoRune = GET_CHECK(IDC_CHK_AUTO_RUNE);
	pMajorSetting->bAutoFever = GET_CHECK(IDC_CHK_AUTO_FEVER);
	pMajorSetting->bAutoSell = GET_CHECK(IDC_CHK_AUTO_SELL);
	pMajorSetting->bAutoDisassemble = GET_CHECK(IDC_CHK_AUTO_DISASSEMBLE);
	pMajorSetting->bAutoMountSkill = GET_CHECK(IDC_CHK_AUTO_MOUNT_SKILL);
	pMajorSetting->bRestReward = GET_CHECK(IDC_CHK_REST_REWARD);
	pMajorSetting->bEventReward = GET_CHECK(IDC_CHK_EVENT_DUTY_REWARD);
	pMajorSetting->dwRestRewardType = m_cboRestRewardType.GetCurSel();
	pMajorSetting->bAbsenceReward = GET_CHECK(IDC_CHK_ABSENCE_REWARD);
	pMajorSetting->nPetPotionPer = m_ctrlPetPotionPer.GetCurSel();
	pMajorSetting->bTaskReward = GET_CHECK(IDC_CHK_TASK_REWARD);
	pMajorSetting->bQuestReward = GET_CHECK(IDC_CHK_QUEST_REWARD);
	pMajorSetting->bFreeTreasure = GET_CHECK(IDC_CHK_FREE_TREASURE);
	pMajorSetting->bRecvPost = GET_CHECK(IDC_CHK_RECV_POST);
	pMajorSetting->bUseUIQuest = GET_CHECK(IDC_CHK_AUTO_CONNECT);
	pMajorSetting->bReviveOrgPos = GET_CHECK(IDC_CHK_REVIVE_ORG_POS);
	pMajorSetting->bUseTeleport = GET_CHECK(IDC_CHK_USE_TELEPORT);
	pMajorSetting->bUseGuildAttendance = GET_CHECK(IDC_CHK_BUY_MINI_TICKET);
	pMajorSetting->bForgeEquip = GET_CHECK(IDC_CHK_FORGE_EQUIP);
	pMajorSetting->bOpenChoiceBox = GET_CHECK(IDC_CHK_OPEN_CHOICE_BOX);
	int nCurSel = m_cboCharacterJob.GetCurSel();
	if (nCurSel == 38)
		pMajorSetting->dwCharacterJob = e_JobType_SiaAstelle;
	else if (nCurSel == 39)
		pMajorSetting->dwCharacterJob = e_JobType_Hoyoung;
	else if (nCurSel == 40)
		pMajorSetting->dwCharacterJob = e_JobType_Kanna;
	else if (nCurSel == 41)
		pMajorSetting->dwCharacterJob = e_JobType_Hayato;
	else if (nCurSel == 42)
		pMajorSetting->dwCharacterJob = e_JobType_Lynn;
	else if (nCurSel == 43)
		pMajorSetting->dwCharacterJob = e_JobType_Erel;
	else if (nCurSel == 44)
		pMajorSetting->dwCharacterJob = e_JobType_Lel;
	else if(nCurSel == 45)
		pMajorSetting->dwCharacterJob = e_JobType_Kain;
	else
		pMajorSetting->dwCharacterJob = nCurSel;
	pMajorSetting->bEnchanEquip = GET_CHECK(IDC_CHK_ENCHANT_EQUIP);

	pMajorSetting->bUseMagicalMove = GET_CHECK(IDC_CHK_USE_TELEPORT_HUNT);
	pMajorSetting->bTeleportNoCheckUser = GET_CHECK(IDC_CHK_TELEPORT_NO_CHECK_USER);
	//pMajorSetting->bMagicalMoveOnlyUpDown = GET_CHECK(IDC_RDO_TELEPORT_ONLY_UPDOWN);
	pMajorSetting->bMagicalMoveOnlyUpDown = FALSE;
	pMajorSetting->bStealSkill = GET_CHECK(IDC_CHK_STEAL_SKILL);

	pMajorSetting->bIgnoreSkillCoolTime = GET_CHECK(IDC_CHK_IGNORE_COOLTIME);
	pMajorSetting->dwStealSkillLevel = GetDlgItemInt(IDC_EDT_STEAL_SKILL_LEVEL);

	pMajorSetting->bMakeAsBurningCharacter = GET_CHECK(IDC_CHK_CREATE_AS_BURNING);
	//pMajorSetting->bMakeBurningCharacterAll = GET_CHECK(IDC_CHK_MAKE_BURNING_ALL);

	pMajorSetting->bCreateOnlyMale = GET_CHECK(IDC_CHK_CREATE_ONLY_MALE);
	pMajorSetting->bCreateOnlyFemale = GET_CHECK(IDC_CHK_CREATE_ONLY_FEMALE);

	pMajorSetting->bAutoChargeAutoHuntTime = GET_CHECK(IDC_CHK_CHARGE_AUTOHUNT_TIME);

	pMajorSetting->bCalcMapleAdventure = GET_CHECK(IDC_CHK_CALC_MAPLE_ADVENTURE);
	pMajorSetting->bCheckRemainDate = GET_CHECK(IDC_CHK_CHECK_REMAIN_DATE);
	pMajorSetting->nRemainDateVal = GET_WND_INT(IDC_EDT_REMAIN_DATE_VAL);
	pMajorSetting->bOpenAdventureBox = GET_CHECK(IDC_CHK_OPEN_ADVENTURE_BOX);
	pMajorSetting->dwMagicTeleportWaitTime = GetDlgItemInt(IDC_EDT_MAGIC_TELEPORT_WAIT_TIME);
	pMajorSetting->dwMagicTeleportWaitTimeTo = GetDlgItemInt(IDC_EDT_MAGIC_TELEPORT_WAIT_TIME_TO);
	if (pMajorSetting->dwMagicTeleportWaitTimeTo < pMajorSetting->dwMagicTeleportWaitTime)
		pMajorSetting->dwMagicTeleportWaitTimeTo = pMajorSetting->dwMagicTeleportWaitTime;
	pMajorSetting->bBuyFeverBuff = GET_CHECK(IDC_CHK_BUY_FEVER_BUFF);
	pMajorSetting->bBuyMesoReward = GET_CHECK(IDC_CHK_BUY_MESO_REWARD);
	pMajorSetting->bNeverReceiveLevelupReward = GET_CHECK(IDC_CHK_NEVER_RECEIVE_LEVELUP_REWARD);
	pMajorSetting->bReceiveFootstepMission = GET_CHECK(IDC_CHK_RECEIVE_GROWTH_FOOTSTEP);
	pMajorSetting->bNotWaitRecvMapleAdventure = GET_CHECK(IDC_CHK_RECVALL_MAPLE_ADVENTURE_NOTWAIT);
	pMajorSetting->dwChangeCharacterRange = m_ctrlCharacterChangeRange.GetCurSel() + 1;

	pMajorSetting->bSellNormalAbrasive = GET_CHECK(IDC_CHK_SELL_NORMAL_ABRASIVE);
	pMajorSetting->bUseMagicTeleportAutoplay = GET_CHECK(IDC_CHK_USE_MAGIC_TEELPORT_AUTOPLAY);
	pMajorSetting->bPickAll5SecFadai = GET_CHECK(IDC_CHK_PICK_5SEC_FADAI);
	pMajorSetting->bUseSiaCustomSkill = GET_CHECK(IDC_CHK_SIA_CUSTOM_SKILL);
	pMajorSetting->bRecheckEquip = GET_CHECK(IDC_CHK_RECHECK_EQUIP);
	pMajorSetting->bUseRandomMagicTele = GET_CHECK(IDC_CHK_USE_MT_RANDOM);

	pMajorSetting->bDropJewelItems = GET_CHECK(IDC_CHK_DROP_JEWEL_ITEMS);
	pMajorSetting->bKeepRedJewel = GET_CHECK(IDC_CHK_KEEP_RED_JEWEL);
	pMajorSetting->bKeepBlueJewel = GET_CHECK(IDC_CHK_KEEP_BLUE_JEWEL);
	pMajorSetting->bKeepGreenJewel = GET_CHECK(IDC_CHK_KEEP_GREEN_JEWEL);
	pMajorSetting->bKeepYellowJewel = GET_CHECK(IDC_CHK_KEEP_YELLOW_JEWEL);
	pMajorSetting->bKeepPurpleJewel = GET_CHECK(IDC_CHK_KEEP_PURPLE_JEWEL);
	pMajorSetting->dwMailCharacterNo = m_ctrlMailCharacNo.GetCurSel();
	pMajorSetting->bEquipLelEvent = GET_CHECK(IDC_CHK_EQUIP_LEL_EVENT);
}

void CMajorDlg::LoadSetting(AutoSetting* pAutoSetting)
{
	MajorSetting* pMajorSetting = &pAutoSetting->stMajorSetting;

	//m_cboContinent.SetCurSel(pMajorSetting->dwContinent);

	//RefreshServerList();
	//m_cboServer.SetCurSel(pMajorSetting->dwServer);
	m_nServer = pMajorSetting->dwServer;

	m_cboCharacter.SetCurSel(pMajorSetting->dwCharacter);

	SET_CHECK(IDC_CHK_FIX_CHANNEL, pMajorSetting->bFixChannel);
	m_cboChannel1.SetCurSel(pMajorSetting->dwChannel1);
	m_cboChannel2.SetCurSel(pMajorSetting->dwChannel2);
	m_cboChannel3.SetCurSel(pMajorSetting->dwChannel3);
	SET_CHECK(IDC_CHK_AUTO_CHANGE_CHANNEL, pMajorSetting->bAutoChangeChannel);
	SET_CHECK(IDC_CHK_CHECK_REMAIN_DATE, pMajorSetting->bCheckRemainDate);
	if (pMajorSetting->nRemainDateVal == 0)
		pMajorSetting->nRemainDateVal = 2;
	SET_WND_INT(IDC_EDT_REMAIN_DATE_VAL, pMajorSetting->nRemainDateVal);

	SET_CHECK(IDC_CHK_MATCHLESS, pMajorSetting->bMatchless);
	SET_CHECK(IDC_CHK_PICK_ALL_ITEM, pMajorSetting->bPickAllItem);
	SET_CHECK(IDC_CHK_AUTO_EQUIP, pMajorSetting->bAutoEquip);
	SET_CHECK(IDC_CHK_AUTO_SKILL_POINT, pMajorSetting->bAutoSkillPoint);
	SET_CHECK(IDC_CHK_AUTO_RUNE, pMajorSetting->bAutoRune);
	SET_CHECK(IDC_CHK_AUTO_FEVER, pMajorSetting->bAutoFever);
	SET_CHECK(IDC_CHK_AUTO_SELL, pMajorSetting->bAutoSell);
	SET_CHECK(IDC_CHK_AUTO_DISASSEMBLE, pMajorSetting->bAutoDisassemble);
	SET_CHECK(IDC_CHK_AUTO_MOUNT_SKILL, pMajorSetting->bAutoMountSkill);
	SET_CHECK(IDC_CHK_REST_REWARD, pMajorSetting->bRestReward);
	SET_CHECK(IDC_CHK_EVENT_DUTY_REWARD, pMajorSetting->bEventReward);
	m_cboRestRewardType.SetCurSel(pMajorSetting->dwRestRewardType);
	SET_CHECK(IDC_CHK_ABSENCE_REWARD, pMajorSetting->bAbsenceReward);
	m_ctrlPetPotionPer.SetCurSel(pMajorSetting->nPetPotionPer);
	SET_CHECK(IDC_CHK_TASK_REWARD, pMajorSetting->bTaskReward);
	SET_CHECK(IDC_CHK_QUEST_REWARD, pMajorSetting->bQuestReward);
	SET_CHECK(IDC_CHK_FREE_TREASURE, pMajorSetting->bFreeTreasure);
	SET_CHECK(IDC_CHK_RECV_POST, pMajorSetting->bRecvPost);
	SET_CHECK(IDC_CHK_AUTO_CONNECT, pMajorSetting->bUseUIQuest);
	SET_CHECK(IDC_CHK_REVIVE_ORG_POS, pMajorSetting->bReviveOrgPos);
	SET_CHECK(IDC_CHK_USE_TELEPORT, pMajorSetting->bUseTeleport);
	SET_CHECK(IDC_CHK_BUY_MINI_TICKET, pMajorSetting->bUseGuildAttendance);
	SET_CHECK(IDC_CHK_FORGE_EQUIP, pMajorSetting->bForgeEquip);
	SET_CHECK(IDC_CHK_OPEN_CHOICE_BOX, pMajorSetting->bOpenChoiceBox);
	SET_CHECK(IDC_CHK_ENCHANT_EQUIP, pMajorSetting->bEnchanEquip);

	SET_CHECK(IDC_CHK_USE_TELEPORT_HUNT, pMajorSetting->bUseMagicalMove);
	SET_CHECK(IDC_CHK_TELEPORT_NO_CHECK_USER, pMajorSetting->bTeleportNoCheckUser);
	SET_CHECK(IDC_RDO_TELEPORT_ALLTIME, !pMajorSetting->bMagicalMoveOnlyUpDown);
	SET_CHECK(IDC_RDO_TELEPORT_ONLY_UPDOWN, pMajorSetting->bMagicalMoveOnlyUpDown);

	SET_CHECK(IDC_CHK_STEAL_SKILL, pMajorSetting->bStealSkill);
	SET_CHECK(IDC_CHK_CREATE_AS_BURNING, pMajorSetting->bMakeAsBurningCharacter);
	//SET_CHECK(IDC_CHK_MAKE_BURNING_ALL, pMajorSetting->bMakeBurningCharacterAll);

	SET_CHECK(IDC_CHK_IGNORE_COOLTIME, pMajorSetting->bIgnoreSkillCoolTime);
	SetDlgItemInt(IDC_EDT_STEAL_SKILL_LEVEL, pMajorSetting->dwStealSkillLevel);
	/*for (int i = 0; i < m_cboCharacterJob.GetCount(); i++)
	{
		DWORD dwData = m_cboCharacterJob.GetItemData(i);
		if (dwData == pMajorSetting->dwCharacterJob)
		{
			m_cboCharacterJob.SetCurSel(i);
			break;
		}
	}*/
	int nJobSel = 0;

	if (pMajorSetting->dwCharacterJob == e_JobType_SiaAstelle)
		nJobSel = 38;
	else if (pMajorSetting->dwCharacterJob == e_JobType_Hoyoung)
		nJobSel = 39;
	else if (pMajorSetting->dwCharacterJob == e_JobType_Kanna)
		nJobSel = 40;
	else if (pMajorSetting->dwCharacterJob == e_JobType_Hayato)
		nJobSel = 41;
	else if (pMajorSetting->dwCharacterJob == e_JobType_Lynn)
		nJobSel = 42;
	else if (pMajorSetting->dwCharacterJob == e_JobType_Erel)
		nJobSel = 43;
	else if (pMajorSetting->dwCharacterJob == e_JobType_Lel)
		nJobSel = 44;
	else if (pMajorSetting->dwCharacterJob == e_JobType_Kain)
		nJobSel = 45;
	else
		nJobSel = pMajorSetting->dwCharacterJob;

	m_cboCharacterJob.SetCurSel(nJobSel);

	SET_CHECK(IDC_CHK_CREATE_ONLY_MALE, pMajorSetting->bCreateOnlyMale);
	SET_CHECK(IDC_CHK_CREATE_ONLY_FEMALE, pMajorSetting->bCreateOnlyFemale);

	SET_CHECK(IDC_CHK_CHARGE_AUTOHUNT_TIME, pMajorSetting->bAutoChargeAutoHuntTime);

	SET_CHECK(IDC_CHK_CALC_MAPLE_ADVENTURE, pMajorSetting->bCalcMapleAdventure);
	SET_CHECK(IDC_CHK_OPEN_ADVENTURE_BOX, pMajorSetting->bOpenAdventureBox);
	SetDlgItemInt(IDC_EDT_MAGIC_TELEPORT_WAIT_TIME, pMajorSetting->dwMagicTeleportWaitTime);
	if (pMajorSetting->dwMagicTeleportWaitTimeTo < pMajorSetting->dwMagicTeleportWaitTime)
		pMajorSetting->dwMagicTeleportWaitTimeTo = pMajorSetting->dwMagicTeleportWaitTime;
	SetDlgItemInt(IDC_EDT_MAGIC_TELEPORT_WAIT_TIME_TO, pMajorSetting->dwMagicTeleportWaitTimeTo);
	SET_CHECK(IDC_CHK_BUY_FEVER_BUFF, pMajorSetting->bBuyFeverBuff);
	SET_CHECK(IDC_CHK_BUY_MESO_REWARD, pMajorSetting->bBuyMesoReward);
	SET_CHECK(IDC_CHK_NEVER_RECEIVE_LEVELUP_REWARD, pMajorSetting->bNeverReceiveLevelupReward);
	SET_CHECK(IDC_CHK_RECEIVE_GROWTH_FOOTSTEP, pMajorSetting->bReceiveFootstepMission);
	SET_CHECK(IDC_CHK_RECVALL_MAPLE_ADVENTURE_NOTWAIT, pMajorSetting->bNotWaitRecvMapleAdventure);
	if (pMajorSetting->dwChangeCharacterRange < 1 && pMajorSetting->dwChangeCharacterRange > 20)
		pMajorSetting->dwChangeCharacterRange = 1;
	m_ctrlCharacterChangeRange.SetCurSel(pMajorSetting->dwChangeCharacterRange - 1);

	SET_CHECK(IDC_CHK_SELL_NORMAL_ABRASIVE, pMajorSetting->bSellNormalAbrasive);
	SET_CHECK(IDC_CHK_USE_MAGIC_TEELPORT_AUTOPLAY, pMajorSetting->bUseMagicTeleportAutoplay);
	SET_CHECK(IDC_CHK_PICK_5SEC_FADAI, pMajorSetting->bPickAll5SecFadai);
	SET_CHECK(IDC_CHK_SIA_CUSTOM_SKILL, pMajorSetting->bUseSiaCustomSkill);
	SET_CHECK(IDC_CHK_RECHECK_EQUIP, pMajorSetting->bRecheckEquip);
	SET_CHECK(IDC_CHK_USE_MT_RANDOM, pMajorSetting->bUseRandomMagicTele);


	SET_CHECK(IDC_CHK_DROP_JEWEL_ITEMS, pMajorSetting->bDropJewelItems);
	SET_CHECK(IDC_CHK_KEEP_RED_JEWEL, pMajorSetting->bKeepRedJewel);
	SET_CHECK(IDC_CHK_KEEP_BLUE_JEWEL, pMajorSetting->bKeepBlueJewel);
	SET_CHECK(IDC_CHK_KEEP_GREEN_JEWEL, pMajorSetting->bKeepGreenJewel);
	SET_CHECK(IDC_CHK_KEEP_YELLOW_JEWEL, pMajorSetting->bKeepYellowJewel);
	SET_CHECK(IDC_CHK_KEEP_PURPLE_JEWEL, pMajorSetting->bKeepPurpleJewel);
	SET_CHECK(IDC_CHK_EQUIP_LEL_EVENT, pMajorSetting->bEquipLelEvent);
	m_ctrlMailCharacNo.SetCurSel(pMajorSetting->dwMailCharacterNo);

	RefreshTeleportHuntMode();
}

void CMajorDlg::OnBnClickedBtnSaveThisAll()
{
	CSettingDlg* pSettingDlg = theMainDlg->GetSettingDlg();
	pSettingDlg->SaveThisSettingToAll(e_Setting_Major);
}

void CMajorDlg::RefreshTeleportHuntMode()
{
	ENABLE_WINDOW(IDC_CHK_TELEPORT_NO_CHECK_USER, GET_CHECK(IDC_CHK_USE_TELEPORT_HUNT));
	ENABLE_WINDOW(IDC_RDO_TELEPORT_ONLY_UPDOWN, GET_CHECK(IDC_CHK_USE_TELEPORT_HUNT));
	ENABLE_WINDOW(IDC_RDO_TELEPORT_ALLTIME, GET_CHECK(IDC_CHK_USE_TELEPORT_HUNT));
}

void CMajorDlg::OnBnClickedChkUseTeleportHunt()
{
	RefreshTeleportHuntMode();
}


void CMajorDlg::OnBnClickedRdoTeleportOnlyUpdown()
{
	SET_CHECK(IDC_RDO_TELEPORT_ALLTIME, FALSE);
	SET_CHECK(IDC_RDO_TELEPORT_ONLY_UPDOWN, TRUE);
}


void CMajorDlg::OnBnClickedRdoTeleportAlltime()
{
	SET_CHECK(IDC_RDO_TELEPORT_ALLTIME, TRUE);
	SET_CHECK(IDC_RDO_TELEPORT_ONLY_UPDOWN, FALSE);
}

HBRUSH CMajorDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CChildPageDlg::OnCtlColor(pDC, pWnd, nCtlColor);

	switch (nCtlColor)
	{
	case CTLCOLOR_BTN:
	case CTLCOLOR_STATIC:
	{
		if (pWnd->GetDlgCtrlID() == IDC_CHK_PICK_ALL_ITEM ||
			pWnd->GetDlgCtrlID() == IDC_CHK_CREATE_ONLY_MALE ||
			pWnd->GetDlgCtrlID() == IDC_CHK_CREATE_ONLY_FEMALE ||
			pWnd->GetDlgCtrlID() == IDC_CHK_CREATE_AS_BURNING ||
			pWnd->GetDlgCtrlID() == IDC_STATIC1)
		{
			pDC->SetBkMode(TRANSPARENT);
			pDC->SetTextColor(RGB(255, 0, 0));
			//hbr = (HBRUSH)::GetStockObject(NULL_BRUSH);
		}
		break;
	}
	}

	return hbr;
}


void CMajorDlg::OnDestroy()
{
	if(m_brushRed)
		delete m_brushRed;

	CChildPageDlg::OnDestroy();
}

void CMajorDlg::OnCbnSelchangeCboPetPotionPer()
{
	// TODO: Add your control notification handler code here
}
