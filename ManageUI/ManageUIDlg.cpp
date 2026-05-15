
// ManageUIDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ManageUI.h"
#include "ManageUIDlg.h"
#include "afxdialogex.h"
#include "../common/network/MServerSocket.h"
#include "../common/network/MClientSocket.h"
#include "ClientInfo.h"
#include "EmulatorInfo.h"
#include "EmulInfoDlg.h"
#include "PcInfoDlg.h"
#include "../common/dbg.h"

#define LD_MANAGER_SETTING_FILE_NAME		_T("manager.ini")
#define GD_TIMER_UPDATE_DATA				2002

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CString GetAppPath()
{
	TCHAR szPath[MAX_PATH];
	::GetModuleFileName(NULL, szPath, MAX_PATH);

	TCHAR* pTemp = _tcsrchr(szPath, '\\');
	if (pTemp != NULL)
		*pTemp = 0;

	CString strPath = szPath;

	return strPath;
}

// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CManageUIDlg dialog



CManageUIDlg::CManageUIDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_MANAGEUI_DIALOG, pParent)
{
	theMainDlg = this;
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_bInitControls = FALSE;
	m_pServerSocket = NULL;
	m_aryClientInfo.clear();
	m_aryPCGameInfo.clear();

	m_nComputerCnt = 0;
}

void CManageUIDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_START_STOP, m_btnStartStop);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
	DDX_Control(pDX, IDC_TAB_CONTAINER, m_tabContainer);
	DDX_Control(pDX, IDC_LBL_MONEY_UNIT, m_lblMoneyUnit);
	DDX_Control(pDX, IDC_CBO_MONEY_UNIT, m_cboMoneyUnit);
}

BEGIN_MESSAGE_MAP(CManageUIDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BTN_START_STOP, &CManageUIDlg::OnBnClickedBtnStartStop)
	ON_BN_CLICKED(IDCANCEL, &CManageUIDlg::OnBnClickedCancel)
	ON_WM_SIZE()
	ON_WM_DESTROY()
	ON_MESSAGE(NET_MSG_ACCEPT_CLIENT, &CManageUIDlg::OnAccept)
	ON_MESSAGE(NET_MSG_CONNECT_SOCKET, &CManageUIDlg::OnConnect)
	ON_MESSAGE(NET_MSG_RECEIVE_SOCKET, &CManageUIDlg::OnReceive)
	ON_MESSAGE(NET_MSG_CLOSE_SOCKET, &CManageUIDlg::OnDisconnect)
//	ON_WM_TIMER()
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_CONTAINER, &CManageUIDlg::OnSelchangeTabContainer)
	ON_CBN_SELCHANGE(IDC_CBO_MONEY_UNIT, &CManageUIDlg::OnSelchangeCboMoneyUnit)
	ON_WM_CTLCOLOR()
	ON_WM_TIMER()
	ON_COMMAND_RANGE(GD_COLUMN_ID_BASE + EMUL_COL_NO, GD_COLUMN_ID_BASE + EMUL_COL_BLOCK_TIME, &CManageUIDlg::OnColumnMenuChanged)
END_MESSAGE_MAP()


// CManageUIDlg message handlers

BOOL CManageUIDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	LoadSetting();

	InitControls();
	AdjustControls();
	m_bInitControls = TRUE;


	LoadPCData();
	m_pEmulInfoDlg->RefreshListItemInfo();

	OnBnClickedBtnStartStop();

	SetTimer(GD_TIMER_UPDATE_DATA, 10000, NULL);

	return TRUE;  // return TRUE  unless you set the focus to a control
}

PCGameData* CManageUIDlg::GetAccountData(WCHAR* wszPCName)
{
	PCGameData* pData = NULL;

	for (vector<PCGameData*>::iterator itor = m_aryPCGameInfo.begin(); itor != m_aryPCGameInfo.end(); itor++)
	{
		PCGameData* pGameData = *itor;
		if (wcscmp(pGameData->wszPCName, wszPCName) == 0)
		{
			pData = pGameData;
			break;
		}
	}

	return pData;
}

PCGameData* CManageUIDlg::AddAccountData(WCHAR* wszPCName)
{
	PCGameData* pGameData = new PCGameData;
	memset(pGameData, 0, sizeof(PCGameData));
	wcscpy_s(pGameData->wszPCName, wszPCName);
	m_aryPCGameInfo.push_back(pGameData);

	return pGameData;
}

