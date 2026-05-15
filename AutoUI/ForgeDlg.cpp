// ForgeDlg.cpp : implementation file
//

#include "stdafx.h"
#include "AutoUI.h"
#include "ForgeDlg.h"
#include "afxdialogex.h"
#include "SettingDlg.h"
#include "AutoUIDlg.h"
#include "SocketManager.h"
#include "AutoManager.h"

// CForgeDlg dialog

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNAMIC(CForgeDlg, CDialogEx)

CForgeDlg::CForgeDlg(CWnd* pParent /*=NULL*/)
	: CChildPageDlg(IDD_FORGE_PAGE, pParent)
{

}

CForgeDlg::~CForgeDlg()
{
}

void CForgeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CBO_CLOTHES_ENCHANT_LEVEL, m_cboClothesEnchantLevel);
	DDX_Control(pDX, IDC_CBO_CAP_ENCHANT_LEVEL, m_cboCapEnchantLevel);
	DDX_Control(pDX, IDC_CBO_SHOES_ENCHANT_LEVEL, m_cboShoesEnchantLevel);
	DDX_Control(pDX, IDC_CBO_SHOULDER_ENCHANT_LEVEL, m_cboShoulderEnchantLevel);
	DDX_Control(pDX, IDC_CBO_LONGCOAT_ENCHANT_LEVEL, m_cboLongcoatEnchantLevel);
	DDX_Control(pDX, IDC_CBO_SUBWEAPON_ENCHANT_LEVEL, m_cboSubWeaponEnchantLevel);
}


BOOL CForgeDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	InitControls();

	return TRUE;
}

void CForgeDlg::InitControls()
{
	for (int i = 0; i < GD_STANDARD_ENCHANT_LEVEL; i++)
	{
		CString strLevel;
		strLevel.Format(_T("%d"), i + 1);
		m_cboClothesEnchantLevel.AddString(strLevel);
		m_cboCapEnchantLevel.AddString(strLevel);
		m_cboShoesEnchantLevel.AddString(strLevel);
		m_cboShoulderEnchantLevel.AddString(strLevel);
		m_cboLongcoatEnchantLevel.AddString(strLevel);
		if(i < 5)
			m_cboSubWeaponEnchantLevel.AddString(strLevel);
	}
	m_cboClothesEnchantLevel.SetCurSel(0);
	m_cboCapEnchantLevel.SetCurSel(0);
	m_cboShoesEnchantLevel.SetCurSel(0);
	m_cboShoulderEnchantLevel.SetCurSel(0);
	m_cboLongcoatEnchantLevel.SetCurSel(0);
	m_cboSubWeaponEnchantLevel.SetCurSel(0);

	SET_CHECK(IDC_RDO_FORGE_RARE_CLOTHES, TRUE);
	SET_CHECK(IDC_RDO_FORGE_RARE_CAP, TRUE);
	SET_CHECK(IDC_RDO_FORGE_RARE_SHOES, TRUE);
	SET_CHECK(IDC_RDO_FORGE_RARE_SHOULDER, TRUE);
	SET_CHECK(IDC_RDO_FORGE_RARE_LONGCOAT, TRUE);
	SET_CHECK(IDC_RDO_FORGE_RARE_SUBWEAPON, TRUE);
}

