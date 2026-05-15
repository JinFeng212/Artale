#include "stdafx.h"
#include "general.h"
#include "../../common/define.h"
#include "../../common/addrpatch.h"
#include "../proc/SettingInfo.h"
#include "Character.h"
#include "core.h"
#include "dungeon.h"

CDungeon g_Dungeon;

UINT_PTR User_get_ThemaDungeon()
{
	UINT_PTR dwThemaDG = 0;
	UINT_PTR dwEntityUser = GetEntityUserInfo();
	if (dwEntityUser)
	{
		dwThemaDG = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_THEMA_DG), dwEntityUser);
	}
	return dwThemaDG;
}

UINT_PTR _ThemaDungeon_get_WaitRoom()
{
	UINT_PTR dwWaitRoom = 0;
	UINT_PTR dwThemaDG = User_get_ThemaDungeon();
	if (dwThemaDG)
		dwWaitRoom = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_THEMA_GET_WAITROOM), dwThemaDG);
	return dwWaitRoom;
}

UINT_PTR Field_get_ThemaDungeonPanel()
{
	return __Field(ADDR_FUNC_GET_THEMA_DUNGEON_PANEL);
}

UINT_PTR ThemaDGPanel_Get_Control()
{
	UINT_PTR dwThemaDGCtrl = 0;
	UINT_PTR dwThemaDGPanel = Field_get_ThemaDungeonPanel();
	if (dwThemaDGPanel)
		dwThemaDGCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_THEMA_GET_CONTROL), dwThemaDGPanel);
	return dwThemaDGCtrl;
}

CDungeon::CDungeon()
{
	m_nTicketType = e_Ticket_None;
}

CDungeon::~CDungeon()
{

}

BOOL CDungeon::IsDie()
{
	BOOL bDead = FALSE;
	UINT_PTR dwGetPC = GetPlayerAgent();
	if (dwGetPC)
	{
		UINT_PTR dwActionNew = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_AGENT_GET_ACTION_NEW), dwGetPC); // Agent_get_ActionNew_m1506088980
		if (dwActionNew)
		{
			bDead = (BOOL)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_IS_DEAD), dwActionNew) & 0xFF; // Action_get_IsDead_m90833404
		}
	}
	return bDead;
}

DWORD CDungeon::_GetFreeTicketCount(DWORD nTicketType)
{
	// CombinedTicket_GetFreeTicketCount_m636918152
	;
	if (g_SettingInfo.GetAdditional()->bEliteEnterChaos && g_Character.GetCharacStarForce() >= 175)
	{
		if (nTicketType == e_Ticket_EliteDungeon)
			nTicketType = e_Ticket_EliteDungeonChaos;
	}
	return (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_FREE_TICKET_COUNT), nTicketType);
}

DWORD CDungeon::GetFreeTicketCount()
{
	return _GetFreeTicketCount(m_nTicketType);
}

DWORD CDungeon::_GetInvenTicketCoiunt(DWORD nTicketType)
{
	// CombinedTicket_GetFreeTicketCount_m636918152
	if (g_SettingInfo.GetAdditional()->bEliteEnterChaos && g_Character.GetCharacStarForce() >= 175)
	{
		if (nTicketType == e_Ticket_EliteDungeon)
			nTicketType = e_Ticket_EliteDungeonChaos;
	}
	return (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_INVEN_TICKET_COUNT), nTicketType);
}

DWORD CDungeon::GetInvenTicketCoiunt()
{
	// CombinedTicket_GetInvenTicketCount_m990554839
	return _GetInvenTicketCoiunt(m_nTicketType);
}

DWORD CDungeon::GetTicketCount()
{
	DWORD dwFreeCount = GetFreeTicketCount();
	DWORD dwInvenCount = GetInvenTicketCoiunt();

	return (dwFreeCount + dwInvenCount);
}