void CManageUIDlg::SetAccountData(MInfoPacket* pPacket)
{
	PCGameData* pGameData = GetAccountData(pPacket->szComName);
	if (pGameData == NULL)
		pGameData = AddAccountData(pPacket->szComName);

	if (pGameData == NULL)
		return;

	for (int i = 0; i < pPacket->nCount; i++)
	{
		PEmulInfo pEmulInfo = &pPacket->aryEmulInfo[i];

		int nGameNo = pEmulInfo->nEmulNo;
		int nGameSubNo = pEmulInfo->nSubGameNo;
		if (nGameSubNo == -1) continue;

		AccountData* pData = &pGameData->m_aryAccountData[nGameNo - 1][nGameSubNo];
		pData->nGameNo = nGameNo;
		pData->nActiveCharcNo = pEmulInfo->nCharacterSlotNo + 1;
		pData->nRemainTime = pEmulInfo->nRemainTime;
		pData->stBlockedTime = pEmulInfo->stBlockedTime;
		wcscpy_s(pData->szCard, GD_SHORT_STR_LEN, pEmulInfo->szCard);
		wcscpy_s(pData->szRegion, GD_TINY_STR_LEN, pEmulInfo->szRegion);
		wcscpy_s(pData->szServer, GD_TINY_STR_LEN, pEmulInfo->szServer);
		wcscpy_s(pData->wszAccountName, MEDIUM_STRING_LEN, pEmulInfo->wszAccountName);

		if (pEmulInfo->nJob > 0)
		{
			if (pData->arySlotData[pEmulInfo->nCharacterSlotNo].nSaveDate == 0)
			{
				pData->arySlotData[pEmulInfo->nCharacterSlotNo].nStartMoney = 0;
				pData->arySlotData[pEmulInfo->nCharacterSlotNo].nStartRedMoney = 0;
			}
			else if(pData->arySlotData[pEmulInfo->nCharacterSlotNo].nSaveDate != pEmulInfo->nSaveDate)
			{
				pData->arySlotData[pEmulInfo->nCharacterSlotNo].nStartMoney = pEmulInfo->nMoney;
				pData->arySlotData[pEmulInfo->nCharacterSlotNo].nStartRedMoney = pEmulInfo->nRedMoney;
			}
		}

		int nStartMoney = pData->arySlotData[pEmulInfo->nCharacterSlotNo].nStartMoney;
		int nStartRedMoney = pData->arySlotData[pEmulInfo->nCharacterSlotNo].nStartRedMoney;
		XMsg(L"GameMoney:%lld,%lld", nStartMoney, nStartRedMoney);

		memcpy(&pData->arySlotData[pEmulInfo->nCharacterSlotNo], pEmulInfo, sizeof(EmulInfo));

		pData->arySlotData[pEmulInfo->nCharacterSlotNo].nStartMoney = nStartMoney;
		pData->arySlotData[pEmulInfo->nCharacterSlotNo].nStartRedMoney = nStartRedMoney;

		XMsg(L"GameNo:%d,%d", nGameNo, nGameSubNo);
	}
}

void CManageUIDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CManageUIDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CManageUIDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CManageUIDlg::OnBnClickedBtnStartStop()
{
	if (m_pServerSocket == NULL)
	{
 		m_pServerSocket = new CMServerSocket(this);
		m_pServerSocket->Create(GD_MANAGER_TOOL_PORT);
		m_pServerSocket->Listen();

		m_btnStartStop.SetWindowText(_T("停止"));

		if (m_pEmulInfoDlg != NULL)
			m_pEmulInfoDlg->StartMonitor();
	}
	else
	{
		CleanSocket();
		CleanClients();
		m_btnStartStop.SetWindowText(_T("開始"));

		if (m_pEmulInfoDlg != NULL)
			m_pEmulInfoDlg->StopMonitor();
		if (m_pPcInfoDlg)
			m_pPcInfoDlg->StopPCList();
	}
}


void CManageUIDlg::OnBnClickedCancel()
{
	if (MessageBox(_T("您要关闭程序?"), _T("管理工具"), MB_YESNO) == IDYES)
		CDialogEx::OnCancel();
}

void CManageUIDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	if (m_bInitControls == TRUE)
		AdjustControls();
}

void CManageUIDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	CleanSocket();
	CleanClients();
	CleanPCGameData();

	SaveSetting();

	if (m_pEmulInfoDlg != NULL)
	{
		delete m_pEmulInfoDlg;
		m_pEmulInfoDlg = NULL;
	}

	if (m_pPcInfoDlg != NULL)
	{
		delete m_pPcInfoDlg;
		m_pPcInfoDlg = NULL;
	}
}

void CManageUIDlg::OnSelchangeTabContainer(NMHDR *pNMHDR, LRESULT *pResult)
{
	int nIndex = m_tabContainer.GetCurSel();

	SwitchChildWindow(nIndex);

	*pResult = 0;
}