void CForgeDlg::UpdateUI()
{
	/*BOOL bOpenBeltBox = GET_CHECK(IDC_CHK_OPEN_FORGE_BELT_BOX);
	ENABLE_WINDOW(IDC_CHK_FORGE_BELT_2_EPIC, bOpenBeltBox);
	ENABLE_WINDOW(IDC_CHK_ENCHANT_EPIC_BELT, bOpenBeltBox);

	BOOL bOpenGloveBox = GET_CHECK(IDC_CHK_OPEN_FORGE_GLOVE_BOX);
	ENABLE_WINDOW(IDC_CHK_FORGE_GLOVE_2_RARE, bOpenGloveBox);
	ENABLE_WINDOW(IDC_CHK_ENCHANT_RARE_GLOVE, bOpenGloveBox);
	ENABLE_WINDOW(IDC_CHK_FORGE_EPIC_UNIQUE_GLOVE, bOpenGloveBox);*/

	BOOL bForgeWeapon = GET_CHECK(IDC_CHK_FORGE_WEAPON);
	ENABLE_WINDOW(IDC_CHK_FORGE_WEAPON_2_EPIC, bForgeWeapon);
	ENABLE_WINDOW(IDC_CHK_ENCHANT_EPIC_WEAPON, bForgeWeapon);
	ENABLE_WINDOW(IDC_CHK_COMPOSE_EPIC_WEAPON, bForgeWeapon);
	ENABLE_WINDOW(IDC_CHK_FORGE_UNIQUE_WEAPON, bForgeWeapon);

	/*BOOL bForgeExtra = GET_CHECK(IDC_CHK_FORGE_EXTRA_EQUIP);
	if (bForgeExtra == FALSE)
	{
		ENABLE_WINDOW(IDC_CHK_FORGE_CLOTHES, FALSE);
		ENABLE_WINDOW(IDC_RDO_FORGE_UNIQUE_CLOTHES, FALSE);
		ENABLE_WINDOW(IDC_RDO_FORGE_EPIC_CLOTHES, FALSE);
		ENABLE_WINDOW(IDC_RDO_FORGE_RARE_CLOTHES, FALSE);
		ENABLE_WINDOW(IDC_CHK_LEVELUP_CLOTHES, FALSE);
		ENABLE_WINDOW(IDC_CHK_ENCHANT_CLOTHES, FALSE);
		ENABLE_WINDOW(IDC_CBO_CLOTHES_ENCHANT_LEVEL, FALSE);

		ENABLE_WINDOW(IDC_CHK_FORGE_CAP, FALSE);
		ENABLE_WINDOW(IDC_RDO_FORGE_UNIQUE_CAP, FALSE);
		ENABLE_WINDOW(IDC_RDO_FORGE_EPIC_CAP, FALSE);
		ENABLE_WINDOW(IDC_RDO_FORGE_RARE_CAP, FALSE);
		ENABLE_WINDOW(IDC_CHK_LEVELUP_CAP, FALSE);
		ENABLE_WINDOW(IDC_CHK_ENCHANT_CAP, FALSE);
		ENABLE_WINDOW(IDC_CBO_CAP_ENCHANT_LEVEL, FALSE);

		ENABLE_WINDOW(IDC_CHK_FORGE_SHOES, FALSE);
		ENABLE_WINDOW(IDC_RDO_FORGE_UNIQUE_SHOES, FALSE);
		ENABLE_WINDOW(IDC_RDO_FORGE_EPIC_SHOES, FALSE);
		ENABLE_WINDOW(IDC_RDO_FORGE_RARE_SHOES, FALSE);
		ENABLE_WINDOW(IDC_CHK_LEVELUP_SHOES, FALSE);
		ENABLE_WINDOW(IDC_CHK_ENCHANT_SHOES, FALSE);
		ENABLE_WINDOW(IDC_CBO_SHOES_ENCHANT_LEVEL, FALSE);

		ENABLE_WINDOW(IDC_CHK_FORGE_SHOULDER, FALSE);
		ENABLE_WINDOW(IDC_RDO_FORGE_UNIQUE_SHOULDER, FALSE);
		ENABLE_WINDOW(IDC_RDO_FORGE_EPIC_SHOULDER, FALSE);
		ENABLE_WINDOW(IDC_RDO_FORGE_RARE_SHOULDER, FALSE);
		ENABLE_WINDOW(IDC_CHK_LEVELUP_SHOULDER, FALSE);
		ENABLE_WINDOW(IDC_CHK_ENCHANT_SHOULDER, FALSE);
		ENABLE_WINDOW(IDC_CBO_SHOULDER_ENCHANT_LEVEL, FALSE);

		ENABLE_WINDOW(IDC_CHK_FORGE_LONGCOAT, FALSE);
		ENABLE_WINDOW(IDC_RDO_FORGE_UNIQUE_LONGCOAT, FALSE);
		ENABLE_WINDOW(IDC_RDO_FORGE_EPIC_LONGCOAT, FALSE);
		ENABLE_WINDOW(IDC_RDO_FORGE_RARE_LONGCOAT, FALSE);
		ENABLE_WINDOW(IDC_CHK_LEVELUP_LONGCOAT, FALSE);
		ENABLE_WINDOW(IDC_CHK_ENCHANT_LONGCOAT, FALSE);
		ENABLE_WINDOW(IDC_CBO_LONGCOAT_ENCHANT_LEVEL, FALSE);

		ENABLE_WINDOW(IDC_CHK_FORGE_SUBWEAPON, FALSE);
		ENABLE_WINDOW(IDC_RDO_FORGE_UNIQUE_SUBWEAPON, FALSE);
		ENABLE_WINDOW(IDC_RDO_FORGE_EPIC_SUBWEAPON, FALSE);
		ENABLE_WINDOW(IDC_RDO_FORGE_RARE_SUBWEAPON, FALSE);
		ENABLE_WINDOW(IDC_CHK_ENCHANT_SUBWEAPON, FALSE);
		ENABLE_WINDOW(IDC_CBO_SUBWEAPON_ENCHANT_LEVEL, FALSE);
	}
	else
	{
		ENABLE_WINDOW(IDC_CHK_FORGE_CLOTHES, TRUE);
		BOOL bForgeClothes = GET_CHECK(IDC_CHK_FORGE_CLOTHES);
		ENABLE_WINDOW(IDC_RDO_FORGE_UNIQUE_CLOTHES, bForgeClothes);
		ENABLE_WINDOW(IDC_RDO_FORGE_EPIC_CLOTHES, bForgeClothes);
		ENABLE_WINDOW(IDC_RDO_FORGE_RARE_CLOTHES, bForgeClothes);
		ENABLE_WINDOW(IDC_CHK_LEVELUP_CLOTHES, bForgeClothes);
		ENABLE_WINDOW(IDC_CHK_ENCHANT_CLOTHES, bForgeClothes);
		ENABLE_WINDOW(IDC_CBO_CLOTHES_ENCHANT_LEVEL, FALSE);
		if (bForgeClothes == TRUE && GET_CHECK(IDC_CHK_ENCHANT_CLOTHES))
			ENABLE_WINDOW(IDC_CBO_CLOTHES_ENCHANT_LEVEL, TRUE);

		ENABLE_WINDOW(IDC_CHK_FORGE_CAP, TRUE);
		BOOL bForgeCap = GET_CHECK(IDC_CHK_FORGE_CAP);
		ENABLE_WINDOW(IDC_RDO_FORGE_UNIQUE_CAP, bForgeCap);
		ENABLE_WINDOW(IDC_RDO_FORGE_EPIC_CAP, bForgeCap);
		ENABLE_WINDOW(IDC_RDO_FORGE_RARE_CAP, bForgeCap);
		ENABLE_WINDOW(IDC_CHK_LEVELUP_CAP, bForgeCap);
		ENABLE_WINDOW(IDC_CHK_ENCHANT_CAP, bForgeCap);
		ENABLE_WINDOW(IDC_CBO_CAP_ENCHANT_LEVEL, FALSE);
		if (bForgeCap == TRUE && GET_CHECK(IDC_CHK_ENCHANT_CAP))
			ENABLE_WINDOW(IDC_CBO_CAP_ENCHANT_LEVEL, TRUE);

		ENABLE_WINDOW(IDC_CHK_FORGE_SHOES, TRUE);
		BOOL bForgeShoes = GET_CHECK(IDC_CHK_FORGE_SHOES);
		ENABLE_WINDOW(IDC_RDO_FORGE_UNIQUE_SHOES, bForgeShoes);
		ENABLE_WINDOW(IDC_RDO_FORGE_EPIC_SHOES, bForgeShoes);
		ENABLE_WINDOW(IDC_RDO_FORGE_RARE_SHOES, bForgeShoes);
		ENABLE_WINDOW(IDC_CHK_LEVELUP_SHOES, bForgeShoes);
		ENABLE_WINDOW(IDC_CHK_ENCHANT_SHOES, bForgeShoes);
		ENABLE_WINDOW(IDC_CBO_SHOES_ENCHANT_LEVEL, FALSE);
		if (bForgeShoes == TRUE && GET_CHECK(IDC_CHK_ENCHANT_SHOES))
			ENABLE_WINDOW(IDC_CBO_SHOES_ENCHANT_LEVEL, TRUE);

		ENABLE_WINDOW(IDC_CHK_FORGE_SHOULDER, TRUE);
		BOOL bForgeShoulder = GET_CHECK(IDC_CHK_FORGE_SHOULDER);
		ENABLE_WINDOW(IDC_RDO_FORGE_UNIQUE_SHOULDER, bForgeShoulder);
		ENABLE_WINDOW(IDC_RDO_FORGE_EPIC_SHOULDER, bForgeShoulder);
		ENABLE_WINDOW(IDC_RDO_FORGE_RARE_SHOULDER, bForgeShoulder);
		ENABLE_WINDOW(IDC_CHK_LEVELUP_SHOULDER, bForgeShoulder);
		ENABLE_WINDOW(IDC_CHK_ENCHANT_SHOULDER, bForgeShoulder);
		ENABLE_WINDOW(IDC_CBO_SHOULDER_ENCHANT_LEVEL, FALSE);
		if (bForgeShoulder == TRUE && GET_CHECK(IDC_CHK_ENCHANT_SHOULDER))
			ENABLE_WINDOW(IDC_CBO_SHOULDER_ENCHANT_LEVEL, TRUE);

		ENABLE_WINDOW(IDC_CHK_FORGE_LONGCOAT, TRUE);
		BOOL bForgeLongcoat = GET_CHECK(IDC_CHK_FORGE_LONGCOAT);
		ENABLE_WINDOW(IDC_RDO_FORGE_UNIQUE_LONGCOAT, bForgeLongcoat);
		ENABLE_WINDOW(IDC_RDO_FORGE_EPIC_LONGCOAT, bForgeLongcoat);
		ENABLE_WINDOW(IDC_RDO_FORGE_RARE_LONGCOAT, bForgeLongcoat);
		ENABLE_WINDOW(IDC_CHK_LEVELUP_LONGCOAT, bForgeLongcoat);
		ENABLE_WINDOW(IDC_CHK_ENCHANT_LONGCOAT, bForgeLongcoat);
		ENABLE_WINDOW(IDC_CBO_LONGCOAT_ENCHANT_LEVEL, FALSE);
		if (bForgeLongcoat == TRUE && GET_CHECK(IDC_CHK_ENCHANT_LONGCOAT))
			ENABLE_WINDOW(IDC_CBO_LONGCOAT_ENCHANT_LEVEL, TRUE);

		ENABLE_WINDOW(IDC_CHK_FORGE_SUBWEAPON, TRUE);
		BOOL bForgeSubWeapon = GET_CHECK(IDC_CHK_FORGE_SUBWEAPON);
		ENABLE_WINDOW(IDC_RDO_FORGE_UNIQUE_SUBWEAPON, bForgeSubWeapon);
		ENABLE_WINDOW(IDC_RDO_FORGE_EPIC_SUBWEAPON, bForgeSubWeapon);
		ENABLE_WINDOW(IDC_RDO_FORGE_RARE_SUBWEAPON, bForgeSubWeapon);
		ENABLE_WINDOW(IDC_CHK_ENCHANT_SUBWEAPON, bForgeSubWeapon);
		ENABLE_WINDOW(IDC_CBO_SUBWEAPON_ENCHANT_LEVEL, FALSE);
		if (bForgeSubWeapon == TRUE && GET_CHECK(IDC_CHK_ENCHANT_SUBWEAPON))
			ENABLE_WINDOW(IDC_CBO_SUBWEAPON_ENCHANT_LEVEL, TRUE);
	}*/
}

