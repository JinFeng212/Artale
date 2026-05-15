#pragma once
#include "../../common/define.h"

BOOL ChangeFrameRate();
BOOL ChangeOptionRootSetting();

void OpenOptionOne(int nPageIdx);
void CloseOptionOne();
UINT_PTR GetOptionOneCtrl();
void ChangeRootOption(int nType, int nValue);
UINT_PTR GetDamageEffectPopup();
void OpenDamageEffectPopup();
int GetCurDamangeEffect();
void SelectDamageEffect(int nIndex);
void SaveDamageEffect();
BOOL IsOptionRootValid();
BOOL IsQuestSettingValid();