void CManageUIDlg::OnSelchangeCboMoneyUnit()
{
	int nCurSel = m_cboMoneyUnit.GetCurSel();
	m_stSetting.nUnit = m_cboMoneyUnit.GetItemData(nCurSel);

	if (m_pEmulInfoDlg != NULL)
		m_pEmulInfoDlg->UpdateNumber();

	if (m_pPcInfoDlg != NULL)
		m_pPcInfoDlg->UpdateNumber();
}

LRESULT CManageUIDlg::OnAccept(WPARAM w, LPARAM l)
{
	CMClientSocket* pClientSocket = (CMClientSocket*)w;
	CClientInfo* pNewClientInfo = new CClientInfo(pClientSocket);
	m_aryClientInfo.push_back(pNewClientInfo);
	return 0;
}

LRESULT CManageUIDlg::OnConnect(WPARAM w, LPARAM l)
{
	return 0;
}

LRESULT CManageUIDlg::OnDisconnect(WPARAM w, LPARAM l)
{
	CMClientSocket* pClientSocket = (CMClientSocket*)w;

#if 0
	for (vector<CClientInfo*>::iterator itor = m_aryClientInfo.begin(); itor != m_aryClientInfo.end(); itor++)
	{
		CClientInfo* pClientInfo = *itor;
		if (pClientInfo->GetClientSocket() == pClientSocket)
		{
			int nEmulCount = pClientInfo->GetEmulatorCount();
			for (int i = 0; i < nEmulCount; i++)
			{
				CEmulatorInfo* pEmulator = pClientInfo->GetEmulatorByIndex(i);
				if (m_pEmulInfoDlg != NULL)
					m_pEmulInfoDlg->DeleteListItemInfo(pEmulator);
			}

			if (m_pPcInfoDlg != NULL)
				m_pPcInfoDlg->DeleteClientInfo(pClientInfo);

			delete pClientInfo;
			m_aryClientInfo.erase(itor);
			break;
		}
	}
#else
	for (vector<CClientInfo*>::iterator itor = m_aryClientInfo.begin(); itor != m_aryClientInfo.end(); itor++)
	{
		CClientInfo* pClientInfo = *itor;
		if (pClientInfo->GetClientSocket() == pClientSocket)
		{
			pClientInfo->SetGabageClient();
			for (int i = 0; i < pClientInfo->GetEmulatorCount(); i++)
			{
				pClientInfo->GetEmulatorByIndex(i)->SetCurChannel(0);
			}
			if (m_pPcInfoDlg)
				m_pPcInfoDlg->UpdateClientInfo(pClientInfo);
			/*if (m_pEmulInfoDlg)
				m_pEmulInfoDlg->UpdateClientInfo(pClientInfo);*/
		}
	}
#endif

	return 0;
}