void CForgeDlg::SaveSetting(PAutoSetting pAutoSetting)
{
	ForgeSetting* pForgeSetting = &pAutoSetting->stForgeSetting;

	memset(pForgeSetting, 0, sizeof(ForgeSetting));

	pForgeSetting->bGetForgeBeltFromBox = GET_CHECK(IDC_CHK_OPEN_FORGE_BELT_BOX);
	pForgeSetting->bForgeBelt2Epic = GET_CHECK(IDC_CHK_FORGE_BELT_2_EPIC);
	pForgeSetting->bEnchantEpicBelt = GET_CHECK(IDC_CHK_ENCHANT_EPIC_BELT);

	pForgeSetting->bLevelUpFirst = GET_CHECK(IDC_CHK_LEVELUP_FIRST);
	pForgeSetting->dwLevelUpFLevel = GetDlgItemInt(IDC_EDT_LEADER_CHARACTER_NAME);
	pForgeSetting->bCheckLevelFMoney = GET_CHECK(IDC_CHK_FORGE_UNIQUE_BELT);
	pForgeSetting->dwLevelUpFMoney = GetDlgItemInt(IDC_EDT_CHARACTER_NO);

	pForgeSetting->bGetForgeGloveFromBox = GET_CHECK(IDC_CHK_OPEN_FORGE_GLOVE_BOX);
	pForgeSetting->bBuySubWeaponBox = GET_CHECK(IDC_CHK_FORGE_GLOVE_2_RARE);
	pForgeSetting->dwSubWeaponBuyLevel = GetDlgItemInt(IDC_EDIT_START_WEAPON_STARFORCE_LEVEL);
	pForgeSetting->bEnchantRareGlove = GET_CHECK(IDC_CHK_ENCHANT_RARE_GLOVE);

	pForgeSetting->bForgeWeapon = GET_CHECK(IDC_CHK_FORGE_WEAPON);
	pForgeSetting->bForgeWeapon2Epic = GET_CHECK(IDC_CHK_FORGE_WEAPON_2_EPIC);
	pForgeSetting->bEnchantEpicWeapon = GET_CHECK(IDC_CHK_ENCHANT_EPIC_WEAPON);
	pForgeSetting->bComposeEpicWeapon = GET_CHECK(IDC_CHK_COMPOSE_EPIC_WEAPON);
	pForgeSetting->bForgeUniqueWeapon = GET_CHECK(IDC_CHK_FORGE_UNIQUE_WEAPON);

	pForgeSetting->bForgeExtraEquip = GET_CHECK(IDC_CHK_FORGE_EXTRA_EQUIP);

	pForgeSetting->bForgeClothes = GET_CHECK(IDC_CHK_FORGE_CLOTHES);
	if (GET_CHECK(IDC_RDO_FORGE_RARE_CLOTHES))
		pForgeSetting->dwClothesForgeStartGrade = e_Equip_Rare;
	else if(GET_CHECK(IDC_RDO_FORGE_EPIC_CLOTHES))
		pForgeSetting->dwClothesForgeStartGrade = e_Equip_Epic;
	else
		pForgeSetting->dwClothesForgeStartGrade = e_Equip_Unique;

	pForgeSetting->bLevelupClothes = GET_CHECK(IDC_CHK_LEVELUP_CLOTHES);

	pForgeSetting->bForgeCap = GET_CHECK(IDC_CHK_FORGE_CAP);
	if (GET_CHECK(IDC_RDO_FORGE_RARE_CAP))
		pForgeSetting->dwCapForgeStartGrade = e_Equip_Rare;
	else if (GET_CHECK(IDC_RDO_FORGE_EPIC_CAP))
		pForgeSetting->dwCapForgeStartGrade = e_Equip_Epic;
	else
		pForgeSetting->dwCapForgeStartGrade = e_Equip_Unique;

	pForgeSetting->bLevelupCap = GET_CHECK(IDC_CHK_LEVELUP_CAP);

	pForgeSetting->bForgeShoes = GET_CHECK(IDC_CHK_FORGE_SHOES);
	if (GET_CHECK(IDC_RDO_FORGE_RARE_SHOES))
		pForgeSetting->dwShoesForgeStartGrade = e_Equip_Rare;
	else if (GET_CHECK(IDC_RDO_FORGE_EPIC_SHOES))
		pForgeSetting->dwShoesForgeStartGrade = e_Equip_Epic;
	else
		pForgeSetting->dwShoesForgeStartGrade = e_Equip_Unique;
	pForgeSetting->bLevelupShoes = GET_CHECK(IDC_CHK_LEVELUP_SHOES);

	pForgeSetting->bForgeShoulder = GET_CHECK(IDC_CHK_FORGE_SHOULDER);
	if (GET_CHECK(IDC_RDO_FORGE_RARE_SHOULDER))
		pForgeSetting->dwShoulderForgeStartGrade = e_Equip_Rare;
	else if (GET_CHECK(IDC_RDO_FORGE_EPIC_SHOULDER))
		pForgeSetting->dwShoulderForgeStartGrade = e_Equip_Epic;
	else
		pForgeSetting->dwShoulderForgeStartGrade = e_Equip_Unique;
	pForgeSetting->bLevelupShoulder = GET_CHECK(IDC_CHK_LEVELUP_SHOULDER);

	pForgeSetting->bForgeLongcoat = GET_CHECK(IDC_CHK_FORGE_LONGCOAT);
	if (GET_CHECK(IDC_RDO_FORGE_RARE_LONGCOAT))
		pForgeSetting->dwLongcoatForgeStartGrade = e_Equip_Rare;
	else if (GET_CHECK(IDC_RDO_FORGE_EPIC_LONGCOAT))
		pForgeSetting->dwLongcoatForgeStartGrade = e_Equip_Epic;
	else
		pForgeSetting->dwLongcoatForgeStartGrade = e_Equip_Unique;
	pForgeSetting->bLevelupLongcoat = GET_CHECK(IDC_CHK_LEVELUP_LONGCOAT);

	pForgeSetting->bForgeSubWeapon = GET_CHECK(IDC_CHK_FORGE_SUBWEAPON);
	if (GET_CHECK(IDC_RDO_FORGE_RARE_SUBWEAPON))
		pForgeSetting->dwSubWeaponForgeStartGrade = e_Equip_Rare;
	else if (GET_CHECK(IDC_RDO_FORGE_EPIC_SUBWEAPON))
		pForgeSetting->dwSubWeaponForgeStartGrade = e_Equip_Epic;
	else
		pForgeSetting->dwSubWeaponForgeStartGrade = e_Equip_Unique;

	pForgeSetting->dwEnchantStarforceLevel = GetDlgItemInt(IDC_EDT_ENCHANT_STARFORCE_VAL);

	pForgeSetting->bCheckEnchantMoney = GET_CHECK(IDC_CHK_ENCHANT_CHECK_MONEY);
	pForgeSetting->dwEnchantMoneyAmount = GetDlgItemInt(IDC_EDIT_ENCHANT_CHECK_MONEY_VAL);
	/*if (pForgeSetting->dwWeaponStartStarforceLevel <= 0 || pForgeSetting->dwWeaponStartStarforceLevel > pForgeSetting->dwEnchantStarforceLevel)
		pForgeSetting->dwWeaponStartStarforceLevel = pForgeSetting->dwEnchantStarforceLevel;

	pForgeSetting->dwWeaponStartStarforceLevel = GetDlgItemInt(IDC_EDIT_START_WEAPON_STARFORCE_LEVEL);*/

	pForgeSetting->bUpgradeLongcoat = GET_CHECK(IDC_CHK_UPGRADE_LONGCOAT);

	pForgeSetting->bUseStarforceBeginner = GET_CHECK(IDC_CHK_USE_BEGINNER_STARFORCE);
	pForgeSetting->dwStarforceBeginnerLevel = GetDlgItemInt(IDC_EDT_STARFORCE_BIGINNER_LEVEL);
	pForgeSetting->dwStarforceBeginnerEnchantLevel = GetDlgItemInt(IDC_EDT_STARFORCE_BIGINNER_ENCHANT_LEVEL);
	pForgeSetting->dwStarforceBeginnerHuntLevel = GetDlgItemInt(IDC_EDT_STARFORCE_BIGINNER_HUNT_LEVEL);
	pForgeSetting->bUseBestBeginnerStarforce = GET_CHECK(IDC_CHK_BEGINNER_BEST_STARFORCE);
	pForgeSetting->bShareEquipAbrasive = GET_CHECK(IDC_CHK_SHARE_EQUIP_ABRASIVE);
	pForgeSetting->bUseMesoDiscount = GET_CHECK(IDC_CHK_USE_MESO_DISCOUNT);


	pForgeSetting->bEnchantWeapon = GET_CHECK(IDC_CHK_ENCHANT_STAR_WEAPON);
	pForgeSetting->dwEnchantWeaponStarLevel = GetDlgItemInt(IDC_EDT_WEAPON_DEST_ENCHANT);
	pForgeSetting->bEnchantClothes = GET_CHECK(IDC_CHK_ENCHANT_STAR_CLOTHES);
	pForgeSetting->dwClothesEnchantLevel = GetDlgItemInt(IDC_EDT_CLOTHES_DEST_ENCHANT);
	pForgeSetting->bEnchantCap = GET_CHECK(IDC_CHK_ENCHANT_STAR_CAP);
	pForgeSetting->dwCapEnchantLevel = GetDlgItemInt(IDC_EDT_CAP_DEST_ENCHANT);
	pForgeSetting->bEnchantGlove = GET_CHECK(IDC_CHK_ENCHANT_STAR_GLOVES);
	pForgeSetting->dwEnchantGlovelStarLevel = GetDlgItemInt(IDC_EDT_GLOVES_DEST_ENCHANT);
	pForgeSetting->bEnchantShoes = GET_CHECK(IDC_CHK_ENCHANT_STAR_SHOES);
	pForgeSetting->dwShoesEnchantLevel = GetDlgItemInt(IDC_EDT_SHOES_DEST_ENCHANT);
	pForgeSetting->bEnchantSubWeapon = GET_CHECK(IDC_CHK_ENCHANT_SUB_WEAPON);
	pForgeSetting->dwSubWeaponEnchantLevel = GetDlgItemInt(IDC_EDT_SUB_WEAPON_DEST_ENCHANT);
	pForgeSetting->bEnchantLongcoat = GET_CHECK(IDC_CHK_ENCHANT_STAR_LONGCOAT);
	pForgeSetting->dwLongcoatEnchantLevel = GetDlgItemInt(IDC_EDT_LONGCOAT_DEST_ENCHANT);
	pForgeSetting->bEnchantShoulder = GET_CHECK(IDC_CHK_ENCHANT_STAR_SHOULDER);
	pForgeSetting->dwShoulderEnchantLevel = GetDlgItemInt(IDC_EDT_SHOULDER_DEST_ENCHANT);
	pForgeSetting->bEnchantBelt = GET_CHECK(IDC_CHK_ENCHANT_STAR_BELT);
	pForgeSetting->dwEnchantBeltStarLevel = GetDlgItemInt(IDC_EDT_BELT_DEST_ENCHANT);
	pForgeSetting->bUseOnlyRedGold = GET_CHECK(IDC_CHK_USE_ONLY_REDGOLD);

	pForgeSetting->bStartSubWeapon = GET_CHECK(IDC_CHK_START_SUB_WEAPON);
	pForgeSetting->dwSubWeaponLimitMeso = GetDlgItemInt(IDC_EDT_SUBWEAPON_RED_MESO);
	pForgeSetting->bUseStarCatch = GET_CHECK(IDC_CHK_NOT_USE_STARCATCH);
	pForgeSetting->bStopAtEpicGrade = GET_CHECK(IDC_STOP_AT_EPIC_GRADE);

	pForgeSetting->bRepairEquip = GET_CHECK(IDC_CHK_REPAIR_EQUIP);
	pForgeSetting->bCheckRepairMoney = GET_CHECK(IDC_CHK_CHECK_REPAIR_MONEY);
	pForgeSetting->bRepairOnlyRedGold = GET_CHECK(IDC_CHK_REPAIR_ONLY_REDGOLD);
	pForgeSetting->dwRepairMoneyVal = GetDlgItemInt(IDC_EDT_REPAIR_MONEY_VAL);
	pForgeSetting->bOpenSuperBox = GET_CHECK(IDC_CHK_OPEN_SUPER_BOX);
	pForgeSetting->dwSuperBoxMeso = GetDlgItemInt(IDC_EDT_SUPER_BOX_MESO);
	pForgeSetting->bDeleteEnchantSheet = GET_CHECK(IDC_CHK_DELETE_ENCHANT_SHEET);
	pForgeSetting->dwRepairEquipLevel = GetDlgItemInt(IDC_EDT_REPAIR_EQUIP_LEVEL);

	pForgeSetting->bUpgradeStarforce = GET_CHECK(IDC_CHK_UPGRADE_STARFORCE);
	pForgeSetting->dwUpgradeStartMoney = GetDlgItemInt(IDC_EDT_UPGRADE_STAR_MONEY);

}

