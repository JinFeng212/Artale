#pragma once
#include "../../common/define.h"

class CGameGuild
{
public:
	CGameGuild();
	~CGameGuild();

	BOOL OpenGuildInfoPopup();

	UINT_PTR GetGuildAgitInfo(int nAgitIdx);

	BOOL IsRedDotVisible(int nAgitIdx);

	BOOL OpenContentPopup(int nAgitIdx);

	BOOL DoCampFire();

	BOOL StartCampFire();

	BOOL CloseCampFirePopup();

	BOOL ConfirmGuildSubPopup();

	BOOL CloseGuildSubPopup();
	UINT_PTR GetGuildInformationCtrl();
public:
};

extern CGameGuild g_Guild;