LRESULT CManageUIDlg::OnReceive(WPARAM w, LPARAM l)
{
	CMClientSocket* pClientSocket = (CMClientSocket*)w;
	MPacket* pPacket = (MPacket*)l;

	switch (pPacket->nOpcode)
	{
	case e_MPacketOpcode_Info:
	{		
		MInfoPacket* pInfoPacket = (MInfoPacket*)pPacket;
		CClientInfo* pClientInfo = GetClientInfo(pClientSocket);

		for (vector<CClientInfo*>::iterator itor = m_aryClientInfo.begin(); itor != m_aryClientInfo.end(); itor++)
		{
			CClientInfo* pCurClientInfo = *itor;
			if (pCurClientInfo != NULL)
			{
				if (pCurClientInfo->IsGabageClient() && pCurClientInfo->GetComName().Compare(pInfoPacket->szComName) == 0)
				{
					int nEmulCount = pCurClientInfo->GetEmulatorCount();
					for (int i = 0; i < nEmulCount; i++)
					{
						CEmulatorInfo* pEmulator = pCurClientInfo->GetEmulatorByIndex(i);
						if (pEmulator->GetAccountBlockTime().dwYear != 0 && pInfoPacket->aryEmulInfo[i].nCurrentChannel == 0)
						{
							CEmulatorInfo* pNewEmulator = pClientInfo->GetEmulatorByIndex(i);
							memcpy(pNewEmulator, pEmulator, sizeof(CEmulatorInfo));
						}

						if (m_pEmulInfoDlg != NULL)
							m_pEmulInfoDlg->DeleteListItemInfo(pEmulator);
					}

					if (m_pPcInfoDlg != NULL)
						m_pPcInfoDlg->DeleteClientInfo(pCurClientInfo);

					delete pCurClientInfo;
					m_aryClientInfo.erase(itor);
					break;
				}
			}
		}

		if (pClientInfo != NULL)
		{
			pClientInfo->SetComName(pInfoPacket->szComName);
			pClientInfo->SetCpuName(pInfoPacket->szCpuName);
			pClientInfo->SetCpuUsage(pInfoPacket->cpuUsage);
			pClientInfo->SetMemoryFree(pInfoPacket->memoryFree);
			pClientInfo->SetMemoryTotal(pInfoPacket->memoryTotal);
			pClientInfo->SetGpuName(pInfoPacket->szGpuName);
			pClientInfo->SetGpuUsage(pInfoPacket->gpuUsage);
			pClientInfo->SetGpuMemoryUsage(pInfoPacket->gpuMemoryUsage);
			pClientInfo->SetGpuMemoryTotal(pInfoPacket->gpuMemoryTotal);

			for (int i = 0; i < pInfoPacket->nCount; i++)
			{
				if (pClientInfo->GetEmulatorByIndex(i) && 
					(pClientInfo->GetEmulatorByIndex(i)->GetCurChannel() > 0 || 
						pClientInfo->GetEmulatorByIndex(i)->GetAccountBlockTime().dwYear > 0) &&
					pInfoPacket->aryEmulInfo[i].nCurrentChannel == 0)
				{
					pClientInfo->GetEmulatorByIndex(i)->SetCurChannel(0);
				}
				else
				{
					int nGameNo = pInfoPacket->aryEmulInfo[i].nEmulNo - 1;
					int nGameSubNo = pInfoPacket->aryEmulInfo[i].nSubGameNo;
					SetAccountData(pInfoPacket);
					SavePCData(pInfoPacket->szComName);

					CEmulatorInfo newInfo(pClientInfo);
					newInfo.SetEmulNo(pInfoPacket->aryEmulInfo[i].nEmulNo);
					newInfo.SetLevel(pInfoPacket->aryEmulInfo[i].nLevel);
					newInfo.SetMoney(pInfoPacket->aryEmulInfo[i].nMoney);
					newInfo.SetRedMoney(pInfoPacket->aryEmulInfo[i].nRedMoney);
					newInfo.SetStorageGold(pInfoPacket->aryEmulInfo[i].nStorageGold);
					newInfo.SetStorageBonusGold(pInfoPacket->aryEmulInfo[i].nStorageBonusGold);
					newInfo.SetParty(pInfoPacket->aryEmulInfo[i].nParty);
					newInfo.SetInventory(pInfoPacket->aryEmulInfo[i].nInvenEmptySlot);
					newInfo.SetRegion(pInfoPacket->aryEmulInfo[i].szRegion);
					newInfo.SetServer(pInfoPacket->aryEmulInfo[i].szServer);
					newInfo.SetCharName(pInfoPacket->aryEmulInfo[i].szCharName);
					newInfo.SetBattlePoint(pInfoPacket->aryEmulInfo[i].nBattlePoint);
					newInfo.SetCharacterSlotNo(pInfoPacket->aryEmulInfo[i].nCharacterSlotNo);
					newInfo.SetCurChannel(pInfoPacket->aryEmulInfo[i].nCurrentChannel);
					newInfo.SetIsStrangerExist(pInfoPacket->aryEmulInfo[i].bStrangerExist);
					newInfo.SetAccountBlockTime(pInfoPacket->aryEmulInfo[i].stBlockedTime);
					newInfo.SetAdventurePoint(pInfoPacket->aryEmulInfo[i].nAdventurePoint);
					newInfo.SetStarForce(pInfoPacket->aryEmulInfo[i].nStarForce);
					newInfo.SetAraneForce(pInfoPacket->aryEmulInfo[i].nStarForce);
					newInfo.SetJob((E_JobType)pInfoPacket->aryEmulInfo[i].nJob);
					newInfo.SetCardName(pInfoPacket->aryEmulInfo[i].szCard);
					newInfo.SetCurLocation(pInfoPacket->aryEmulInfo[i].wszCurLocation);
					newInfo.SetCardRemainTime(pInfoPacket->aryEmulInfo[i].nRemainTime);
					newInfo.SetPetExpireSoon(pInfoPacket->aryEmulInfo[i].bPetExpireSoon);
					pClientInfo->AddEmulator(&newInfo);
				}
			}

			/*int nEmulCount = pClientInfo->GetEmulatorCount();
			for (int i = nEmulCount - 1; i >= 0; i--)
			{
				CEmulatorInfo* pEmulator = pClientInfo->GetEmulatorByIndex(i);
				if (pEmulator != NULL)
				{
					BOOL bExist = FALSE;
					for (int j = 0; j < pInfoPacket->nCount; j++)
					{
						if (pInfoPacket->aryEmulInfo[j].nEmulNo == pEmulator->GetEmulNo())
						{
							bExist = TRUE;
							break;
						}
					}
					if (bExist == FALSE)
					{
						pClientInfo->DeleteEmulator(pEmulator->GetEmulNo());
					}
				}
			}*/

			/*
			if (m_pEmulInfoDlg != NULL)
				m_pEmulInfoDlg->UpdateClientInfo(pClientInfo);*/

			if (m_pPcInfoDlg != NULL)
				m_pPcInfoDlg->UpdateClientInfo(pClientInfo);
		}
		break;
	}
	default:
		break;
	}

	delete pPacket;

	return 0;
}