void CForgeDlg::LoadSetting(PAutoSetting pAutoSetting)
{
	PForgeSetting pForgeSetting = &pAutoSetting->stForgeSetting;

	SET_CHECK(IDC_CHK_OPEN_FORGE_BELT_BOX, pForgeSetting->bGetForgeBeltFromBox);
	SET_CHECK(IDC_CHK_FORGE_BELT_2_EPIC, pForgeSetting->bForgeBelt2Epic);
	SET_CHECK(IDC_CHK_ENCHANT_EPIC_BELT, pForgeSetting->bEnchantEpicBelt);

	SET_CHECK(IDC_CHK_OPEN_FORGE_GLOVE_BOX, pForgeSetting->bGetForgeGloveFromBox);
	SET_CHECK(IDC_CHK_FORGE_GLOVE_2_RARE, pForgeSetting->bBuySubWeaponBox);
	SET_CHECK(IDC_CHK_ENCHANT_RARE_GLOVE, pForgeSetting->bEnchantRareGlove);
	SET_CHECK(IDC_CHK_FORGE_EPIC_UNIQUE_GLOVE, pForgeSetting->bForgeEpicUniqueGlove);

	SET_CHECK(IDC_CHK_FORGE_WEAPON, pForgeSetting->bForgeWeapon);
	SET_CHECK(IDC_CHK_FORGE_WEAPON_2_EPIC, pForgeSetting->bForgeWeapon2Epic);
	SET_CHECK(IDC_CHK_ENCHANT_EPIC_WEAPON, pForgeSetting->bEnchantEpicWeapon);
	SET_CHECK(IDC_CHK_COMPOSE_EPIC_WEAPON, pForgeSetting->bComposeEpicWeapon);
	SET_CHECK(IDC_CHK_FORGE_UNIQUE_WEAPON, pForgeSetting->bForgeUniqueWeapon);

	SET_CHECK(IDC_CHK_FORGE_EXTRA_EQUIP, pForgeSetting->bForgeExtraEquip);

	SET_CHECK(IDC_CHK_FORGE_CLOTHES, pForgeSetting->bForgeClothes);
	if (pForgeSetting->dwClothesForgeStartGrade == e_Equip_Rare)
	{
		SET_CHECK(IDC_RDO_FORGE_RARE_CLOTHES, TRUE);
		SET_CHECK(IDC_RDO_FORGE_EPIC_CLOTHES, FALSE);
		SET_CHECK(IDC_RDO_FORGE_UNIQUE_CLOTHES, FALSE);
	}
	else if (pForgeSetting->dwClothesForgeStartGrade == e_Equip_Epic)
	{
		SET_CHECK(IDC_RDO_FORGE_RARE_CLOTHES, FALSE);
		SET_CHECK(IDC_RDO_FORGE_EPIC_CLOTHES, TRUE);
		SET_CHECK(IDC_RDO_FORGE_UNIQUE_CLOTHES, FALSE);
	}
	else
	{
		pForgeSetting->dwClothesForgeStartGrade = e_Equip_Unique;
		SET_CHECK(IDC_RDO_FORGE_RARE_CLOTHES, FALSE);
		SET_CHECK(IDC_RDO_FORGE_EPIC_CLOTHES, FALSE);
		SET_CHECK(IDC_RDO_FORGE_UNIQUE_CLOTHES, TRUE);
	}

	SET_CHECK(IDC_CHK_LEVELUP_CLOTHES, pForgeSetting->bLevelupClothes);

	SET_CHECK(IDC_CHK_FORGE_CAP, pForgeSetting->bForgeCap);
	if (pForgeSetting->dwCapForgeStartGrade == e_Equip_Rare)
	{
		SET_CHECK(IDC_RDO_FORGE_RARE_CAP, TRUE);
		SET_CHECK(IDC_RDO_FORGE_EPIC_CAP, FALSE);
		SET_CHECK(IDC_RDO_FORGE_UNIQUE_CAP, FALSE);
	}
	else if (pForgeSetting->dwCapForgeStartGrade == e_Equip_Epic)
	{
		SET_CHECK(IDC_RDO_FORGE_RARE_CAP, FALSE);
		SET_CHECK(IDC_RDO_FORGE_EPIC_CAP, TRUE);
		SET_CHECK(IDC_RDO_FORGE_UNIQUE_CAP, FALSE);
	}
	else
	{
		pForgeSetting->dwCapForgeStartGrade = e_Equip_Unique;
		SET_CHECK(IDC_RDO_FORGE_RARE_CAP, FALSE);
		SET_CHECK(IDC_RDO_FORGE_EPIC_CAP, FALSE);
		SET_CHECK(IDC_RDO_FORGE_UNIQUE_CAP, TRUE);
	}

	SET_CHECK(IDC_CHK_LEVELUP_CAP, pForgeSetting->bLevelupCap);

	SET_CHECK(IDC_CHK_FORGE_SHOES, pForgeSetting->bForgeShoes);
	if (pForgeSetting->dwShoesForgeStartGrade == e_Equip_Rare)
	{
		SET_CHECK(IDC_RDO_FORGE_RARE_SHOES, TRUE);
		SET_CHECK(IDC_RDO_FORGE_EPIC_SHOES, FALSE);
		SET_CHECK(IDC_RDO_FORGE_UNIQUE_SHOES, FALSE);
	}
	else if (pForgeSetting->dwShoesForgeStartGrade == e_Equip_Epic)
	{
		SET_CHECK(IDC_RDO_FORGE_RARE_SHOES, FALSE);
		SET_CHECK(IDC_RDO_FORGE_EPIC_SHOES, TRUE);
		SET_CHECK(IDC_RDO_FORGE_UNIQUE_SHOES, FALSE);
	}
	else
	{
		pForgeSetting->dwShoesForgeStartGrade = e_Equip_Unique;
		SET_CHECK(IDC_RDO_FORGE_RARE_SHOES, FALSE);
		SET_CHECK(IDC_RDO_FORGE_EPIC_SHOES, FALSE);
		SET_CHECK(IDC_RDO_FORGE_UNIQUE_SHOES, TRUE);
	}
	SET_CHECK(IDC_CHK_LEVELUP_SHOES, pForgeSetting->bLevelupShoes);

	SET_CHECK(IDC_CHK_FORGE_SHOULDER, pForgeSetting->bForgeShoulder);
	if (pForgeSetting->dwShoulderForgeStartGrade == e_Equip_Rare)
	{
		SET_CHECK(IDC_RDO_FORGE_RARE_SHOULDER, TRUE);
		SET_CHECK(IDC_RDO_FORGE_EPIC_SHOULDER, FALSE);
		SET_CHECK(IDC_RDO_FORGE_UNIQUE_SHOULDER, FALSE);
	}
	else if (pForgeSetting->dwShoulderForgeStartGrade == e_Equip_Epic)
	{
		SET_CHECK(IDC_RDO_FORGE_RARE_SHOULDER, FALSE);
		SET_CHECK(IDC_RDO_FORGE_EPIC_SHOULDER, TRUE);
		SET_CHECK(IDC_RDO_FORGE_UNIQUE_SHOULDER, FALSE);
	}
	else
	{
		pForgeSetting->dwShoulderForgeStartGrade = e_Equip_Unique;
		SET_CHECK(IDC_RDO_FORGE_RARE_SHOULDER, FALSE);
		SET_CHECK(IDC_RDO_FORGE_EPIC_SHOULDER, FALSE);
		SET_CHECK(IDC_RDO_FORGE_UNIQUE_SHOULDER, TRUE);
	}
	SET_CHECK(IDC_CHK_LEVELUP_SHOULDER, pForgeSetting->bLevelupShoulder);
	SET_CHECK(IDC_CHK_ENCHANT_SHOULDER, pForgeSetting->bEnchantShoulder);
	if (pForgeSetting->dwShoulderEnchantLevel < 1 || pForgeSetting->dwShoulderEnchantLevel > 20)
		pForgeSetting->dwShoulderEnchantLevel = 1;
	m_cboShoulderEnchantLevel.SetCurSel(pForgeSetting->dwShoulderEnchantLevel - 1);

	SET_CHECK(IDC_CHK_FORGE_LONGCOAT, pForgeSetting->bForgeLongcoat);
	if (pForgeSetting->dwLongcoatForgeStartGrade == e_Equip_Rare)
	{
		SET_CHECK(IDC_RDO_FORGE_RARE_LONGCOAT, TRUE);
		SET_CHECK(IDC_RDO_FORGE_EPIC_LONGCOAT, FALSE);
		SET_CHECK(IDC_RDO_FORGE_UNIQUE_LONGCOAT, FALSE);
	}
	else if (pForgeSetting->dwLongcoatForgeStartGrade == e_Equip_Epic)
	{
		SET_CHECK(IDC_RDO_FORGE_RARE_LONGCOAT, FALSE);
		SET_CHECK(IDC_RDO_FORGE_EPIC_LONGCOAT, TRUE);
		SET_CHECK(IDC_RDO_FORGE_UNIQUE_LONGCOAT, FALSE);
	}
	else
	{
		pForgeSetting->dwLongcoatForgeStartGrade = e_Equip_Unique;
		SET_CHECK(IDC_RDO_FORGE_RARE_LONGCOAT, FALSE);
		SET_CHECK(IDC_RDO_FORGE_EPIC_LONGCOAT, FALSE);
		SET_CHECK(IDC_RDO_FORGE_UNIQUE_LONGCOAT, TRUE);
	}
	SET_CHECK(IDC_CHK_LEVELUP_LONGCOAT, pForgeSetting->bLevelupLongcoat);
	SET_CHECK(IDC_CHK_ENCHANT_LONGCOAT, pForgeSetting->bEnchantLongcoat);
	if (pForgeSetting->dwLongcoatEnchantLevel < 1 || pForgeSetting->dwLongcoatEnchantLevel > 20)
		pForgeSetting->dwLongcoatEnchantLevel = 1;
	m_cboLongcoatEnchantLevel.SetCurSel(pForgeSetting->dwLongcoatEnchantLevel - 1);

	SET_CHECK(IDC_CHK_FORGE_SUBWEAPON, pForgeSetting->bForgeSubWeapon);
	if (pForgeSetting->dwSubWeaponForgeStartGrade == e_Equip_Rare)
	{
		SET_CHECK(IDC_RDO_FORGE_RARE_SUBWEAPON, TRUE);
		SET_CHECK(IDC_RDO_FORGE_EPIC_SUBWEAPON, FALSE);
		SET_CHECK(IDC_RDO_FORGE_UNIQUE_SUBWEAPON, FALSE);
	}
	else if (pForgeSetting->dwSubWeaponForgeStartGrade == e_Equip_Epic)
	{
		SET_CHECK(IDC_RDO_FORGE_RARE_SUBWEAPON, FALSE);
		SET_CHECK(IDC_RDO_FORGE_EPIC_SUBWEAPON, TRUE);
		SET_CHECK(IDC_RDO_FORGE_UNIQUE_SUBWEAPON, FALSE);
	}
	else
	{
		pForgeSetting->dwSubWeaponForgeStartGrade = e_Equip_Unique;
		SET_CHECK(IDC_RDO_FORGE_RARE_SUBWEAPON, FALSE);
		SET_CHECK(IDC_RDO_FORGE_EPIC_SUBWEAPON, FALSE);
		SET_CHECK(IDC_RDO_FORGE_UNIQUE_SUBWEAPON, TRUE);
	}

	SetDlgItemInt(IDC_EDT_ENCHANT_STARFORCE_VAL, pForgeSetting->dwEnchantStarforceLevel);

	SET_CHECK(IDC_CHK_ENCHANT_CHECK_MONEY, pForgeSetting->bCheckEnchantMoney);
	ENABLE_WINDOW(IDC_EDIT_ENCHANT_CHECK_MONEY_VAL, pForgeSetting->bCheckEnchantMoney);
	SetDlgItemInt(IDC_EDIT_ENCHANT_CHECK_MONEY_VAL, pForgeSetting->dwEnchantMoneyAmount);

	if (pForgeSetting->dwWeaponStartStarforceLevel <= 0 || pForgeSetting->dwWeaponStartStarforceLevel > pForgeSetting->dwEnchantStarforceLevel)
		pForgeSetting->dwWeaponStartStarforceLevel = pForgeSetting->dwEnchantStarforceLevel;
	if (pForgeSetting->dwSubWeaponBuyLevel == 0)
		pForgeSetting->dwSubWeaponBuyLevel = 110;
	SetDlgItemInt(IDC_EDIT_START_WEAPON_STARFORCE_LEVEL, pForgeSetting->dwSubWeaponBuyLevel);

	//SetDlgItemInt(IDC_EDIT_START_WEAPON_STARFORCE_LEVEL, pForgeSetting->dwWeaponStartStarforceLevel);

	SET_CHECK(IDC_CHK_LEVELUP_FIRST, pForgeSetting->bLevelUpFirst);
	SetDlgItemInt(IDC_EDT_LEADER_CHARACTER_NAME, pForgeSetting->dwLevelUpFLevel);
	SET_CHECK(IDC_CHK_FORGE_UNIQUE_BELT, pForgeSetting->bCheckLevelFMoney);
	SetDlgItemInt(IDC_EDT_CHARACTER_NO, pForgeSetting->dwLevelUpFMoney);

	SET_CHECK(IDC_CHK_UPGRADE_LONGCOAT, pForgeSetting->bUpgradeLongcoat);

	SET_CHECK(IDC_CHK_USE_BEGINNER_STARFORCE, pForgeSetting->bUseStarforceBeginner);
	SetDlgItemInt(IDC_EDT_STARFORCE_BIGINNER_LEVEL, pForgeSetting->dwStarforceBeginnerLevel);
	SetDlgItemInt(IDC_EDT_STARFORCE_BIGINNER_ENCHANT_LEVEL, pForgeSetting->dwStarforceBeginnerEnchantLevel);
	SetDlgItemInt(IDC_EDT_STARFORCE_BIGINNER_HUNT_LEVEL, pForgeSetting->dwStarforceBeginnerHuntLevel);
	SET_CHECK(IDC_CHK_BEGINNER_BEST_STARFORCE, pForgeSetting->bUseBestBeginnerStarforce);
	SET_CHECK(IDC_CHK_SHARE_EQUIP_ABRASIVE, pForgeSetting->bShareEquipAbrasive);
	SET_CHECK(IDC_CHK_USE_MESO_DISCOUNT, pForgeSetting->bUseMesoDiscount);

	SET_CHECK(IDC_CHK_ENCHANT_STAR_WEAPON, pForgeSetting->bEnchantWeapon);
	if (pForgeSetting->dwEnchantWeaponStarLevel < 1 || pForgeSetting->dwEnchantWeaponStarLevel > 20)
		pForgeSetting->dwEnchantWeaponStarLevel = 10;
	SetDlgItemInt(IDC_EDT_WEAPON_DEST_ENCHANT, pForgeSetting->dwEnchantWeaponStarLevel);


	SET_CHECK(IDC_CHK_ENCHANT_STAR_CLOTHES, pForgeSetting->bEnchantClothes);
	if (pForgeSetting->dwClothesEnchantLevel < 1 || pForgeSetting->dwClothesEnchantLevel > 20)
		pForgeSetting->dwClothesEnchantLevel = 10;
	SetDlgItemInt(IDC_EDT_CLOTHES_DEST_ENCHANT, pForgeSetting->dwClothesEnchantLevel);

	SET_CHECK(IDC_CHK_ENCHANT_STAR_CAP, pForgeSetting->bEnchantCap);
	if (pForgeSetting->dwCapEnchantLevel < 1 || pForgeSetting->dwCapEnchantLevel > 20)
		pForgeSetting->dwCapEnchantLevel = 10;
	SetDlgItemInt(IDC_EDT_CAP_DEST_ENCHANT, pForgeSetting->dwCapEnchantLevel);

	SET_CHECK(IDC_CHK_ENCHANT_STAR_GLOVES, pForgeSetting->bEnchantGlove);
	if (pForgeSetting->dwEnchantGlovelStarLevel < 1 || pForgeSetting->dwEnchantGlovelStarLevel > 20)
		pForgeSetting->dwEnchantGlovelStarLevel = 10;
	SetDlgItemInt(IDC_EDT_GLOVES_DEST_ENCHANT, pForgeSetting->dwEnchantGlovelStarLevel);
	SET_CHECK(IDC_CHK_ENCHANT_STAR_SHOES, pForgeSetting->bEnchantShoes);
	if (pForgeSetting->dwShoesEnchantLevel < 1 || pForgeSetting->dwShoesEnchantLevel > 20)
		pForgeSetting->dwShoesEnchantLevel = 10;
	SetDlgItemInt(IDC_EDT_SHOES_DEST_ENCHANT, pForgeSetting->dwShoesEnchantLevel);

	SET_CHECK(IDC_CHK_ENCHANT_SUB_WEAPON, pForgeSetting->bEnchantSubWeapon);
	if (pForgeSetting->dwSubWeaponEnchantLevel < 1 || pForgeSetting->dwSubWeaponEnchantLevel > 20)
		pForgeSetting->dwSubWeaponEnchantLevel = 10;
	SetDlgItemInt(IDC_EDT_SUB_WEAPON_DEST_ENCHANT, pForgeSetting->dwSubWeaponEnchantLevel);

	SET_CHECK(IDC_CHK_ENCHANT_STAR_LONGCOAT, pForgeSetting->bEnchantLongcoat);
	if (pForgeSetting->dwLongcoatEnchantLevel < 1 || pForgeSetting->dwLongcoatEnchantLevel > 20)
		pForgeSetting->dwLongcoatEnchantLevel = 10;
	SetDlgItemInt(IDC_EDT_LONGCOAT_DEST_ENCHANT, pForgeSetting->dwLongcoatEnchantLevel);
	SET_CHECK(IDC_CHK_ENCHANT_STAR_SHOULDER, pForgeSetting->bEnchantShoulder);
	if (pForgeSetting->dwShoulderEnchantLevel < 1 || pForgeSetting->dwShoulderEnchantLevel > 20)
		pForgeSetting->dwShoulderEnchantLevel = 10;
	SetDlgItemInt(IDC_EDT_SHOULDER_DEST_ENCHANT, pForgeSetting->dwShoulderEnchantLevel);
	SET_CHECK(IDC_CHK_ENCHANT_STAR_BELT, pForgeSetting->bEnchantBelt);
	if (pForgeSetting->dwEnchantBeltStarLevel < 1 || pForgeSetting->dwEnchantBeltStarLevel > 20)
		pForgeSetting->dwEnchantBeltStarLevel = 10;
	SetDlgItemInt(IDC_EDT_BELT_DEST_ENCHANT, pForgeSetting->dwEnchantBeltStarLevel);
	SET_CHECK(IDC_CHK_USE_ONLY_REDGOLD, pForgeSetting->bUseOnlyRedGold);

	UpdateUI();

	SET_CHECK(IDC_CHK_START_SUB_WEAPON, pForgeSetting->bStartSubWeapon);
	if (pForgeSetting->dwSubWeaponLimitMeso == 0)
		pForgeSetting->dwSubWeaponLimitMeso = 200;
	SetDlgItemInt(IDC_EDT_SUBWEAPON_RED_MESO, pForgeSetting->dwSubWeaponLimitMeso);
	SET_CHECK(IDC_CHK_NOT_USE_STARCATCH, pForgeSetting->bUseStarCatch);

	SET_CHECK(IDC_STOP_AT_EPIC_GRADE, pForgeSetting->bStopAtEpicGrade);

	SET_CHECK(IDC_CHK_REPAIR_EQUIP, pForgeSetting->bRepairEquip);
	SET_CHECK(IDC_CHK_CHECK_REPAIR_MONEY, pForgeSetting->bCheckRepairMoney);
	SET_CHECK(IDC_CHK_REPAIR_ONLY_REDGOLD, pForgeSetting->bRepairOnlyRedGold);
	if (pForgeSetting->dwRepairMoneyVal == 0)
		pForgeSetting->dwRepairMoneyVal = 300;
	SetDlgItemInt(IDC_EDT_REPAIR_MONEY_VAL, pForgeSetting->dwRepairMoneyVal);
	SET_CHECK(IDC_CHK_OPEN_SUPER_BOX, pForgeSetting->bOpenSuperBox);
	if (pForgeSetting->dwSuperBoxMeso == 0)
		pForgeSetting->dwSuperBoxMeso = 2000;
	SetDlgItemInt(IDC_EDT_SUPER_BOX_MESO, pForgeSetting->dwSuperBoxMeso);
	SET_CHECK(IDC_CHK_DELETE_ENCHANT_SHEET, pForgeSetting->bDeleteEnchantSheet);
	if (pForgeSetting->dwRepairEquipLevel == 0)
		pForgeSetting->dwRepairEquipLevel = 100;
	SetDlgItemInt(IDC_EDT_REPAIR_EQUIP_LEVEL, pForgeSetting->dwRepairEquipLevel);

	SET_CHECK(IDC_CHK_UPGRADE_STARFORCE, pForgeSetting->bUpgradeStarforce);
	SetDlgItemInt(IDC_EDT_UPGRADE_STAR_MONEY, pForgeSetting->dwUpgradeStartMoney);
}

