#include "stdafx.h"
#include "option.h"
#include "../../common/globalvariable.h"
#include "../../common/addrpatch.h"
#include <cstring>
#include "general.h"
#include "../func.h"
#include "core.h"

BOOL ChangeFrameRate()
{
	char szLine[MAX_DATA_LINE_LEN] = { 0, };

	TCHAR tszPath[MAX_PATH] = { 0, };
	GetFileCachePath(tszPath);
	wcscat(tszPath, GD_STR_OPTION_ROOT_SETTING_PATH);
	XMsg(L"OptionRootPath:%s", tszPath);

	FILE* fpFile = _wfopen(tszPath, L"rt");

	if (fpFile == NULL)
	{
		return FALSE;
	}

	if (fpFile != NULL)
	{
		while (fgets(szLine, MAX_DATA_LINE_LEN, fpFile))
		{
			XMsg(L"[ChangeFrameRate] Line:%s", szLine);
			if (g_dwChangeFrame30FPS == 1)
			{
				if (strstr(szLine, GD_STR_FRAME_30FPS_SETTING_LINE) != NULL)  // When found standard setting
				{
					fclose(fpFile);
					return FALSE;
				}
			}
			else if (g_dwChangeFrame30FPS == 2)
			{
				if (strstr(szLine, GD_STR_FRAME_60FPS_SETTING_LINE) != NULL)  // When found standard setting
				{
					fclose(fpFile);
					return FALSE;
				}
			}
		}
		fclose(fpFile);
	}
	else
	{
		XMsg(L"[ChangeFrameRate] Second file open failed");
		return FALSE;
	}

	XMsg(L"[OptionRoot] Frame Setting is different, Rewrite sample setting");
	TCHAR szFileNameTmp[MAX_STRING_LEN] = { 0, };
	FILE* fpReadFile = NULL;
	fpReadFile = _wfopen(tszPath, L"rt");
	wsprintf(szFileNameTmp, L"%s_Tmp", tszPath);
	FILE* fpWriteFile = _wfopen(szFileNameTmp, L"wt");

	XMsg(L"[OptionRoot] ===============1===================");
	if (fpWriteFile && fpReadFile)
	{
		int nCount = 0;
		while (fgets(szLine, MAX_DATA_LINE_LEN, fpReadFile))
		{
			//XMsg(L"Line String:%s", szLine);
			if (g_dwChangeFrame30FPS == 1)
			{
				if (strstr(szLine, "Framerate") != NULL)
					strcpy(szLine, "Framerate,0\n");
			}
			else if (g_dwChangeFrame30FPS == 2)
			{
				if (strstr(szLine, "Framerate") != NULL)
					strcpy(szLine, "Framerate,1\n");
			}
			XMsg(L"Changed String:%s", szLine);
			fputs(szLine, fpWriteFile);
		}
	}
	fclose(fpReadFile);
	fclose(fpWriteFile);
	XMsg(L"[OptionRoot] Writing Frame Setting finished");
	CopyFile(szFileNameTmp, tszPath, 0);
	DeleteFile(szFileNameTmp);
	return TRUE;
}

BOOL IsOptionRootValid()
{
	if (g_bChangeOptionRootSetting == FALSE/* && g_dwChangeFrame30FPS == 0*/)
		return TRUE;

	TCHAR tszPath[MAX_PATH] = { 0, };
	GetFileCachePath(tszPath);
	wcscat(tszPath, GD_STR_OPTION_ROOT_SETTING_PATH);

	char szLine[MAX_DATA_LINE_LEN] = { 0, };
	FILE* fpFile = _wfopen(tszPath, L"rt");

	int nValid = 0;
	BOOL bFrameValid = FALSE;
	if (fpFile != NULL)
	{
		while (fgets(szLine, MAX_DATA_LINE_LEN, fpFile))
		{
			if (g_bChangeOptionRootSetting)
			{
				if (strstr(szLine, "MyEffectAlpha,10") != NULL ||
					strstr(szLine, "OtherEffectAlpha,0") != NULL ||
					strstr(szLine, "DamageEffectFont,4") != NULL ||
					strstr(szLine, "MyDamageFontView,1") != NULL)
				{
					nValid++;
				}
			}
		}
		fclose(fpFile);
	}

	if (g_bChangeOptionRootSetting && nValid < 4)
		return FALSE;

	return TRUE;
}