void CManageUIDlg::InitControls()
{
	MoveWindow(0, 0, 1400, 720);

	m_pEmulInfoDlg = new CEmulInfoDlg;
	m_pEmulInfoDlg->Create(CEmulInfoDlg::IDD, &m_tabContainer);
	m_pEmulInfoDlg->ShowWindow(SW_HIDE);

	m_pPcInfoDlg = new CPcInfoDlg;
	m_pPcInfoDlg->Create(CPcInfoDlg::IDD, &m_tabContainer);
	m_pPcInfoDlg->ShowWindow(SW_HIDE);

	m_pCurShowWnd = m_pEmulInfoDlg;
	m_pCurShowWnd->ShowWindow(SW_SHOW);

	m_tabContainer.InsertItem(0, _T("窗口"));
	m_tabContainer.InsertItem(1, _T("PC"));

	m_cboMoneyUnit.AddString(_T("正常顯示"));
	m_cboMoneyUnit.SetItemData(0, 1);
	m_cboMoneyUnit.AddString(_T("百萬"));
	m_cboMoneyUnit.SetItemData(1, 1000000);
	m_cboMoneyUnit.AddString(_T("千萬"));
	m_cboMoneyUnit.SetItemData(2, 10000000);
	m_cboMoneyUnit.AddString(_T("億"));
	m_cboMoneyUnit.SetItemData(3, 100000000);
	m_cboMoneyUnit.SetCurSel(0);

	CString strCaption;
	strCaption.Format(_T("管理工具(%s)"), GD_MANAGER_VERSION);
	SetWindowText(strCaption);
}

void CManageUIDlg::AdjustControls()
{
	int x, y, width, height;
	CRect rcWindow, rcTabControl;

	GetClientRect(rcWindow);

	x = 5;		y = 5;
	width = rcWindow.Width() - 10;	height = rcWindow.Height() - 50;
	m_tabContainer.MoveWindow(x, y, width, height);

	m_tabContainer.GetClientRect(&rcTabControl);

	x = 2; y = 22;
	width = rcTabControl.Width() - x * 2;
	height = rcTabControl.Height() - x - y;
	m_pEmulInfoDlg->MoveWindow(x, y, width, height);
	m_pPcInfoDlg->MoveWindow(x, y, width, height);

	x = 50;	y = rcTabControl.Height() + 13;
	width = 80;		height = 20;
	m_lblMoneyUnit.MoveWindow(x, y, width, height);

	x += width + 5;		y = rcTabControl.Height() + 10;
	width = 100;		height = 30;
	m_cboMoneyUnit.MoveWindow(x, y, width, height);

	width = 100;		height = 30;
	x = (rcWindow.Width() - width * 2 - 100) / 2;		y = rcTabControl.Height() + 10;
	m_btnStartStop.MoveWindow(x, y, width, height);

	x += width + 100;
	width = 100;		height = 30;
	m_btnCancel.MoveWindow(x, y, width, height);

	x = rcWindow.Width() - 200;		y = rcTabControl.TopLeft().x + 5;
	GetDlgItem(IDC_STATIC_LINKED_COM_CNT)->MoveWindow(x, y, 150, 20);
}

void CManageUIDlg::SwitchChildWindow(int nIndex)
{
	if (m_pCurShowWnd != NULL)
		m_pCurShowWnd->ShowWindow(SW_HIDE);

	if (nIndex == 0)
		m_pCurShowWnd = m_pEmulInfoDlg;
	else if (nIndex == 1)
		m_pCurShowWnd = m_pPcInfoDlg;

	m_pCurShowWnd->ShowWindow(SW_SHOW);
}

void CManageUIDlg::CleanSocket()
{
	if (m_pServerSocket != NULL)
	{
		delete m_pServerSocket;
		m_pServerSocket = NULL;
	}
}

void CManageUIDlg::CleanClients()
{
	for (vector<CClientInfo*>::iterator itor = m_aryClientInfo.begin(); itor != m_aryClientInfo.end(); itor++)
	{
		CClientInfo* pClientInfo = *itor;
		delete pClientInfo;
	}
	m_aryClientInfo.clear();
}

void CManageUIDlg::CleanPCGameData()
{
	for (vector<PCGameData*>::iterator itor = m_aryPCGameInfo.begin(); itor != m_aryPCGameInfo.end(); itor++)
	{
		PCGameData* pClientInfo = *itor;
		delete pClientInfo;
	}
	m_aryPCGameInfo.clear();
}