BEGIN_MESSAGE_MAP(CForgeDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_SAVE_THIS_ALL, &CForgeDlg::OnBnClickedBtnSaveThisAll)
	ON_BN_CLICKED(IDC_RDO_FORGE_EPIC_CLOTHES, &CForgeDlg::OnBnClickedRdoForgeEpicClothes)
	ON_BN_CLICKED(IDC_RDO_FORGE_UNIQUE_CLOTHES, &CForgeDlg::OnBnClickedRdoForgeUniqueClothes)
	ON_BN_CLICKED(IDC_RDO_FORGE_EPIC_CAP, &CForgeDlg::OnBnClickedRdoForgeEpicCap)
	ON_BN_CLICKED(IDC_RDO_FORGE_UNIQUE_CAP, &CForgeDlg::OnBnClickedRdoForgeUniqueCap)
	ON_BN_CLICKED(IDC_RDO_FORGE_EPIC_SHOES, &CForgeDlg::OnBnClickedRdoForgeEpicShoes)
	ON_BN_CLICKED(IDC_RDO_FORGE_UNIQUE_SHOES, &CForgeDlg::OnBnClickedRdoForgeUniqueShoes)
	ON_BN_CLICKED(IDC_RDO_FORGE_EPIC_SHOULDER, &CForgeDlg::OnBnClickedRdoForgeEpicShoulder)
	ON_BN_CLICKED(IDC_RDO_FORGE_UNIQUE_SHOULDER, &CForgeDlg::OnBnClickedRdoForgeUniqueShoulder)
	ON_BN_CLICKED(IDC_RDO_FORGE_EPIC_LONGCOAT, &CForgeDlg::OnBnClickedRdoForgeEpicLongcoat)
	ON_BN_CLICKED(IDC_RDO_FORGE_UNIQUE_LONGCOAT, &CForgeDlg::OnBnClickedRdoForgeUniqueLongcoat)
	ON_BN_CLICKED(IDC_RDO_FORGE_EPIC_SUBWEAPON, &CForgeDlg::OnBnClickedRdoForgeEpicSubweapon)
	ON_BN_CLICKED(IDC_RDO_FORGE_UNIQUE_SUBWEAPON, &CForgeDlg::OnBnClickedRdoForgeUniqueSubweapon)
	ON_BN_CLICKED(IDC_CHK_OPEN_FORGE_BELT_BOX, &CForgeDlg::OnBnClickedChkOpenForgeBeltBox)
	ON_BN_CLICKED(IDC_CHK_OPEN_FORGE_GLOVE_BOX, &CForgeDlg::OnBnClickedChkOpenForgeGloveBox)
	ON_BN_CLICKED(IDC_CHK_FORGE_WEAPON, &CForgeDlg::OnBnClickedChkForgeWeapon)
	ON_BN_CLICKED(IDC_CHK_FORGE_EXTRA_EQUIP, &CForgeDlg::OnBnClickedChkForgeExtraEquip)
	ON_BN_CLICKED(IDC_CHK_FORGE_CLOTHES, &CForgeDlg::OnBnClickedChkForgeClothes)
	ON_BN_CLICKED(IDC_CHK_FORGE_CAP, &CForgeDlg::OnBnClickedChkForgeCap)
	ON_BN_CLICKED(IDC_CHK_FORGE_SHOES, &CForgeDlg::OnBnClickedChkForgeShoes)
	ON_BN_CLICKED(IDC_CHK_FORGE_SHOULDER, &CForgeDlg::OnBnClickedChkForgeShoulder)
	ON_BN_CLICKED(IDC_CHK_FORGE_LONGCOAT, &CForgeDlg::OnBnClickedChkForgeLongcoat)
	ON_BN_CLICKED(IDC_CHK_FORGE_SUBWEAPON, &CForgeDlg::OnBnClickedChkForgeSubweapon)
	ON_BN_CLICKED(IDC_CHK_ENCHANT_CLOTHES, &CForgeDlg::OnBnClickedChkEnchantClothes)
	ON_BN_CLICKED(IDC_CHK_ENCHANT_CAP, &CForgeDlg::OnBnClickedChkEnchantCap)
	ON_BN_CLICKED(IDC_CHK_ENCHANT_SHOES, &CForgeDlg::OnBnClickedChkEnchantShoes)
	ON_BN_CLICKED(IDC_CHK_ENCHANT_SHOULDER, &CForgeDlg::OnBnClickedChkEnchantShoulder)
	ON_BN_CLICKED(IDC_CHK_ENCHANT_LONGCOAT, &CForgeDlg::OnBnClickedChkEnchantLongcoat)
	ON_BN_CLICKED(IDC_CHK_ENCHANT_SUBWEAPON, &CForgeDlg::OnBnClickedChkEnchantSubweapon)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_RDO_FORGE_RARE_CLOTHES, &CForgeDlg::OnBnClickedRdoForgeRareClothes)
	ON_BN_CLICKED(IDC_RDO_FORGE_RARE_CAP, &CForgeDlg::OnBnClickedRdoForgeRareCap)
	ON_BN_CLICKED(IDC_RDO_FORGE_RARE_SHOES, &CForgeDlg::OnBnClickedRdoForgeRareShoes)
	ON_BN_CLICKED(IDC_RDO_FORGE_RARE_SHOULDER, &CForgeDlg::OnBnClickedRdoForgeRareShoulder)
	ON_BN_CLICKED(IDC_RDO_FORGE_RARE_LONGCOAT, &CForgeDlg::OnBnClickedRdoForgeRareLongcoat)
	ON_BN_CLICKED(IDC_RDO_FORGE_RARE_SUBWEAPON, &CForgeDlg::OnBnClickedRdoForgeRareSubweapon)
	ON_BN_CLICKED(IDC_CHK_ENCHANT_CHECK_MONEY, &CForgeDlg::OnBnClickedChkEnchantCheckMoney)
	ON_BN_CLICKED(IDC_CHK_COMPOSE_EPIC_WEAPON, &CForgeDlg::OnBnClickedChkComposeEpicWeapon)
	ON_BN_CLICKED(IDC_BTN_CHARACTER_NO, &CForgeDlg::OnBnClickedBtnCharacterNo)
	ON_BN_CLICKED(IDC_BTN_SEND_PARTY_REQUEST, &CForgeDlg::OnBnClickedBtnSendPartyRequest)