BOOL IsQuestSettingValid()
{
	char szLine[MAX_DATA_LINE_LEN] = { 0, };

	TCHAR tszPath[MAX_PATH] = { 0, };
	GetFileCachePath(tszPath);
	wcscat(tszPath, GD_STR_OPTION_ROOT_SETTING_PATH);

	FILE* fpFile = _wfopen(tszPath, L"rt");

	int nValid = 0;
	if (fpFile != NULL)
	{
		while (fgets(szLine, MAX_DATA_LINE_LEN, fpFile))
		{
			if (strstr(szLine, "Option_QuestDialogAutoPlay,2") != NULL ||
				strstr(szLine, "Option_QuestNextAutoPlay,1") != NULL)
			{
				nValid++;
			}
		}
		fclose(fpFile);
	}

	if (nValid == 2)
		return TRUE;

	return FALSE;
}

BOOL ChangeOptionRootSetting()
{
	char szLine[MAX_DATA_LINE_LEN] = { 0, };

	TCHAR tszPath[MAX_PATH] = { 0, };
	GetFileCachePath(tszPath);
	wcscat(tszPath, GD_STR_OPTION_ROOT_SETTING_PATH);

	FILE* fpFile = _wfopen(tszPath, L"rt");

	if (fpFile != NULL)
	{
		while (fgets(szLine, MAX_DATA_LINE_LEN, fpFile))
		{
			if (strstr(szLine, GD_STR_ITEM_OPTION_ROOT_SYMBOL) != NULL)  //파일에서 표준설정을 찾을 경우
			{
				fclose(fpFile);
				return FALSE;
			}
		}
		fclose(fpFile);
	}
	else
		return FALSE;

	XMsg(L"[OptionRoot] Option Root Setting is different, Rewrite sample setting");
	TCHAR szFileNameTmp[MAX_STRING_LEN] = { 0, };
	FILE* fpReadFile = NULL;
	fpReadFile = _wfopen(tszPath, L"rt");
	wsprintf(szFileNameTmp, L"%s_Tmp", tszPath);
	FILE* fpWriteFile = _wfopen(szFileNameTmp, L"wt");

	XMsg(L"[OptionRoot] ===============1===================");
	if (fpWriteFile && fpReadFile)
	{
		int nCount = 0;
		while (fgets(szLine, MAX_DATA_LINE_LEN, fpReadFile))
		{
			//XMsg(L"Line String:%s", szLine);
			if (strstr(szLine, "MyEffectQuality") != NULL)
				strcpy(szLine, "MyEffectQuality,0\n");
			if (strstr(szLine, "OthersEffectQuality") != NULL)
				strcpy(szLine, "OthersEffectQuality,0\n");
			if (strstr(szLine, "BigDummyQuality") != NULL)
				strcpy(szLine, "BigDummyQuality,0\n");
			if (strstr(szLine, "MyEffectAlpha") != NULL)
				strcpy(szLine, "MyEffectAlpha,10\n");
			if (strstr(szLine, "OtherEffectAlpha") != NULL)
				strcpy(szLine, "OtherEffectAlpha,0\n");
			if (strstr(szLine, "MyDamageFontView") != NULL)
				strcpy(szLine, "MyDamageFontView,0\n");
			if (strstr(szLine, "MySoulEffectView") != NULL)
				strcpy(szLine, "MySoulEffectView,0\n");
			if (strstr(szLine, "EmotionWheelView") != NULL)
				strcpy(szLine, "EmotionWheelView,0\n");
			if (strstr(szLine, "DamageEffectFont") != NULL)
				strcpy(szLine, "DamageEffectFont,4\n");
			if (strstr(szLine, "Framerate") != NULL)
			{
				if (g_dwChangeFrame30FPS == 1)
					strcpy(szLine, "Framerate,0\n");
				else if (g_dwChangeFrame30FPS == 2)
					strcpy(szLine, "Framerate,1\n");
			}
			if (strstr(szLine, "Default_Option_0,") != NULL)
				strcpy(szLine, "Default_Option_0,2\n");
			if (strstr(szLine, "Default_Option_1,") != NULL)
				strcpy(szLine, "Default_Option_1,2\n");
			if (strstr(szLine, "VoiceVolume,") != NULL && szLine[0] == 'V')
				strcpy(szLine, "VoiceVolume,0\n");
			if (strstr(szLine, "AndroidVoiceVolume,") != NULL)
				strcpy(szLine, "AndroidVoiceVolume,0\n");
			if (strstr(szLine, "MegaphoneDisplay,") != NULL)
				strcpy(szLine, "MegaphoneDisplay,2\n");
			if (strstr(szLine, "UseWorldVehicleAlpha,") != NULL)
				strcpy(szLine, "UseWorldVehicleAlpha,0\n");
			if (strstr(szLine, "CameraShakeEffect,") != NULL)
				strcpy(szLine, "CameraShakeEffect,0\n");
			if (strstr(szLine, "MyParticleEffectView,") != NULL)
				strcpy(szLine, "MyParticleEffectView,0\n");
			XMsg(L"Changed String:%s", szLine);
			fputs(szLine, fpWriteFile);
		}
	}
	fclose(fpReadFile);
	fclose(fpWriteFile);
	XMsg(L"[OptionRoot] Writing Setting finished");
	CopyFile(szFileNameTmp, tszPath, 0);
	DeleteFile(szFileNameTmp);
	return TRUE;
}


