#pragma once
#include "../../common/define.h"

class CVioletta
{
public:
	CVioletta();
	~CVioletta();

public:
	BOOL OnProc();
	BOOL IsViolettaActive();
	BOOL IsAnswerActivated();
	int GetPhaseIndex();
	void AnswerVieletta();
	UINT_PTR GetViolettaTPlay();

private:
	UINT_PTR GetViolettaManager();
	UINT_PTR GetViolettaPopup();
	UINT_PTR GetViolettaPopupControl();
	UINT_PTR GetViolettaMainPopup();
	UINT_PTR GetViolettaNotifyPopup();
	UINT_PTR GetViolettaSuccessPopup();
	UINT_PTR GetViolettaFailPopup();
	BOOL IsViolettaSuccess();
	void CloseViolettaSuccess();
	BOOL IsViolettaFail();
	void CloseViolettaFail();
};

extern CVioletta g_Violetta;

