#pragma once

typedef struct _stExtraRegInfo
{
	DWORD bUnprintSameCaller;

	DWORD bReadValueWhenHooked;
	DWORD dwReadRegIdxWhenHooked;
	DWORD dwSignWhenHooked;
	DWORD dwOffsetValueToReadWhenHooked;

	DWORD bWriteValueWhenHooked;
	DWORD dwWriteUnitWhenHooked;
	DWORD64 qwHexValueToWriteWhenHooked;
	DWORD bWriteToOffset;

}STExtraRegInfo, * PSTExtraRegInfo;

typedef		void(*pfnBPListener)(CONTEXT* pContext, PSTExtraRegInfo pstExtraRegisterInfo);

#define MAX_CALLER_COUNT	1000

struct	BP_INFO
{
	DWORD64 dwBPAddr;
	DWORD64 dwNextBPAddr;
	pfnBPListener pfnPrevListener;
	pfnBPListener pfnNextListener;
	BYTE byOrgByteVal;
	BYTE byOrgNextByteVal;
	WORD wReserve;
	int	 nDelta;

	STExtraRegInfo stExtraRegisterInfo;
};

extern CONTEXT			*g_pContext;



class CBpManager
{
public:
	CBpManager(void);
	~CBpManager(void);
	BOOL	StartBPHooking();
	void	StopBPHooking();
	void	RegisterHookFunctions();
	static void	OnHookedFuncCalled(CONTEXT *pContext, PSTExtraRegInfo pstExtraRegisterInfo);
	BOOL	AddBreakPoint(DWORD64 dwAddr, int dwDelta, PSTExtraRegInfo pstExtraRegisterInfo, pfnBPListener pPrevListener, pfnBPListener pNextListenrt = NULL);
	BOOL	RemoveBreakPoint(DWORD64 dwAddr );
	BOOL	RemoveAllBreakPoint();
	void	PrintCurrentBpList();

	static	BOOL	SetInt3(DWORD64 dwAddr, BYTE* pOrgVal);
	static	BOOL	UnSetInt3(DWORD64 dwAddr, BYTE* pOrgVal );
	

public:
	BP_INFO	m_aryBPList[100];
	int		m_nBPCount;
};
CBpManager* GetBpManager();

extern DWORD64 g_aryCallerList[MAX_CALLER_COUNT];
extern int		g_nCallerCount;