CClientInfo* CManageUIDlg::GetClientInfo(CMClientSocket* pClientSocket)
{
	CClientInfo* pResult = NULL;
	for (vector<CClientInfo*>::iterator itor = m_aryClientInfo.begin(); itor != m_aryClientInfo.end(); itor++)
	{
		CClientInfo* pClientInfo = *itor;
		if (pClientInfo != NULL)
		{
			if (pClientInfo->GetClientSocket() == pClientSocket)
			{
				pResult = pClientInfo;
				break;
			}
		}
	}
	return pResult;
}


BOOL CManageUIDlg::LoadSetting()
{
	BOOL bLoad = FALSE;
	
	CString sFileName = GetAppPath();
	sFileName += _T("\\");
	sFileName += LD_MANAGER_SETTING_FILE_NAME;

	memset(&m_stSetting, 0, sizeof(m_stSetting));

	CFile file;
	if (file.Open(sFileName, CFile::modeRead) == TRUE)
	{
		file.Read(&m_stSetting, sizeof(m_stSetting));
		file.Close();
		bLoad = TRUE;
	}

	if (bLoad == TRUE)
	{
		if (m_pEmulInfoDlg != NULL)
			m_pEmulInfoDlg->Setting2UI();

		for (int i = 0; i < m_cboMoneyUnit.GetCount(); i++)
		{
			int nUnit = m_cboMoneyUnit.GetItemData(i);
			if (m_stSetting.nUnit == nUnit)
			{
				m_cboMoneyUnit.SetCurSel(i);
				break;
			}
		}
	}

	return bLoad;
}

BOOL CManageUIDlg::SaveSetting()
{
	BOOL bSave = FALSE;

	CString sFileName = GetAppPath();
	sFileName += _T("\\");
	sFileName += LD_MANAGER_SETTING_FILE_NAME;
	
	if (m_pEmulInfoDlg != NULL)
		m_pEmulInfoDlg->UI2Setting();
	m_stSetting.nUnit = m_cboMoneyUnit.GetItemData(m_cboMoneyUnit.GetCurSel());

	CFile file;
	if (file.Open(sFileName, CFile::modeCreate | CFile::modeWrite) == TRUE)
	{
		file.Write(&m_stSetting, sizeof(m_stSetting));
		file.Close();
		bSave = TRUE;
	}

	return bSave;
}

std::vector<CClientInfo*>* CManageUIDlg::GetClientInfoArray()
{
	return &m_aryClientInfo;
}

std::vector<PCGameData*>* CManageUIDlg::GetPCGameInfoArray()
{
	return &m_aryPCGameInfo;
}

__int64 CManageUIDlg::GetTotalMoney(WCHAR* wszComName, BOOL bRedMoney/*=FALSE*/)
{
	__int64 nSumMoney = 0;

	PCGameData* pGameData = theMainDlg->GetAccountData(wszComName);
	if (pGameData == NULL)
		return nSumMoney;

	for (int idxEmul = 0; idxEmul < MAX_DEVICE_NO_EX; idxEmul++)
	{
		for (int j = 0; j < MAX_ROTATE_COUNT; j++)
		{
			if (pGameData->m_aryAccountData[idxEmul][j].wszAccountName[0])
			{
				for (int nCharIdx = 0; nCharIdx < 6; nCharIdx++)
				{
					if (bRedMoney)
						nSumMoney += pGameData->m_aryAccountData[idxEmul][j].arySlotData[nCharIdx].nRedMoney;
					else
						nSumMoney += pGameData->m_aryAccountData[idxEmul][j].arySlotData[nCharIdx].nMoney;
				}
			}
		}
	}

	return nSumMoney;
}

float CManageUIDlg::GetAverageLevel(WCHAR* wszComName)
{
	float nAvgLevel = 0.0;
	PCGameData* pGameData = theMainDlg->GetAccountData(wszComName);
	if (pGameData == NULL)
		return nAvgLevel;
	int nCount = 0;
	float nLevel = 0.0;
	for (int idxEmul = 0; idxEmul < MAX_DEVICE_NO_EX; idxEmul++)
	{
		for (int j = 0; j < MAX_ROTATE_COUNT; j++)
		{
			if (pGameData->m_aryAccountData[idxEmul][j].wszAccountName[0])
			{
				for (int nCharIdx = 0; nCharIdx < 6; nCharIdx++)
				{
					if (pGameData->m_aryAccountData[idxEmul][j].arySlotData[nCharIdx].nLevel > 0)
					{
						nLevel += pGameData->m_aryAccountData[idxEmul][j].arySlotData[nCharIdx].nLevel;
						nCount++;
					}
				}
			}
		}
	}
	if (nCount > 0)
		nAvgLevel = nLevel / nCount;
	return nAvgLevel;
}