BOOL CDungeon::IsWaitRoom()
{
	BOOL bWaitRoom = FALSE;
	UINT_PTR dwField = GetWaitRoomField();
	if (dwField != 0)
		bWaitRoom = TRUE;

	return bWaitRoom;
}

BOOL CDungeon::IsMasterWaitRoom(BOOL bCheckWaitRoom/* = FALSE*/)
{
	BOOL bIsMaster = FALSE;
	if (bCheckWaitRoom == FALSE)
	{
		bIsMaster = g_Character.IsDungeonPartyLeader();
	}
	else
	{
		UINT_PTR dwWaitRoomField = GetWaitRoomField();
		if (dwWaitRoomField)
			bIsMaster = (BOOL)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WAITROOM_GET_IS_MASTER), dwWaitRoomField);
	}
	return bIsMaster;
}

DWORD CDungeon::WaitRoomUserCount()
{
	UINT_PTR dwWaitRoom = GetWaitRoomField();
	int nUserCount = 0;
	if (dwWaitRoom)
		nUserCount = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WAITROOM_GET_USER_COUNT), dwWaitRoom);
	return nUserCount;
}

void CDungeon::StartDungeonInWaitRoom()
{
	// QA_Start_Send_m1282200630
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_START_DUNGEON));
}

BOOL CDungeon::IsFailDungeon()
{
	BOOL bFail = FALSE;

	UINT_PTR dwExitField = GetCommonDungeonExitPopupField();
	if (dwExitField != 0)
		bFail = TRUE;

	return bFail;
}

UINT_PTR CDungeon::GetQuickContentsCtrl()
{
	UINT_PTR dwQuickCtrl = 0;
	UINT_PTR dwContentsField = __Field(ADDR_FUNC_FIELD_GET_QUICK_CONTENTS_POPUP);
	if (dwContentsField != 0)
		dwQuickCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_QUICK_CONTENTS_CTRL), dwContentsField);

	return dwQuickCtrl;
}

BOOL CDungeon::IsOpenQuickContents()
{
	BOOL bOpen = FALSE;

	UINT_PTR dwCtrl = GetQuickContentsCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwCloseBtn = __QWORD(dwCtrl + OFFSET_QUICKCON_CLOSE);
		if (dwCloseBtn)
			bOpen = GetGameCtrlActiveHierarchy(dwCloseBtn);
	}

	return bOpen;
}

void CDungeon::OpenQuickContents()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_QUICK_CONTENTS_POPUP_ON_UP));
}

void CDungeon::CloseQuickContents()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_QUICK_CONTENTS_POPUP_CLOSE));
}

UINT_PTR Field_get_PartyMatchToolTip()
{
	return __Field(ADDR_FUNC_FIELD_GET_PARTYMATCH_TOOLTIP);
}

UINT_PTR GetControl_PartyMatchToolTip()
{
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwMatchTool = Field_get_PartyMatchToolTip();
	if (dwMatchTool)
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_PARTYMATCH_CTRL), dwMatchTool);
	return dwCtrl;
}

BOOL IsOpenPartyMatchToolTip()
{
	if (GetControl_PartyMatchToolTip() != 0)
		return TRUE;
	return FALSE;
}

void ClosePartyMatchToolTip()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_PARTYMATCH_TOOLTIP));
}

void ParthMatchToolTipTryStart()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_QA_WAITROOMENTER_SEND));
}

UINT_PTR CDungeon::GetWaitRoomField()
{
	return GetFieldMemberInstance(Ida2Real_MemoryAddr(ADDR_FUNC_FIELD_GET_WAITROOM));
}

UINT_PTR CDungeon::GetCommonDungeonExitPopupField()
{
	return __Field(ADDR_FUNC_FIELD_GET_COMMONDUNGEON_EXIT_POPUP);
}

void CDungeon::StartDungeonInPartyTooltip()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_PARTYMATCH_QUICK_START));
}

UINT_PTR CDungeon::GetMultipleUseTicketPopup()
{
	return GetFieldMemberInstance(Ida2Real_MemoryAddr(ADDR_FUNC_GET_MULTIPLE_USE_TICKET_POPUP));
}