END_MESSAGE_MAP()


// CForgeDlg message handlers


void CForgeDlg::OnBnClickedBtnSaveThisAll()
{
	CSettingDlg* pSettingDlg = (CSettingDlg*)theMainDlg->GetSettingDlg();
	pSettingDlg->SaveThisSettingToAll(e_Setting_Forge);
}

void CForgeDlg::OnBnClickedRdoForgeRareClothes()
{
	SET_CHECK(IDC_RDO_FORGE_RARE_CLOTHES, TRUE);
	SET_CHECK(IDC_RDO_FORGE_EPIC_CLOTHES, FALSE);
	SET_CHECK(IDC_RDO_FORGE_UNIQUE_CLOTHES, FALSE);
}


void CForgeDlg::OnBnClickedRdoForgeEpicClothes()
{
	SET_CHECK(IDC_RDO_FORGE_RARE_CLOTHES, FALSE);
	SET_CHECK(IDC_RDO_FORGE_EPIC_CLOTHES, TRUE);
	SET_CHECK(IDC_RDO_FORGE_UNIQUE_CLOTHES, FALSE);
}


void CForgeDlg::OnBnClickedRdoForgeUniqueClothes()
{
	SET_CHECK(IDC_RDO_FORGE_RARE_CLOTHES, FALSE);
	SET_CHECK(IDC_RDO_FORGE_EPIC_CLOTHES, FALSE);
	SET_CHECK(IDC_RDO_FORGE_UNIQUE_CLOTHES, TRUE);
}

