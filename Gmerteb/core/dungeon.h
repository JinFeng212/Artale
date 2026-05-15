#pragma once
#include "../../common/define.h"

enum E_DungeonTicketType
{
	e_Ticket_None = 0,
	e_Ticket_EliteDungeon = 1,
	e_Ticket_EliteDungeonChaos = 0x10B,
	e_Ticket_FriendFollow = 2,
	e_Ticket_NetPyramid = 3,
	e_Ticket_DailyDungeon = 4,
	e_Ticket_MulungDojo = 5,
	e_Ticket_QuestDungeon = 6,
	e_Ticket_EvolvingSystem = 8,
	e_Ticket_CookingDungeon = 10,
	e_Ticket_MonHunt = 11,
	e_Ticket_MTower = 33,

	e_Ticket_DimensionInvade = 42,

	e_Ticket_EpisodeDungeon_1_1 = 49,
	e_Ticket_EpisodeDungeon_1_2 = 50,
	e_Ticket_EpisodeDungeon_1_3 = 51,
	e_Ticket_EpisodeDungeon_1_4 = 52,
	e_Ticket_EpisodeDungeon_1_5 = 53,
	e_Ticket_EpisodeDungeon_1_6 = 54,
	e_Ticket_EpisodeDungeon_1_7 = 55,

	e_Ticket_GuildLadder = 59,		// CombinedTicket.Flyweight.ETicketType GuildLadder

	e_Ticket_DailyDungeonChaos = 71,

	e_Ticket_EpisodeDungeon_2_1 = 73,
	e_Ticket_EpisodeDungeon_2_2 = 74,
	e_Ticket_EpisodeDungeon_2_3 = 75,
	e_Ticket_EpisodeDungeon_2_4 = 76,
	e_Ticket_EpisodeDungeon_2_5 = 77,
	e_Ticket_EpisodeDungeon_2_6 = 78,
	e_Ticket_EpisodeDungeon_2_7 = 79,

	e_Ticket_MonsterParkDungeon = 235 // public const CombinedTicket.Flyweight.ETicketType MonsterParkDungeon =
};

// CommonDungeonExit_OnUp_m709938588 일반적으로 던전에서 나가는 함수
// DungeonExit_OnWorld_m1948402597 일반적으로 던전에서 나가는 함수

QWORD User_get_ThemaDungeon();
QWORD _ThemaDungeon_get_WaitRoom();
QWORD Field_get_ThemaDungeonPanel();
QWORD ThemaDGPanel_Get_Control();
QWORD Field_get_PartyMatchToolTip();
QWORD GetControl_PartyMatchToolTip();
BOOL IsOpenPartyMatchToolTip();
//int GetPartyToolTipReadyUserCount();
void ClosePartyMatchToolTip();
void ParthMatchToolTipTryStart();

class CDungeon
{
public:
	CDungeon();
	~CDungeon();

public:
	BOOL IsDie();
	DWORD _GetFreeTicketCount(DWORD nTicketType);
	DWORD GetFreeTicketCount();
	DWORD _GetInvenTicketCoiunt(DWORD nTicketType);
	DWORD GetInvenTicketCoiunt();
	DWORD GetTicketCount();
	BOOL IsWaitRoom();
	BOOL IsMasterWaitRoom(BOOL bCheckWaitRoom = FALSE);
	DWORD WaitRoomUserCount();
	void StartDungeonInWaitRoom();
	BOOL IsFailDungeon();

	UINT_PTR GetQuickContentsCtrl();
	BOOL IsOpenQuickContents();
	void OpenQuickContents();
	void CloseQuickContents();
	void StartDungeonInPartyTooltip();
	UINT_PTR GetMultipleUseTicketPopup();
	void CancelMultipleUseTicket();
	BOOL IsMultipleTicketSet();
	void AddMultipleUseTicket();
	void ConfirmMultipleTicketUse();
	void ExitWaitRoom();
	void ExitDungeonEx();
	void OpenContentsDungeon(int nContentsContent);
	static DWORD GetDungeonType();
	UINT_PTR GetPartyMatchCreatePopup();
	void OpenWaitRoomPartyCreatePopup();
	void WaitRoomTryCreateParty();
	void OnWorld();
	UINT_PTR GetCommonDungeonExitPopupField();
protected:
	UINT_PTR GetWaitRoomField();

public:
	E_DungeonTicketType m_nTicketType;
};

extern CDungeon g_Dungeon;