void OpenOptionOne(int nPageIdx)
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_OPTION_ONE_PAGE), nPageIdx);
}

void CloseOptionOne()
{
	UINT_PTR dwCtrl = GetOptionOneCtrl();
	if (dwCtrl)
	{
		UINT_PTR dwCloseBtn = __QWORD(dwCtrl + OFFSET_OPTIONONE_CLOSE);
		if (dwCloseBtn)
			CUIButtonTouch(dwCloseBtn);
	}
}

UINT_PTR GetOptionOneCtrl()
{
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwOne = __Field(ADDR_FUNC_GET_OPTIONONE_FIELD);
	if (dwOne)
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_OPTIONONE_CTRL), dwOne);

	return dwCtrl;
}

void ChangeRootOption(int nType, int nValue)
{
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_CHANGE_OPTION_CONTENTS), nType, nValue);
}

UINT_PTR GetDamageEffectPopup()
{
	UINT_PTR dwCtrl = 0;
	UINT_PTR dwPopup = __Field(ADDR_FUNC_GET_DAMAGE_EFFECT_POPUP);
	if (dwPopup)
		dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_DAMAGE_EFFECT_CTRL), dwPopup);

	return dwCtrl;
}

void OpenDamageEffectPopup()
{
	CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_DAMANGE_EFFECT_POPUP), 0, 0);
}

int GetCurDamangeEffect()
{
	int nIdx = -1;
	UINT_PTR dwCtrl = GetDamageEffectPopup();
	if (dwCtrl)
		nIdx = __DWORD(dwCtrl + OFFSET_BUTTON_EFFECTS + 8);

	return nIdx;
}

void SelectDamageEffect(int nIndex)
{
	UINT_PTR dwCtrl = GetDamageEffectPopup();
	if (dwCtrl)
	{
		UINT_PTR dwList = __QWORD(dwCtrl + OFFSET_BUTTON_EFFECTS);
		if (dwList)
		{
			UINT_PTR* aryBtnList = (UINT_PTR*)(dwList + 0x20);
			if (aryBtnList && aryBtnList[nIndex])
			{
				CUIButtonTouch(aryBtnList[nIndex]);
			}
		}
	}
}

void SaveDamageEffect()
{
	UINT_PTR dwCtrl = GetDamageEffectPopup();
	if (dwCtrl)
	{
		UINT_PTR dwOKBtn = __QWORD(dwCtrl + OFFSET_BUTTON_EFFECTS - 8);
		if (dwOKBtn)
			CUIButtonTouch(dwOKBtn);
	}
}
