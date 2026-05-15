// MoreSettingDlg.cpp : implementation file
//

#include "stdafx.h"
#include "AutoUI.h"
#include "MoreSettingDlg.h"
#include "afxdialogex.h"
#include "../common/BaseType.h"
#include "AutoUIDlg.h"
#include "../common/BaseVariable.h"
#include "../common/StringDefine.h"
#include "../common/CryString.h"
#include "AutoManager.h"

// CMoreSettingDlg dialog

IMPLEMENT_DYNAMIC(CMoreSettingDlg, CDialogEx)

CMoreSettingDlg::CMoreSettingDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_MORE_SETTING, pParent)
{

}

CMoreSettingDlg::~CMoreSettingDlg()
{
}

void CMoreSettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CBO_EMUL_CPU, m_cboEmulCpu);
	DDX_Control(pDX, IDC_CBO_EMUL_RAM, m_cboEmulRam);
	DDX_Control(pDX, IDC_IP_MY_GLOBAL_ADDRESS, m_ctrlMyGlobalAddress);
}

void CMoreSettingDlg::OnBnClickedChkUseEmulSetting()
{
	BOOL bUse = GET_CHECK(IDC_CHK_USE_EMUL_SETTING);
	theMainDlg->GetSettingInfo()->stEmulatorInfo.bUse = bUse;
	ENABLE_WINDOW(IDC_EDT_RESOLUTION_X, bUse);
	ENABLE_WINDOW(IDC_EDT_RESOLUTION_Y, bUse);
	ENABLE_WINDOW(IDC_EDT_RESOLUTION_DPI, bUse);
	ENABLE_WINDOW(IDC_CBO_EMUL_CPU, bUse);
	ENABLE_WINDOW(IDC_CBO_EMUL_RAM, bUse);
}