void CForgeDlg::OnBnClickedRdoForgeRareCap()
{
	SET_CHECK(IDC_RDO_FORGE_RARE_CAP, TRUE);
	SET_CHECK(IDC_RDO_FORGE_EPIC_CAP, FALSE);
	SET_CHECK(IDC_RDO_FORGE_UNIQUE_CAP, FALSE);
}

void CForgeDlg::OnBnClickedRdoForgeEpicCap()
{
	SET_CHECK(IDC_RDO_FORGE_RARE_CAP, FALSE);
	SET_CHECK(IDC_RDO_FORGE_EPIC_CAP, TRUE);
	SET_CHECK(IDC_RDO_FORGE_UNIQUE_CAP, FALSE);
}


void CForgeDlg::OnBnClickedRdoForgeUniqueCap()
{
	SET_CHECK(IDC_RDO_FORGE_RARE_CAP, FALSE);
	SET_CHECK(IDC_RDO_FORGE_EPIC_CAP, FALSE);
	SET_CHECK(IDC_RDO_FORGE_UNIQUE_CAP, TRUE);
}

void CForgeDlg::OnBnClickedRdoForgeRareShoes()
{
	SET_CHECK(IDC_RDO_FORGE_RARE_SHOES, TRUE);
	SET_CHECK(IDC_RDO_FORGE_EPIC_SHOES, FALSE);
	SET_CHECK(IDC_RDO_FORGE_UNIQUE_SHOES, FALSE);
}


void CForgeDlg::OnBnClickedRdoForgeEpicShoes()
{
	SET_CHECK(IDC_RDO_FORGE_RARE_SHOES, FALSE);
	SET_CHECK(IDC_RDO_FORGE_EPIC_SHOES, TRUE);
	SET_CHECK(IDC_RDO_FORGE_UNIQUE_SHOES, FALSE);
}


void CForgeDlg::OnBnClickedRdoForgeUniqueShoes()
{
	SET_CHECK(IDC_RDO_FORGE_RARE_SHOES, FALSE);
	SET_CHECK(IDC_RDO_FORGE_EPIC_SHOES, FALSE);
	SET_CHECK(IDC_RDO_FORGE_UNIQUE_SHOES, TRUE);
}