__int64 CManageUIDlg::GetProductionMoney(WCHAR* wszComName, BOOL bRedMoney/*=FALSE*/)
{
	__int64 nSumMoney = 0;

	PCGameData* pGameData = theMainDlg->GetAccountData(wszComName);
	if (pGameData != NULL)
	{
		for (int idxEmul = 0; idxEmul < MAX_DEVICE_NO_EX; idxEmul++)
		{
			for (int j = 0; j < MAX_ROTATE_COUNT; j++)
			{
				if (pGameData->m_aryAccountData[idxEmul][j].wszAccountName[0])
				{
					for (int nCharIdx = 0; nCharIdx < 6; nCharIdx++)
					{
						if (bRedMoney)
						{
							__int64 nPMoney = 0, nPRedMoney = 0;
							nPMoney = pGameData->m_aryAccountData[idxEmul][j].arySlotData[nCharIdx].nRedMoney - pGameData->m_aryAccountData[idxEmul][j].arySlotData[nCharIdx].nStartRedMoney;
							nPRedMoney =pGameData->m_aryAccountData[idxEmul][j].arySlotData[nCharIdx].nMoney - pGameData->m_aryAccountData[idxEmul][j].arySlotData[nCharIdx].nStartMoney;
							if (nPMoney > 0)
								nSumMoney += nPMoney;
							if (nPRedMoney > 0)
								nSumMoney += nPRedMoney;
						}
						else
						{
							__int64 nPMoney = pGameData->m_aryAccountData[idxEmul][j].arySlotData[nCharIdx].nMoney - pGameData->m_aryAccountData[idxEmul][j].arySlotData[nCharIdx].nStartMoney;
							if(nPMoney > 0)
								nSumMoney += nPMoney;
						}
					}
				}
			}
		}
	}

	return nSumMoney;
}

ManagerSetting* CManageUIDlg::GetSetting()
{
	return &m_stSetting;
}

CString CManageUIDlg::GetNumberFormatString(CString strText)
{
	strText.Remove(L',');
	__int64 nMoney = wcstoull(strText.GetBuffer(), NULL, 10);
	return GetNumberFormatString(nMoney);
}

CString CManageUIDlg::GetNumberFormatString(__int64 number)
{
	CString sNumber = _T("");

	if (number <= 0)
		return _T("0");

	int nUnit = m_stSetting.nUnit;
	if (nUnit < 1)
		nUnit = 1;

	if (nUnit == 1)
	{
		CString sTemp = _T("");
		sTemp.Format(_T("%lld"), number);
		int len = sTemp.GetLength();
		for (int i = 0; i < len; i++)
		{
			if (i != 0 && i % 3 == 0)
				sNumber = _T(",") + sNumber;
			sNumber = CString(sTemp[len - i - 1]) + sNumber;
		}
	}
	else
	{
		float fNumber = (float)number / (float)nUnit;
		sNumber.Format(_T("%.2lf"), fNumber);
	}

	return sNumber;
}


HBRUSH CManageUIDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	switch (nCtlColor)
	{
	case CTLCOLOR_STATIC:
	{
		if (pWnd->GetDlgCtrlID() == IDC_STATIC_LINKED_COM_CNT)
		{
			pDC->SetTextColor(RGB(0, 0, 255));
			return (HBRUSH)GetStockObject(NULL_BRUSH);
		}
		return hbr;
	}
	default:
		return hbr;
	}
}

void DeleteDirectory(LPCTSTR lpszPath)
{
	SHFILEOPSTRUCT shfo = { 0 };
	shfo.hwnd = NULL; // Handle to the owner window (can be NULL)
	shfo.wFunc = FO_DELETE; // Operation to perform: delete
	shfo.pFrom = lpszPath; // Path of the folder to delete
	shfo.fFlags = FOF_SILENT | FOF_NOCONFIRMATION | FOF_NOERRORUI; // Flags for silent operation

	// The path must be doubly null-terminated for SHFileOperation
	// A common way to achieve this is to ensure the string ends with two null characters.
	// If lpszPath is a CString, you can append an extra null character.
	// For example: CString strPath = "C:\\MyFolder"; strPath += _T('\0');

	SHFileOperation(&shfo);
}