void CMoreSettingDlg::LoadMoreSetting()
{
	PSETTING_INFO pSettingInfo = theMainDlg->GetSettingInfo();

	PEMULATOR_INFO pEmulInfo = theMainDlg->GetEmulatorInfo();

	SET_CHECK(IDC_CHK_USE_EMUL_SETTING, pEmulInfo->bUse);
	ENABLE_WINDOW(IDC_EDT_RESOLUTION_X, pEmulInfo->bUse);
	if (pEmulInfo->dwResolutionX == 0)
		pEmulInfo->dwResolutionX = GD_DEFAULT_RESOLUTION_X;
	SET_WND_INT(IDC_EDT_RESOLUTION_X, pEmulInfo->dwResolutionX);
	ENABLE_WINDOW(IDC_EDT_RESOLUTION_Y, pEmulInfo->bUse);
	if (pEmulInfo->dwResolutionY == 0)
		pEmulInfo->dwResolutionY = GD_DEFAULT_RESOLUTION_Y;
	SET_WND_INT(IDC_EDT_RESOLUTION_Y, pEmulInfo->dwResolutionY);
	ENABLE_WINDOW(IDC_EDT_RESOLUTION_DPI, pEmulInfo->bUse);
	if (pEmulInfo->dwResolutionDpi == 0)
		pEmulInfo->dwResolutionDpi = GD_DEFAULT_RESOLUTION_DPI;
	SET_WND_INT(IDC_EDT_RESOLUTION_DPI, pEmulInfo->dwResolutionDpi);

	for (int i = 0; i < m_cboEmulCpu.GetCount(); i++)
	{
		if (m_cboEmulCpu.GetItemData(i) == pEmulInfo->dwCpuCount)
		{
			m_cboEmulCpu.SetCurSel(i);
			break;
		}
	}

	for (int i = 0; i < m_cboEmulRam.GetCount(); i++)
	{
		if (m_cboEmulRam.GetItemData(i) == pEmulInfo->dwRamSize)
		{
			m_cboEmulRam.SetCurSel(i);
			break;
		}
	}

	m_cboEmulCpu.EnableWindow(pEmulInfo->bUse);
	m_cboEmulRam.EnableWindow(pEmulInfo->bUse);

	SET_CHECK(IDC_CHK_CHANGE_SELLITEM_SETTING, pSettingInfo->dwChangeSellItemSetting & 1);
	SET_CHECK(IDC_CHK_CHANGE_OPTION_ROOT, pSettingInfo->dwChangeSellItemSetting & 2);
	SET_CHECK(IDC_CHK_SELL_UNIQ_EQUIP, pSettingInfo->dwChangeSellItemSetting & 4);
	SET_CHECK(IDC_CHK_SELL_EPIC_EQUIP, pSettingInfo->dwChangeSellItemSetting & 8);
	SET_CHECK(IDC_CHK_SELL_ACCESSORY, pSettingInfo->dwChangeSellItemSetting & 16);
	SET_CHECK(IDC_CHK_SELL_MISC, pSettingInfo->dwChangeSellItemSetting & 32);
	SET_CHECK(IDC_CHK_AUTO_EQUIP_PET_BUFF, pSettingInfo->bAutoEquipPetAndBuff);
	SET_CHECK(IDC_CHK_BRIDGE_MODE, pEmulInfo->bBridgeMode);
	ENABLE_WINDOW(IDC_IP_MY_GLOBAL_ADDRESS, pEmulInfo->bBridgeMode);

	if (pEmulInfo->dwGlobalIpAddress == 0)
	{
		char szIpAddress[SHORT_STRING_LEN] = { 0 };
		GetExternalIpAddress(szIpAddress);

		int ip0, ip1, ip2, ip3;
		gCryString(GD_FOUR_INT_LOWER_FORMAT);
		sscanf(szIpAddress, g_strGD_FOUR_INT_LOWER_FORMAT, &ip0, &ip1, &ip2, &ip3);
		m_ctrlMyGlobalAddress.SetAddress(ip0, ip1, ip2, ip3);
	}
	else
		m_ctrlMyGlobalAddress.SetAddress(pEmulInfo->dwGlobalIpAddress);
	SET_CHECK(IDC_CHK_USE_AUCTION_GLOBAL, pSettingInfo->bUseAuctionGlobal);
	SET_CHECK(IDC_CHK_MOMO_40_AFTER_VERSION, pSettingInfo->bMomo40AfterVersion);
	SET_CHECK(IDC_CHK_USE_64BIT_EMUL, pSettingInfo->bMomo64BitVersion);
	SET_CHECK(IDC_CHK_VALUATE_SUIT_ITEM, pSettingInfo->bValuateSuitItem);
	SET_CHECK(IDC_CHK_USE_VPN, pEmulInfo->bUseVpn);
	SET_CHECK(IDC_CHK_AUTO_MOUNT_POTION, pSettingInfo->bAutoMountPotion);

	SET_CHECK(IDC_CHK_AUTO_USE_MESO_TICKET, pSettingInfo->bAutoUseMesoTicket);
	SET_CHECK(IDC_CHK_AUTO_USE_ABRASIVE, pSettingInfo->bAutoUseAbrasiveBox);
	SET_CHECK(IDC_CHK_AUTO_USE_PET_BOX, pSettingInfo->bAutoUsePetBox);
	SET_CHECK(IDC_CHK_AUTO_USE_INVEN_EXPAND, pSettingInfo->bAutoUseInvenExpand);
	SET_CHECK(IDC_CHK_AUTO_USE_STORE_EXPAND, pSettingInfo->bAutoUseStoreExpand);
	SET_CHECK(IDC_CHK_NO_USE_ALL_ITEM, pSettingInfo->bNoUseAllItem);
	SET_CHECK(IDC_CHK_CLOSE_ADVERTISEMENT, pSettingInfo->bCloseAdvertise);
	SET_CHECK(IDC_CHK_RESTART_EMULATOR, pSettingInfo->bRestartEmulWithGame);
	SET_CHECK(IDC_CHK_USE_ANY_ABRASIVE, pSettingInfo->bUseAbrasiveAtOnce);
}

void CMoreSettingDlg::OnBnClickedChkBridgeMode()
{
	BOOL bBridgeMode = GET_CHECK(IDC_CHK_BRIDGE_MODE);
	theMainDlg->GetEmulatorInfo()->bBridgeMode = bBridgeMode;
	ENABLE_WINDOW(IDC_IP_MY_GLOBAL_ADDRESS, bBridgeMode);
}