void CForgeDlg::OnBnClickedRdoForgeRareShoulder()
{
	SET_CHECK(IDC_RDO_FORGE_RARE_SHOULDER, TRUE);
	SET_CHECK(IDC_RDO_FORGE_EPIC_SHOULDER, FALSE);
	SET_CHECK(IDC_RDO_FORGE_UNIQUE_SHOULDER, FALSE);
}

void CForgeDlg::OnBnClickedRdoForgeEpicShoulder()
{
	SET_CHECK(IDC_RDO_FORGE_RARE_SHOULDER, FALSE);
	SET_CHECK(IDC_RDO_FORGE_EPIC_SHOULDER, TRUE);
	SET_CHECK(IDC_RDO_FORGE_UNIQUE_SHOULDER, FALSE);
}


void CForgeDlg::OnBnClickedRdoForgeUniqueShoulder()
{
	SET_CHECK(IDC_RDO_FORGE_RARE_SHOULDER, FALSE);
	SET_CHECK(IDC_RDO_FORGE_EPIC_SHOULDER, FALSE);
	SET_CHECK(IDC_RDO_FORGE_UNIQUE_SHOULDER, TRUE);
}

void CForgeDlg::OnBnClickedRdoForgeRareLongcoat()
{
	SET_CHECK(IDC_RDO_FORGE_RARE_LONGCOAT, TRUE);
	SET_CHECK(IDC_RDO_FORGE_EPIC_LONGCOAT, FALSE);
	SET_CHECK(IDC_RDO_FORGE_UNIQUE_LONGCOAT, FALSE);
}

void CForgeDlg::OnBnClickedRdoForgeEpicLongcoat()
{
	SET_CHECK(IDC_RDO_FORGE_RARE_LONGCOAT, FALSE);
	SET_CHECK(IDC_RDO_FORGE_EPIC_LONGCOAT, TRUE);
	SET_CHECK(IDC_RDO_FORGE_UNIQUE_LONGCOAT, FALSE);
}


void CForgeDlg::OnBnClickedRdoForgeUniqueLongcoat()
{
	SET_CHECK(IDC_RDO_FORGE_RARE_LONGCOAT, FALSE);
	SET_CHECK(IDC_RDO_FORGE_EPIC_LONGCOAT, FALSE);
	SET_CHECK(IDC_RDO_FORGE_UNIQUE_LONGCOAT, TRUE);
}

void CForgeDlg::OnBnClickedRdoForgeRareSubweapon()
{
	SET_CHECK(IDC_RDO_FORGE_RARE_SUBWEAPON, TRUE);
	SET_CHECK(IDC_RDO_FORGE_EPIC_SUBWEAPON, FALSE);
	SET_CHECK(IDC_RDO_FORGE_UNIQUE_SUBWEAPON, FALSE);
}

void CForgeDlg::OnBnClickedRdoForgeEpicSubweapon()
{
	SET_CHECK(IDC_RDO_FORGE_RARE_SUBWEAPON, FALSE);
	SET_CHECK(IDC_RDO_FORGE_EPIC_SUBWEAPON, TRUE);
	SET_CHECK(IDC_RDO_FORGE_UNIQUE_SUBWEAPON, FALSE);
}


void CForgeDlg::OnBnClickedRdoForgeUniqueSubweapon()
{
	SET_CHECK(IDC_RDO_FORGE_RARE_SUBWEAPON, FALSE);
	SET_CHECK(IDC_RDO_FORGE_EPIC_SUBWEAPON, FALSE);
	SET_CHECK(IDC_RDO_FORGE_UNIQUE_SUBWEAPON, TRUE);
}


void CForgeDlg::OnBnClickedChkOpenForgeBeltBox()
{
	UpdateUI();
}


void CForgeDlg::OnBnClickedChkOpenForgeGloveBox()
{
	UpdateUI();
}


void CForgeDlg::OnBnClickedChkForgeWeapon()
{
	UpdateUI();
}


void CForgeDlg::OnBnClickedChkForgeExtraEquip()
{
	UpdateUI();
}


void CForgeDlg::OnBnClickedChkForgeClothes()
{
	UpdateUI();
}


void CForgeDlg::OnBnClickedChkForgeCap()
{
	UpdateUI();
}


void CForgeDlg::OnBnClickedChkForgeShoes()
{
	UpdateUI();
}


void CForgeDlg::OnBnClickedChkForgeShoulder()
{
	UpdateUI();
}


void CForgeDlg::OnBnClickedChkForgeLongcoat()
{
	UpdateUI();
}


void CForgeDlg::OnBnClickedChkForgeSubweapon()
{
	UpdateUI();
}


void CForgeDlg::OnBnClickedChkEnchantClothes()
{
	UpdateUI();
}


void CForgeDlg::OnBnClickedChkEnchantCap()
{
	UpdateUI();
}


void CForgeDlg::OnBnClickedChkEnchantShoes()
{
	UpdateUI();
}


void CForgeDlg::OnBnClickedChkEnchantShoulder()
{
	UpdateUI();
}


void CForgeDlg::OnBnClickedChkEnchantLongcoat()
{
	UpdateUI();
}

void CForgeDlg::OnBnClickedChkEnchantSubweapon()
{
	UpdateUI();
}

HBRUSH CForgeDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CChildPageDlg::OnCtlColor(pDC, pWnd, nCtlColor);
	switch (nCtlColor)
	{
	case CTLCOLOR_STATIC:
	{
		if (pWnd->GetDlgCtrlID() == IDC_STATIC_FORGE_NOTICE)
		{
			pDC->SetTextColor(RGB(226, 86, 129));
			return (HBRUSH)GetStockObject(NULL_BRUSH);
		}
		return hbr;
	}
	default:
		return hbr;
	}
}

void CForgeDlg::OnBnClickedChkEnchantCheckMoney()
{
	ENABLE_WINDOW(IDC_EDIT_ENCHANT_CHECK_MONEY_VAL, GET_CHECK(IDC_CHK_ENCHANT_CHECK_MONEY));
}


void CForgeDlg::OnBnClickedChkComposeEpicWeapon()
{
	// TODO: Add your control notification handler code here
}


void CForgeDlg::OnBnClickedBtnCharacterNo()
{
	CSocketManager* pSocketManager = theMainDlg->GetSocketManager();
	CAutoManager* pAutoManager = theMainDlg->GetAutoManager();
	if (pSocketManager != NULL && pAutoManager != NULL)
	{
		CAClientSocket* pClientSocket = (CAClientSocket*)pAutoManager->GetSocket(GetGameNo());
		pSocketManager->SendEventPacket(pClientSocket, GetGameNo(), e_UI_SO_Get_CharacterNo);
	}
	//PCLIENT_INFO pClientInfo = pAutoManager->GetClientInfo(GetGameNo());
	//SetDlgItemText(IDC_EDT_LEADER_CHARACTER_NAME, pClientInfo->szName);
}

void CForgeDlg::DisplayCharacterNo(QWORD qwCharacterNo)
{
	/*
	CString strCharacterNo;
	strCharacterNo.Format(_T("%llX"), qwCharacterNo);
	SetDlgItemText(IDC_EDT_CHARACTER_NO, strCharacterNo);
	*/
}

void CForgeDlg::OnBnClickedBtnSendPartyRequest()
{
	/*
	CString strCharacterNo;
	GetDlgItemText(IDC_EDT_CHARACTER_NO, strCharacterNo);
	QWORD qwCharacNo = _wcstoui64(strCharacterNo.GetBuffer(), NULL, 16);

	CString strCharacterName;
	GetDlgItemText(IDC_EDT_LEADER_CHARACTER_NAME, strCharacterName);

	CSocketManager* pSocketManager = theMainDlg->GetSocketManager();
	CAutoManager* pAutoManager = theMainDlg->GetAutoManager();
	if (pSocketManager != NULL && pAutoManager != NULL)
	{
		CAClientSocket* pClientSocket = (CAClientSocket*)pAutoManager->GetSocket(GetGameNo());

		TestPacket stPacket;
		memset(&stPacket, 0, sizeof(TestPacket));

		stPacket.dwLen = sizeof(stPacket);
		stPacket.nEmulNo = GetGameNo();
		stPacket.nOpcode = e_UI_SO_Send_PartyRequest;
		_tcscpy(stPacket.szStringVal, strCharacterName.GetBuffer());
		stPacket.qwValue2 = qwCharacNo;

		pSocketManager->SendTest(pClientSocket, &stPacket);
	}*/
}