void CManageUIDlg::DeleteBlockedData()
{
	CString strAppPath = GetAppPath();
	strAppPath.Append(_T("\\Saved"));

	vector<PCGameData*>* aryPCInfo = theMainDlg->GetPCGameInfoArray();

	for (vector<PCGameData*>::iterator itor = aryPCInfo->begin(); itor != aryPCInfo->end(); itor++)
	{
		PCGameData* pGameData = *itor;
		for (int idxEmul = 0; idxEmul < MAX_DEVICE_NO_EX; idxEmul++)
		{
			for (int j = 0; j < MAX_ROTATE_COUNT; j++)
			{
				if (pGameData->m_aryAccountData[idxEmul][j].wszAccountName[0] && pGameData->m_aryAccountData[idxEmul][j].stBlockedTime.dwYear > 0)
				{
					CString strPath;
					strPath.Format(_T("%s\\%s\\%s"), strAppPath.GetBuffer(), pGameData->wszPCName, pGameData->m_aryAccountData[idxEmul][j].wszAccountName);
					strPath += _T('\0');;
					if (_taccess(strPath, 6) != -1)
						DeleteDirectory(strPath);
					memset(&pGameData->m_aryAccountData[idxEmul][j], 0, sizeof(AccountData));
				}
			}
		}
	}
}

void CManageUIDlg::LoadPCData()
{
	m_aryPCGameInfo.clear();
	CString strAppPath = GetAppPath();
	strAppPath.Append(_T("\\Saved"));
	if (_taccess(strAppPath, 6) != -1)
	{
		CFileFind hFileFinder;
		CString strSavePath;
		strSavePath.Format(_T("%s\\*.*"), strAppPath.GetBuffer());
		BOOL bWorking = hFileFinder.FindFile(strSavePath);

		CString strFileName;
		CString strDirName;

		while (bWorking)
		{
			bWorking = hFileFinder.FindNextFile();

			CString strFileName = hFileFinder.GetFileName();
			CString strFilePath = hFileFinder.GetFilePath();

			if (strFileName == _T(".") ||
				strFileName == _T("..")) continue;
			if (hFileFinder.IsDirectory() == FALSE) continue;

			PCGameData* pGameData = AddAccountData(strFileName.GetBuffer());
			if (pGameData)
			{
				CString strAccountPath;
				strAccountPath.Format(_T("%s\\*.*"), strFilePath.GetBuffer());
				CFileFind hAccFinder;
				BOOL bWorking2 = hAccFinder.FindFile(strAccountPath);
				while (bWorking2)
				{
					bWorking2 = hAccFinder.FindNextFile();
					CString strAccFileName = hAccFinder.GetFileName();
					CString strAccFilePath = hAccFinder.GetFilePath();

					if (strAccFileName == _T(".") ||
						strAccFileName == _T("..")) continue;
					FILE* pFileAcc = NULL;
					_wfopen_s(&pFileAcc, strAccFilePath, L"rb");
					if (pFileAcc != NULL)
					{
						int nGameNo = 0;
						int nSubNo = 0;
						WCHAR wszAccount[MEDIUM_STRING_LEN] = { 0, };
						swscanf_s(strAccFileName.GetBuffer(), L"%d_%d_%s", &nGameNo, &nSubNo, wszAccount, MEDIUM_STRING_LEN);
						if (nGameNo <= 0 || nSubNo <= 0)
							continue;
						fread(&pGameData->m_aryAccountData[nGameNo - 1][nSubNo - 1], sizeof(AccountData), 1, pFileAcc);
						fclose(pFileAcc);
					}
				}
			}
		}
	}
}

void CManageUIDlg::SavePCData(WCHAR* wszPCName)
{
	CString strAppPath = GetAppPath();
	strAppPath.Append(_T("\\Saved"));
	if (_taccess(strAppPath, 6) == -1)
		::CreateDirectory(strAppPath, NULL);

	PCGameData* pGameData = GetAccountData(wszPCName);

	if (!pGameData)
		return;

	CString strPCPath;
	strPCPath.Format(_T("%s\\%s"), strAppPath.GetBuffer(), pGameData->wszPCName);
	if (_taccess(strPCPath, 6) == -1)
		::CreateDirectory(strPCPath, NULL);

	for (int idxEmul = 0; idxEmul < MAX_DEVICE_NO_EX; idxEmul++)
	{
		for (int j = 0; j < MAX_ROTATE_COUNT; j++)
		{
			if (pGameData->m_aryAccountData[idxEmul][j].wszAccountName[0])
			{
				CString strName;
				strName.Format(_T("%s\\%d_%d_%s"), strPCPath.GetBuffer(), idxEmul + 1, j + 1, pGameData->m_aryAccountData[idxEmul][j].wszAccountName);

				PAccountData pAccountData = &pGameData->m_aryAccountData[idxEmul][j];
				FILE* pFile = NULL;
				_wfopen_s(&pFile, strName.GetBuffer(), L"wb");
				if (pFile != NULL)
				{
					fwrite(pAccountData, sizeof(AccountData), 1, pFile);
					fclose(pFile);
				}
			}
		}
	}
}

void CManageUIDlg::OnColumnMenuChanged(UINT uMenuID)
{
	m_pEmulInfoDlg->OnColumnMenuChanged(uMenuID);
}