void CMoreSettingDlg::SaveMoreSetting()
{
	PEMULATOR_INFO pEmulInfo = theMainDlg->GetEmulatorInfo();
	PSETTING_INFO pSettingInfo = theMainDlg->GetSettingInfo();

	pEmulInfo->bUse = GET_CHECK(IDC_CHK_USE_EMUL_SETTING);
	pEmulInfo->dwResolutionX = GET_WND_INT(IDC_EDT_RESOLUTION_X);
	if (pEmulInfo->dwResolutionX == 0)
		pEmulInfo->dwResolutionX = GD_DEFAULT_RESOLUTION_X;
	pEmulInfo->dwResolutionY = GET_WND_INT(IDC_EDT_RESOLUTION_Y);
	if (pEmulInfo->dwResolutionY == 0)
		pEmulInfo->dwResolutionY = GD_DEFAULT_RESOLUTION_Y;
	pEmulInfo->dwResolutionDpi = GET_WND_INT(IDC_EDT_RESOLUTION_DPI);
	if (pEmulInfo->dwResolutionDpi == 0)
		pEmulInfo->dwResolutionDpi = GD_DEFAULT_RESOLUTION_DPI;
	pEmulInfo->dwCpuCount = m_cboEmulCpu.GetItemData(m_cboEmulCpu.GetCurSel());
	pEmulInfo->dwRamSize = m_cboEmulRam.GetItemData(m_cboEmulRam.GetCurSel());

	pSettingInfo->dwChangeSellItemSetting = 0;
	if (GET_CHECK(IDC_CHK_CHANGE_SELLITEM_SETTING))
		pSettingInfo->dwChangeSellItemSetting |= 1;
	if (GET_CHECK(IDC_CHK_CHANGE_OPTION_ROOT))
		pSettingInfo->dwChangeSellItemSetting |= 2;
	if (GET_CHECK(IDC_CHK_SELL_UNIQ_EQUIP))
		pSettingInfo->dwChangeSellItemSetting |= 4;
	if (GET_CHECK(IDC_CHK_SELL_EPIC_EQUIP))
		pSettingInfo->dwChangeSellItemSetting |= 8;
	if (GET_CHECK(IDC_CHK_SELL_ACCESSORY))
		pSettingInfo->dwChangeSellItemSetting |= 16;
	if (GET_CHECK(IDC_CHK_SELL_MISC))
		pSettingInfo->dwChangeSellItemSetting |= 32;
	pSettingInfo->bAutoEquipPetAndBuff = GET_CHECK(IDC_CHK_AUTO_EQUIP_PET_BUFF);
	pEmulInfo->bBridgeMode = GET_CHECK(IDC_CHK_BRIDGE_MODE);
	m_ctrlMyGlobalAddress.GetAddress(pEmulInfo->dwGlobalIpAddress);
	pSettingInfo->bUseAuctionGlobal = GET_CHECK(IDC_CHK_USE_AUCTION_GLOBAL);
	pSettingInfo->bMomo40AfterVersion = GET_CHECK(IDC_CHK_MOMO_40_AFTER_VERSION);
	pSettingInfo->bMomo64BitVersion = GET_CHECK(IDC_CHK_USE_64BIT_EMUL);
	pSettingInfo->bValuateSuitItem = GET_CHECK(IDC_CHK_VALUATE_SUIT_ITEM);
	pSettingInfo->bAutoMountPotion = GET_CHECK(IDC_CHK_AUTO_MOUNT_POTION);
	pEmulInfo->bUseVpn = GET_CHECK(IDC_CHK_USE_VPN);
	pSettingInfo->bAutoUseMesoTicket = GET_CHECK(IDC_CHK_AUTO_USE_MESO_TICKET);
	pSettingInfo->bAutoUseAbrasiveBox = GET_CHECK(IDC_CHK_AUTO_USE_ABRASIVE);
	pSettingInfo->bAutoUsePetBox = GET_CHECK(IDC_CHK_AUTO_USE_PET_BOX);
	pSettingInfo->bAutoUseInvenExpand = GET_CHECK(IDC_CHK_AUTO_USE_INVEN_EXPAND);
	pSettingInfo->bAutoUseStoreExpand = GET_CHECK(IDC_CHK_AUTO_USE_STORE_EXPAND);
	pSettingInfo->bNoUseAllItem = GET_CHECK(IDC_CHK_NO_USE_ALL_ITEM);
	pSettingInfo->bCloseAdvertise = GET_CHECK(IDC_CHK_CLOSE_ADVERTISEMENT);
	pSettingInfo->bRestartEmulWithGame = GET_CHECK(IDC_CHK_RESTART_EMULATOR);
	pSettingInfo->bUseAbrasiveAtOnce = GET_CHECK(IDC_CHK_USE_ANY_ABRASIVE);

	::SendMessage(theMainDlg->GetSafeHwnd(), GD_WM_SAVE_UI_SETTING_NOTICE, 0, 0);
}