void CDungeon::CancelMultipleUseTicket()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MULTIPLE_TICKET_POPUP_CANCEL));
}

BOOL CDungeon::IsMultipleTicketSet()
{
	UINT_PTR dwPopup = GetMultipleUseTicketPopup();
	if (dwPopup)
	{
		UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MULTIPLE_USE_TICKET_CTRL), dwPopup);
		if (dwCtrl)
		{
			// public class MultipleUseTicketPopup : IControl
			int nAvailableTicket = __DWORD(dwCtrl + OFFSET_MULTI_TICKET_AVAILABLE);		
			int nTicketLimit = __DWORD(dwCtrl + OFFSET_MULTI_TICKET_LIMIT);			
			int nMultipleCount = __DWORD(dwCtrl + OFFSET_MULTI_TICKET_COUNT);
			XMsg(L"DungeonTicket MultiInfo: AvailableTicket:%d, TicketLimit:%d, MultipleCount:%d", nAvailableTicket, nTicketLimit, nMultipleCount);
			if (nAvailableTicket < nTicketLimit)
				nTicketLimit = nAvailableTicket;
			if (nMultipleCount == nTicketLimit)
				return TRUE;
		}
	}

	return FALSE;
}

void CDungeon::AddMultipleUseTicket()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MULTIPLE_TICKET_POPUP_ADD));
}

void CDungeon::ConfirmMultipleTicketUse()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_MULTIPLE_TICKET_POPUP_COMFIRM));
}

void CDungeon::ExitWaitRoom()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EXIT_WAIT_ROOM), 0);
}

void CDungeon::ExitDungeonEx()
{
	UINT_PTR dwLogger = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_IL2CPP_VM_OBJECT_NEW), __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_THEMADUNGEON_LOGGER_TYPEINFO)));
	if(dwLogger)
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_DUNGEON_RETURN_POSITION_SEND), dwLogger, 0);
}

void CDungeon::OpenContentsDungeon(int nContentsContent)
{
	UINT_PTR dwCtrl = g_Dungeon.GetQuickContentsCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwDGItem = CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_MTOWER_FIND_DUNGEON_SLOT), dwCtrl, nContentsContent);
		if (dwDGItem)
		{
			UINT_PTR aryBuff[8] = { 0, };
			aryBuff[2] = dwDGItem;
			CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CONTENTS_OPEN_DUNGEON_UP), (UINT_PTR)aryBuff);
		}
	}
}

DWORD CDungeon::GetDungeonType()
{
	DWORD dwType = 0;
	UINT_PTR dwMainInterface = MainInterface_get_Control();
	if (dwMainInterface)
	{
		UINT_PTR dwDungeonPanel = __QWORD(dwMainInterface + OFFSET_DUNGEON_PANEL);
		if (dwDungeonPanel)
			dwType = __DWORD(dwDungeonPanel + OFFSET_DUNGEON_TYPE);	
	}

	return dwType;
}

UINT_PTR CDungeon::GetPartyMatchCreatePopup()
{
	return __Field(ADDR_FUNC_GET_PARTY_MATCH_CREATE_POPUP);
}

void CDungeon::OpenWaitRoomPartyCreatePopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_PARTY_CREATE_POPUP));
}

void CDungeon::WaitRoomTryCreateParty()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_WAITROOM_TRY_CREATE_PARTY));
}

void CDungeon::OnWorld()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_MAININTERFACESET_DUNGENEXIT_OBJECT));
	UINT_PTR dwObject = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_MAININTERFACESET_DUNGENEXIT_OBJECT));
	if (dwObject)
	{
		UINT_PTR dwInstance = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_IL2CPP_VM_OBJECT_NEW), dwObject);
		if (dwInstance)
			CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_DUNGEONEXIT_ONWORLD), dwInstance, 0, 0);
	}
}