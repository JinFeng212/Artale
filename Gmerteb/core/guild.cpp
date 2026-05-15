#include "stdafx.h"
#include "guild.h"
#include "../../common/addrpatch.h"
#include "core.h"
#include "gstring.h"
#include "general.h"
#include "Skill.h"

CGameGuild g_Guild;

CGameGuild::CGameGuild()
{
}

CGameGuild::~CGameGuild()
{
}

BOOL CGameGuild::OpenGuildInfoPopup()
{
	UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MENU_GET_SLOT_BUTTON), OFFSET_MENU_GUILD);
	if (dwCtrl && __BYTE(dwCtrl + OFFSET_BUTTON_ACTIVE))
	{
		CUIButtonTouch(dwCtrl);
		return TRUE;
	}

	return FALSE;
}

UINT_PTR CGameGuild::GetGuildAgitInfo(int nAgitIdx)
{
	UINT_PTR qwItem = 0;
	UINT_PTR qwPopup = g_Guild.GetGuildInformationCtrl();
	if (qwPopup)
	{
		UINT_PTR qwNewAgit = __QWORD(qwPopup + OFFSET_AGIT_CONTENT);	// public GuildInformationPopup_V2.RenewalAgit AgitContentInfo;
		if (qwNewAgit)
		{
			UINT_PTR qwList = __QWORD(qwNewAgit + 0x18);
			if (qwList)
			{
				qwItem = GameArray_GetItem(qwList, nAgitIdx);
			}
		}
	}

	return qwItem;
}

BOOL CGameGuild::IsRedDotVisible(int nAgitIdx)
{
	UINT_PTR qwItem = GetGuildAgitInfo(nAgitIdx);
	if (qwItem)
	{
		UINT_PTR qwRedDot = __QWORD(qwItem + 0x18); // public class GuildInformationPopup_V2.AgitNPC -> public GameObject RedDot;
		if (qwRedDot && GetGameObjectActiveInHierarchy(qwRedDot))
			return TRUE;
	}

	return FALSE;
}

BOOL CGameGuild::OpenContentPopup(int nAgitIdx)
{
	UINT_PTR qwItem = GetGuildAgitInfo(nAgitIdx);
	if (qwItem)
	{
		UINT_PTR qwBtn = __QWORD(qwItem + 0x28);
		if (qwBtn)
		{
			CUIButtonTouch(qwBtn);
			return TRUE;
		}
	}

	return FALSE;
}

BOOL CGameGuild::DoCampFire()
{
	UINT_PTR qwIControl = 0;
	if (IsNowTopWidget(L"GuildCampFirePopup(Clone)", L"btn_exit", FALSE, NULL, &qwIControl) == TRUE)
	{
		UINT_PTR qwCampBtn = __QWORD(qwIControl + OFFSET_CAMPFIRE_BTN);
		if (CUIButton_Is_Active(qwCampBtn))
		{
			CUIButtonTouch(qwCampBtn);
			return TRUE;
		}
	}

	return FALSE;
}

BOOL CGameGuild::StartCampFire()
{
	UINT_PTR qwIControl = 0;
	if (IsNowTopWidget(L"GuildCampFirePopup(Clone)", L"btn_exit", FALSE, NULL, &qwIControl) == TRUE)
	{
		UINT_PTR qwCampBtn = __QWORD(qwIControl + OFFSET_CAMPFIRE_START);
		if (CUIButton_Is_Active(qwCampBtn))
		{
			CUIButtonTouch(qwCampBtn);
			return TRUE;
		}
	}

	return FALSE;
}

BOOL CGameGuild::CloseCampFirePopup()
{
	UINT_PTR qwBackBtn = 0;
	if (IsNowTopWidget(L"GuildCampFirePopup(Clone)", L"btn_exit", FALSE, &qwBackBtn) == TRUE)
	{
		if (qwBackBtn)
			CUIButtonTouch(qwBackBtn);
	}

	return FALSE;
}

BOOL CGameGuild::ConfirmGuildSubPopup()
{
	UINT_PTR qwIControl = 0;
	if (IsNowTopWidget(L"GuildSubPopup(Clone)", L"CancelButton", FALSE, NULL, &qwIControl) == TRUE)
	{
		UINT_PTR qwTreePoup = __QWORD(qwIControl + OFFSET_MAPLETREE_POPUP);
		if (qwTreePoup && GetGameCtrlActiveHierarchy(qwTreePoup))
		{
			if (g_Skill.IsUsedBuffGuild(L"Guild_MapleTree_Buff_01") == FALSE)
			{
				UINT_PTR qwBtn = __QWORD(qwTreePoup + 0x28); // public CUIButton ConfirmButotn; -> public class MapleTreeBuffPopup : MonoBehaviour
				if (qwBtn && CUIButton_Is_Active(qwBtn))
				{
					CUIButtonTouch(qwBtn);
					return TRUE;
				}
			}
			else
			{
				UINT_PTR qwBtn = __QWORD(qwTreePoup + 0x20); // public CUIButton CancleButton;; -> public class MapleTreeBuffPopup : MonoBehaviour
				if (qwBtn && CUIButton_Is_Active(qwBtn))
				{
					CUIButtonTouch(qwBtn);
					return TRUE;
				}
			}
		}
	}

	if (IsNowTopWidget(L"GuildSubPopup(Clone)", L"CloseButton", FALSE, NULL, &qwIControl) == TRUE)
	{
		UINT_PTR qwSalaryPoup = __QWORD(qwIControl + OFFSET_SALARY_POPUP);
		if (qwSalaryPoup && GetGameCtrlActiveHierarchy(qwSalaryPoup))
		{
			UINT_PTR qwBtn = __QWORD(qwSalaryPoup + 0x28); // public CUIButton ConfirmButotn; -> public class SalaryPopup : MonoBehaviour
			if (qwBtn && CUIButton_Is_Active(qwBtn))
			{
				CUIButtonTouch(qwBtn);
				return TRUE;
			}
		}
	}

	return FALSE;
}

BOOL CGameGuild::CloseGuildSubPopup()
{
	UINT_PTR qwBtn = 0;
	if (IsNowTopWidget(L"GuildSubPopup(Clone)", L"CancelButton", FALSE, &qwBtn) == TRUE)
	{
		if (qwBtn)
			CUIButtonTouch(qwBtn);
	}
	if (IsNowTopWidget(L"GuildSubPopup(Clone)", L"CloseButton", FALSE, &qwBtn) == TRUE)
	{
		if (qwBtn)
			CUIButtonTouch(qwBtn);
	}
	return FALSE;
}

UINT_PTR CGameGuild::GetGuildInformationCtrl()
{
	UINT_PTR qwCtrl = 0;
	UINT_PTR qwInfo = __Field(ADDR_FUNC_GET_GUILD_INFORMATION);
	if (qwInfo)
	{
		qwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GUILDINFO_POPUP_GET_CTRL), qwInfo);
	}

	return qwCtrl;
}