void CMoreSettingDlg::OnCbnSelchangeCboEmulCpu()
{
	CComboBox* pComboCpu = (CComboBox*)GetDlgItem(IDC_CBO_EMUL_CPU);
	int nCurSel = pComboCpu->GetCurSel();
	DWORD dwCpuCount = pComboCpu->GetItemData(nCurSel);
	theMainDlg->GetEmulatorInfo()->dwCpuCount = dwCpuCount;
}

void CMoreSettingDlg::OnCbnSelchangeCboEmulRam()
{
	PSETTING_INFO pSettingInfo = theMainDlg->GetSettingInfo();

	CComboBox* pComboRam = (CComboBox*)GetDlgItem(IDC_CBO_EMUL_RAM);
	int nCurSel = pComboRam->GetCurSel();
	DWORD dwRamSize = pComboRam->GetItemData(nCurSel);
	pSettingInfo->stEmulatorInfo.dwRamSize = dwRamSize;
}

BOOL CMoreSettingDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	SET_CHECK(IDC_CHK_USE_EMUL_SETTING, FALSE);
	ENABLE_WINDOW(IDC_EDT_RESOLUTION_X, FALSE);
	ENABLE_WINDOW(IDC_EDT_RESOLUTION_Y, FALSE);
	ENABLE_WINDOW(IDC_EDT_RESOLUTION_DPI, FALSE);
	ENABLE_WINDOW(IDC_CBO_EMUL_CPU, FALSE);
	ENABLE_WINDOW(IDC_CBO_EMUL_RAM, FALSE);

	gCryString(GD_STR_RECOMMEND);
	CString strRecommend = g_strGD_STR_RECOMMEND;
	CString strTemp;
	for (int i = 0; i < GD_MAX_CPU_COUNT; i++)
	{
		gCryString(GD_STR_CPU_CORE_CNT);
		CString strCoreCnt = g_strGD_STR_CPU_CORE_CNT;
		strTemp.Format(strCoreCnt, i + 1);
		if (i == 0)
			strTemp.Append(strRecommend);
		m_cboEmulCpu.AddString(strTemp);
		m_cboEmulCpu.SetItemData(i, i + 1);
	}
	m_cboEmulCpu.SetCurSel(0);

	gCryString(GD_STR_MEMORY_CNT);
	CString strMemCnt = g_strGD_STR_MEMORY_CNT;
	for (int i = 0; i < GD_RAM_SIZE_COUNT; i++)
	{
		strTemp.Format(strMemCnt, g_aryRamSize[i]);
		if (i == 5)
			strTemp.Append(strRecommend);
		m_cboEmulRam.AddString(strTemp);
		m_cboEmulRam.SetItemData(i, g_aryRamSize[i]);
	}
	m_cboEmulRam.SetCurSel(5);

	LoadMoreSetting();

	return TRUE;
}

void CMoreSettingDlg::OnBnClickedChkUseAuctionGlobal()
{
	SaveMoreSetting();
}

BEGIN_MESSAGE_MAP(CMoreSettingDlg, CDialogEx)
	ON_BN_CLICKED(IDC_CHK_USE_EMUL_SETTING, &CMoreSettingDlg::OnBnClickedChkUseEmulSetting)
	ON_CBN_SELCHANGE(IDC_CBO_EMUL_CPU, &CMoreSettingDlg::OnCbnSelchangeCboEmulCpu)
	ON_CBN_SELCHANGE(IDC_CBO_EMUL_RAM, &CMoreSettingDlg::OnCbnSelchangeCboEmulRam)
	ON_BN_CLICKED(IDC_CHK_BRIDGE_MODE, &CMoreSettingDlg::OnBnClickedChkBridgeMode)
	ON_BN_CLICKED(IDC_CHK_USE_AUCTION_GLOBAL, &CMoreSettingDlg::OnBnClickedChkUseAuctionGlobal)
	ON_BN_CLICKED(IDOK, &CMoreSettingDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CMoreSettingDlg::OnBnClickedCancel)
END_MESSAGE_MAP()

// CMoreSettingDlg message handlers


void CMoreSettingDlg::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	SaveMoreSetting();

	CDialogEx::OnOK();
}


void CMoreSettingDlg::OnBnClickedCancel()
{
	// TODO: Add your control notification handler code here
	CDialogEx::OnCancel();
}
