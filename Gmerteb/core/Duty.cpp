#include "stdafx.h"
#include "Duty.h"
#include "general.h"
#include "GameMap.h"
#include "Character.h"
#include "core.h"
#include "reward.h"

CDuty g_Duty;

CDuty::CDuty()
{
	m_dwDailyDutyCount = 0;
	memset(m_aryDailyDutyInfo, 0, sizeof(m_aryDailyDutyInfo));
	m_dwDailyContentCount = 0;
	memset(m_aryDailyContentInfo, 0, sizeof(m_aryDailyContentInfo));
	m_dwWeeklyDutyCount = 0;
	memset(m_aryWeeklyDutyInfo, 0, sizeof(m_aryWeeklyDutyInfo));
	m_dwWeeklyActiveMissionCount = 0;
	memset(m_aryWeeklyActiveMissionInfo, 0, sizeof(m_aryWeeklyActiveMissionInfo));
	m_dwArchieveDutyCount = 0;
	memset(m_aryArchieveDutyInfo, 0, sizeof(m_aryArchieveDutyInfo));
	m_dwDailyHuntCount = 0;
	memset(m_aryDailyHuntInfo, 0, sizeof(m_aryDailyHuntInfo));
	m_dwEventDutyCount = 0;
	memset(m_aryEventDutyInfo, 0, sizeof(m_aryEventDutyInfo));
	m_dwFootStepDutyCount = 0;
	memset(m_aryFootStepDutyInfo, 0, sizeof(m_aryFootStepDutyInfo));
	m_dwBoostDutyCount = 0;
	memset(m_aryBoostDutyInfo, 0, sizeof(m_aryBoostDutyInfo));

	m_dwCurDailyHuntIndex = 0;
	m_dwCurDailyHuntId = 0;
}

CDuty::~CDuty()
{
}

UINT_PTR CDuty::GetUserDuty()
{
	UINT_PTR dwDuty = 0;
	UINT_PTR dwProperty = GetEntityUserProperty();

	if (dwProperty != 0)
	{
		dwDuty = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DUTY_PROPERTY_GET_DUTY), dwProperty);
	}

	return dwDuty;
}

void CDuty::RefreshDutyInfo(BOOL bPrint)
{
	RefreshDailyDuty(bPrint);
	RefreshDailyContent(bPrint);
	RefreshWeeklyContent(bPrint);
	RefreshActiveWeeklyMission(bPrint);
	RefreshIceAndBurnMissionDuty(bPrint);
	RefreshArchieveDuty(bPrint);
	//XMsg(L"[RefreshDutyInfo] RefreshDailyHunt");
	RefreshDailyHunt(bPrint);
	//XMsg(L"[RefreshDutyInfo] RefreshEventDuty");
	RefreshEventDuty(bPrint);
	//XMsg(L"[RefreshDutyInfo] RefreshBoostDuty");
	RefreshBoostDuty(bPrint);
	//XMsg(L"[RefreshDutyInfo] Finished");
}

void CDuty::GetDutyItemInfo(UINT_PTR dwPtr, UINT_PTR& dwFlyweight, DWORD& dwTarget, DWORD& dwProcess, WCHAR* szType)
{
	// public static void UpateTask(Duty.Task task, CombinedDutyListItem dutyItem, ref int alarmCount) { }
	if (dwPtr != 0)
	{
		dwFlyweight = __QWORD(dwPtr + 0x18); // private Task.BinaryFlyweight <TaskFlyweight>k__BackingField;
		if (dwFlyweight != 0)
		{
			UINT_PTR dwTemp1 = __QWORD(dwFlyweight + OFFSET_DUTY_FLYWEIGHT);
			if (dwTemp1 != 0)
			{
				dwTarget = __DWORD(dwTemp1 + OFFSET_DUTY_FLYWEIGHT_TARGET);

				UINT_PTR dwSort = __QWORD(dwTemp1 + OFFSET_DUTY_FLYWEIGHT_TYPE);
				if (dwSort != 0)
				{
					GString strType;
					strType.SetBuffer(dwSort);
					strType.GetString(szType);
				}
			}
		}
		dwProcess = __DWORD(dwPtr + OFFSET_DUTY_PROGRESS);
	}
}

BOOL CDuty::CheckEventReward()
{
	return (BOOL)(CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_EVENT_DUTY_CHECK_REWARD)) & 0xFF);
}

int CDuty::GetRecvableEventRewardCnt()
{
	int nRecvable = 0;
	for (int i = 0; i < m_dwEventDutyCount; i++)
	{
		PDutyInfo pDutyInfo = &m_aryEventDutyInfo[i];
		if (pDutyInfo && pDutyInfo->dwProcess >= pDutyInfo->dwTarget && pDutyInfo->bEventReceived == FALSE)
			nRecvable++;
	}
	return nRecvable;
}

void CDuty::RefreshEventDuty(BOOL bPrint)
{
	// Namespace: NGameProcess.NField.NFunction.NCombinedDuty.NBase.NEvent
	// public static class EventSerial
	// public static void SendRewardAll();
	
	// Pending...
	m_dwEventDutyCount = 0;
	memset(m_aryEventDutyInfo, 0, sizeof(m_aryEventDutyInfo));

	if (g_Character.GetCurJob() != e_JobType_Lel)
		return;

	UINT_PTR dwMainInterface = __Field(ADDR_FIELD_GET_MAININTERFACE);
	if (dwMainInterface)
	{
		UINT_PTR qwEventDutyTree = __QWORD(dwMainInterface + OFFSET_EVENT_DUTY);
		if (qwEventDutyTree)
		{
			int nCount = Dictionary_Get_Count(qwEventDutyTree);
			if (nCount > 0)
			{
				for (int i = 0; i < nCount; i++)
				{
					UINT_PTR qwEventDuty = Dictionary_Get_Item(qwEventDutyTree, i);
					if (qwEventDuty)
					{
						int nIndex = __DWORD(qwEventDuty + 0x10);
						int nCount = __DWORD(qwEventDuty + 0x20);
						UINT_PTR qwFlyweight = __QWORD(qwEventDuty + 0x18);
						int nTargetCount = 0;
						BOOL bReceived = (BOOL)(__DWORD(qwEventDuty + 0x24) & 0xFF);

						WCHAR wszDesc[MEDIUM_STRING_LEN] = { 0, };
						if (qwFlyweight)
						{
							nTargetCount = __DWORD(qwFlyweight + 0x40);

							UINT_PTR qwDesc = __QWORD(qwFlyweight + 0x88);
							if (qwDesc)
							{
								GString strDesc(qwDesc);
								if (strDesc.GetLength() > 0)
								{
									wcscpy(wszDesc, strDesc.GetString());
								}
								int nValue;
								if (swscanf(wszDesc, L"2.350_ItemBurning_Weapon_%d", &nValue) == 1 || swscanf(wszDesc, L"2.350_ItemBurning_Armor_%d", &nValue) == 1)
								{
									if (nValue >= 1 && nValue <= 10)
									{
										m_aryEventDutyInfo[m_dwEventDutyCount].dwId = nIndex;
										m_aryEventDutyInfo[m_dwEventDutyCount].dwProcess = nCount;
										m_aryEventDutyInfo[m_dwEventDutyCount].dwTarget = nTargetCount;
										m_aryEventDutyInfo[m_dwEventDutyCount].dwPtr = qwEventDuty;
										m_aryEventDutyInfo[m_dwEventDutyCount].bEventReceived = bReceived;
										m_aryEventDutyInfo[m_dwEventDutyCount].dwFlyweight = qwFlyweight;
										wcscpy(m_aryEventDutyInfo[m_dwEventDutyCount].szType, wszDesc);
										m_dwEventDutyCount++;
										if(bPrint)
											XMsg(L"(%d)-> Index:%d, Count:%d/%d, Flyweight:%llX, Received:%d, Title:%s", m_dwEventDutyCount, nIndex, nCount, nTargetCount, qwFlyweight, bReceived, wszDesc);
									}
								}
							}
						}
					}
				}
			}
		}
	}
#if 0
	UINT_PTR dwAccount = GetEntityAccount();
	if (dwAccount)
	{
		UINT_PTR dwEventDuty = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_ACCOUNT_GET_EVENTDUTY), dwAccount);	// Account_get_EventDuty_m1332346840
		if (dwEventDuty)
		{
			UINT_PTR dwTaskTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EVENTDUTY_GET_TASKTREE), dwEventDuty);	// EventDuty_get_TaskTree_m3547293087
			if (dwTaskTree)
			{
				int nCount = Dictionary_Get_Count(dwTaskTree);
				for (int i = 0; i < nCount; i++)
				{
					QWORD dwValue = Dictionary_Get_Item(dwTaskTree, i);
					if (dwValue)
					{
						UINT_PTR dwFlyWeight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_TASK_GET_FLYWEIGHT_NONAME), dwValue);	// Task_get_Flyweight_m3894534187
						UINT_PTR dwReceived = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_TASK_GET_RECEIVED_NONAME), dwValue);	// Task_get_Received_m1499015835
						UINT_PTR dwProcess = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_TASK_GET_COUNT_NONAME), dwValue); // Task_get_Count_m2619136820
						if (dwFlyWeight && dwReceived == 0)
						{
							DWORD dwType = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EVENT_DUTY_GET_TYPE), dwFlyWeight);	// EventDuty_get_Type_m2186123279
							if (dwType == 17)
							{
								PDutyInfo pDutyInfo = &m_aryEventDutyInfo[m_dwEventDutyCount];
								DWORD dwIndex = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EVENT_DUTY_GET_INDEX), dwFlyWeight);	// EventDuty_get_Index_m1894487088
								pDutyInfo->dwProcess = (DWORD)dwProcess;
								pDutyInfo->dwTarget = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EVENT_DUTY_GET_TARGET_COUNT), dwFlyWeight);	// EventDuty_get_TargetCount_m36740030
								pDutyInfo->dwId = dwIndex;
								m_dwEventDutyCount++;
								if (bPrint)
									XMsg(L"[%d]Type:%d, dwIndex:%d, dwState:%d/%d", m_dwEventDutyCount, dwType, dwIndex, pDutyInfo->dwProcess, pDutyInfo->dwTarget);
								if (m_dwEventDutyCount >= MAX_DUTY_COUNT)
									break;
							}
						}
					}
				}
			}
		}
	}
#endif

}

void CDuty::RefreshActiveWeeklyMission(BOOL bPrint)
{
	m_dwWeeklyActiveMissionCount = 0;
	memset(m_aryWeeklyActiveMissionInfo, 0, sizeof(m_aryWeeklyActiveMissionInfo));

	UINT_PTR dwDuty = GetUserDuty();

	if (dwDuty != 0)
	{
		UINT_PTR dwWeeklyTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DUTY_WEEKLY_ACTIVE_MISSION_TREE), dwDuty);
		
		if (dwWeeklyTree)
		{
			int nCount = Dictionary_Get_Count(dwWeeklyTree);
			for (int i = 0; i < nCount; i++)
			{
				DutyInfo* pDutyInfo = &m_aryWeeklyActiveMissionInfo[i];
				pDutyInfo->dwPtr = Dictionary_Get_Item(dwWeeklyTree, i);
				pDutyInfo->dwId = Duty_Dictionary_Get_DutyID(dwWeeklyTree, i);
				if(pDutyInfo->dwPtr == 0 || pDutyInfo->dwId == 0)
					continue;
				GetDutyItemInfo(pDutyInfo->dwPtr, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType);
				m_dwWeeklyActiveMissionCount++;
				if (m_dwWeeklyActiveMissionCount >= MAX_DUTY_COUNT)
					break;

				if (bPrint == TRUE)
				{
					XMsg(L"[Active Weekly Mission(Gold)] value[%llX], id[%X], flyweight[%llX], target[%d], process[%d], type[%s]",
						pDutyInfo->dwPtr, pDutyInfo->dwId, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType);
				}
			}
		}
	}
}

void CDuty::RefreshDailyDuty(BOOL bPrint)
{
	m_dwDailyDutyCount = 0;
	memset(m_aryDailyDutyInfo, 0, sizeof(m_aryDailyDutyInfo));

	UINT_PTR dwDuty = GetUserDuty();
	if (dwDuty != 0)
	{
		UINT_PTR dwDailyTree = __QWORD(dwDuty + OFFSET_DUTY_DAILY_TASK_TREE);
		if (dwDailyTree)
		{
			int nCount = Dictionary_Get_Count(dwDailyTree);
			if (bPrint)
				XMsg("DailyDutyCount:%d", nCount);

			for (int i = 0; i < nCount; i++)
			{
				DutyInfo* pDutyInfo = &m_aryDailyDutyInfo[i];
				pDutyInfo->dwPtr = Dictionary_Get_Item(dwDailyTree, i);
				pDutyInfo->dwId = Duty_Dictionary_Get_DutyID(dwDailyTree, i);
				if (pDutyInfo->dwPtr == 0 || pDutyInfo->dwId == 0)
					continue;
				GetDutyItemInfo(pDutyInfo->dwPtr, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType);
				m_dwDailyDutyCount++;
				if (m_dwDailyDutyCount >= MAX_DUTY_COUNT)
					break;

				if (bPrint == TRUE)
				{
					XMsg(L"[Daily Duty] value[%llX], id[%X], flyweight[%llX], target[%d], process[%d], type[%s]",
						pDutyInfo->dwPtr, pDutyInfo->dwId, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType);
				}
			}
		}
		/*DWORD dwEnumerator[12] = { 0, };
		CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_DAILY_DUTY_GET_ENUMERATOR), (DWORD)dwEnumerator, dwDuty);
		//_Dictionary_GetEnumerator(dwDailyTaskTree, dwEnumerator, 5);

		FuncParam2 fn_EnumeratorMoveNext = (FuncParam2)Ida2Real_MemoryAddr(ADDR_FUNC_EVENT_TREE_MOVENEXT);
		DWORD dwEnumeratorMoveNextRuntimeMethod = __DWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_DUTY_ENUMERATOR_MOVE_NEXT_RUNTIME_METHOD));
		if (dwEnumeratorMoveNextRuntimeMethod != 0)
		{
			while (fn_EnumeratorMoveNext((DWORD)dwEnumerator, dwEnumeratorMoveNextRuntimeMethod))
			{
				QWORD dwKey = __QWORD((DWORD)dwEnumerator + 0x0C);

				DutyInfo* pDutyInfo = &m_aryDailyDutyInfo[m_dwDailyDutyCount];
				GetDutyItemInfo(dwKey, pDutyInfo->dwPtr, pDutyInfo->dwId, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType);

				if (bPrint == TRUE)
				{
					char szUtf8Type[MEDIUM_STRING_LEN] = { 0 };
					SC_Unicode16ToUtf8(pDutyInfo->szType, szUtf8Type);
					XMsg(L"[Daily Duty] key[%llX], value[%X], id[%X], flyweight[%X], target[%d], process[%d], type[%s]",
						dwKey, pDutyInfo->dwPtr, pDutyInfo->dwId, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, szUtf8Type);
				}

				m_dwDailyDutyCount++;
			}
		}*/
	}
}

void CDuty::RefreshDailyContent(BOOL bPrint)
{
	m_dwDailyContentCount = 0;
	memset(m_aryDailyContentInfo, 0, sizeof(m_aryDailyContentInfo));

	UINT_PTR dwDuty = GetUserDuty();

	if (dwDuty != 0)
	{
		UINT_PTR dwDailyContentTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DUTY_DAILY_CONTENT_TASK_TREE), dwDuty);
		if (dwDailyContentTree)
		{
			int nCount = Dictionary_Get_Count(dwDailyContentTree);
			for (int i = 0; i < nCount; i++)
			{
				DutyInfo* pDutyInfo = &m_aryDailyContentInfo[i];
				pDutyInfo->dwPtr = Dictionary_Get_Item(dwDailyContentTree, i);
				pDutyInfo->dwId = Duty_Dictionary_Get_DutyID(dwDailyContentTree, i);
				if (pDutyInfo->dwPtr == 0 || pDutyInfo->dwId == 0)
					continue;
				GetDutyItemInfo(pDutyInfo->dwPtr, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType);
				m_dwDailyContentCount++;
				if (m_dwDailyContentCount >= MAX_DUTY_COUNT)
					break;

				if (bPrint == TRUE)
				{
					XMsg(L"[Daily Content] value[%llX], id[%X], flyweight[%llX], target[%d], process[%d], type[%s]",
						pDutyInfo->dwPtr, pDutyInfo->dwId, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType);
				}
			}
		}
	}
}

void CDuty::RefreshWeeklyContent(BOOL bPrint)
{
	m_dwWeeklyDutyCount = 0;
	memset(m_aryWeeklyDutyInfo, 0, sizeof(m_aryWeeklyDutyInfo));

	UINT_PTR dwDuty = GetUserDuty();

	if (dwDuty != 0)
	{
		UINT_PTR dwWeeklyTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DUTY_WEEKLY_CONTENT_TASK_TREE), dwDuty);
		if (dwWeeklyTree)
		{
			int nCount = Dictionary_Get_Count(dwWeeklyTree);
			for (int i = 0; i < nCount; i++)
			{
				DutyInfo* pDutyInfo = &m_aryWeeklyDutyInfo[i];
				pDutyInfo->dwPtr = Dictionary_Get_Item(dwWeeklyTree, i);
				pDutyInfo->dwId = Duty_Dictionary_Get_DutyID(dwWeeklyTree, i);
				if (pDutyInfo->dwPtr == 0 || pDutyInfo->dwId == 0)
					continue;
				GetDutyItemInfo(pDutyInfo->dwPtr, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType);
				m_dwWeeklyDutyCount++;
				if (m_dwWeeklyDutyCount >= MAX_DUTY_COUNT)
					break;

				if (bPrint == TRUE)
				{
					//DEBUG_PRINT(dwDuty);
					XMsg(L"[Weekly Content Duty] value[%llX], id[%X], flyweight[%llX], target[%d], process[%d], type[%s]",
						pDutyInfo->dwPtr, pDutyInfo->dwId, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType);
				}
			}
		}
	}
}

void CDuty::RefreshArchieveDuty(BOOL bPrint)
{
	m_dwArchieveDutyCount = 0;
	memset(m_aryArchieveDutyInfo, 0, sizeof(m_aryArchieveDutyInfo));

	UINT_PTR dwDuty = GetUserDuty();

	if (dwDuty != 0)
	{
		UINT_PTR dwArchieveDutyTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DUTY_SERIAL_TASK_TREE), dwDuty);
		if (dwArchieveDutyTree)
		{
			int nCount = Dictionary_Get_Count(dwArchieveDutyTree);
			for (int i = 0; i < nCount; i++)
			{
				DutyInfo* pDutyInfo = &m_aryArchieveDutyInfo[i];
				pDutyInfo->dwPtr = Dictionary_Get_Item(dwArchieveDutyTree, i);
				pDutyInfo->dwId = Duty_Dictionary_Get_DutyID(dwArchieveDutyTree, i);
				if (pDutyInfo->dwPtr == 0 || pDutyInfo->dwId == 0)
					continue;
				if(IsIceAndBurnMissionDuty(pDutyInfo->dwId)) continue;
				GetDutyItemInfo(pDutyInfo->dwPtr, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType);
				m_dwArchieveDutyCount++;
				if (m_dwArchieveDutyCount >= MAX_DUTY_COUNT)
					break;

				if (bPrint == TRUE)
				{
					XMsg(L"[Archieve Duty] value[%X], id[%X], flyweight[%X], target[%d], process[%d], type[%s]",
						pDutyInfo->dwPtr, pDutyInfo->dwId, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType);
				}
			}
		}
	}
}

///////////////////////////////// 2019-01-05 Added by KCB
void GetDailyHuntMapName(DWORD dwDutyID, WCHAR* wszMapName)
{
	// public static void OpenInCombinedDuty(int DutyIndex)
	UINT_PTR dwStatic = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_SWIFT_INFRA_GET_INSTANCE), __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_SWIFT_INFRA_FACADE_INSTANCE)));
	if (dwStatic)
	{
		UINT_PTR dwParentContainer = __QWORD(dwStatic + 0x28);
		if (dwParentContainer)
		{
			UINT_PTR dwGlobalVal = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_BINARY_CONTAINER_TASK_FLYWEIGHT));
			UINT_PTR dwDutyInfo = CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_CONTAINER_1_SEARCH), dwParentContainer, dwDutyID, dwGlobalVal);
			if (dwDutyInfo && !IsBadReadPtr((void*)dwDutyInfo, OFFSET_DUTY_FLYWEIGHT))
			{
				UINT_PTR dwV6 = __QWORD(dwDutyInfo + OFFSET_DUTY_FLYWEIGHT);
				if (dwV6 && !IsBadReadPtr((void*)dwV6, OFFSET_TASK_WORLD))
				{
					UINT_PTR dwTextInfo = __QWORD(dwV6 + OFFSET_TASK_WORLD);
					if (dwTextInfo)
					{
						GString strText;
						strText.SetBuffer(dwTextInfo);
						strText.GetString(wszMapName);
					}
				}
			}
		}
	}
}

void CDuty::RefreshDailyHunt(BOOL bPrint)
{
	m_dwDailyHuntCount = 0;
	memset(m_aryDailyHuntInfo, 0, sizeof(m_aryDailyHuntInfo));

	//XMsg(L"[RefreshDailyHunt] RefreshBoostDuty===1");
	UINT_PTR dwDuty = GetUserDuty();
	//XMsg(L"[RefreshDailyHunt] Duty:%X", dwDuty);

	if (dwDuty != 0)
	{
		// Duty_GetDailyHuntTaskEnumerator_m3142908473
		//XMsg(L"[RefreshDailyHunt] RefreshBoostDuty===2");
		UINT_PTR dwDailyHuntTree = __QWORD(dwDuty + OFFSET_DUTY_DAILY_HUNT_TREE);
		//XMsg(L"[RefreshDailyHunt] RefreshBoostDuty===3");
		if (dwDailyHuntTree)
		{
			int nCount = Dictionary_Get_Count(dwDailyHuntTree);
			for (int i = 0; i < nCount; i++)
			{
				DutyInfo* pDutyInfo = &m_aryDailyHuntInfo[m_dwDailyHuntCount];
				pDutyInfo->dwPtr = Dictionary_Get_Item(dwDailyHuntTree, i);
				pDutyInfo->dwId = Duty_Dictionary_Get_DutyID(dwDailyHuntTree, i);
				//XMsg(L"[RefreshDailyHunt] RefreshBoostDuty===4");
				if (pDutyInfo->dwPtr == 0 || pDutyInfo->dwId == 0)
					continue;
				//XMsg(L"[RefreshDailyHunt] RefreshBoostDuty===5");
				GetDutyItemInfo(pDutyInfo->dwPtr, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType);
				//XMsg(L"[RefreshDailyHunt] RefreshBoostDuty===6");
				GetDailyHuntMapName(pDutyInfo->dwId, pDutyInfo->szEnTargetMapName);
				//XMsg(L"[RefreshDailyHunt] RefreshBoostDuty===7");
				m_dwDailyHuntCount++;
				if (m_dwDailyHuntCount >= MAX_DUTY_COUNT)
					break;

				if (bPrint == TRUE)
				{
					XMsg(L"[Daily Hunt] value[%llX], id[%X], flyweight[%llX], target[%d], process[%d], type[%s], TargetMapName:[%s]",
						pDutyInfo->dwPtr, pDutyInfo->dwId, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType, pDutyInfo->szEnTargetMapName);
				}
			}
		}
	}
}

void CDuty::RefreshBoostDuty(BOOL bPrint)
{
	if (g_Duty.IsBoostDutyRecvAvailable() == FALSE)
		return;

	m_dwBoostDutyCount = 0;
	memset(m_aryBoostDutyInfo, 0, sizeof(m_aryBoostDutyInfo));

	UINT_PTR dwDuty = GetUserDuty();

	if (dwDuty != 0)
	{
		// Duty_GetDailyHuntTaskEnumerator_m3142908473
		UINT_PTR dwDailyHuntTree = __QWORD(dwDuty + OFFSET_DUTY_BOOST_DUTY_TREE);
		if (dwDailyHuntTree)
		{
			int nCount = Dictionary_Get_Count(dwDailyHuntTree);
			for (int i = 0; i < nCount; i++)
			{
				DutyInfo* pDutyInfo = &m_aryBoostDutyInfo[i];
				pDutyInfo->dwPtr = Dictionary_Get_Item(dwDailyHuntTree, i);
				pDutyInfo->dwId = Duty_Dictionary_Get_DutyID(dwDailyHuntTree, i);
				if (pDutyInfo->dwPtr == 0 || pDutyInfo->dwId == 0)
					continue;
				GetDutyItemInfo(pDutyInfo->dwPtr, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType);
				m_dwBoostDutyCount++;
				if (m_dwBoostDutyCount >= MAX_DUTY_COUNT)
					break;

				if (bPrint == TRUE)
				{
					XMsg(L"[BoostDutyMission] value[%X], id[%X], flyweight[%X], target[%d], process[%d], type[%s], TargetMapName:[%s]",
						pDutyInfo->dwPtr, pDutyInfo->dwId, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType, pDutyInfo->szEnTargetMapName);
				}
			}
		}
	}
}

DutyInfo* CDuty::GetRecvDutyInfo()
{
	DutyInfo* pDutyInfo = NULL;

	if (pDutyInfo == NULL)
	{
		pDutyInfo = GetRecvDailyDuty();
	}
	if (pDutyInfo == NULL)
	{
		pDutyInfo = GetRecvDailyHunt();
	}
	if (pDutyInfo == NULL)
	{
		pDutyInfo = GetRecvWeeklyDuty();
	}
	if (pDutyInfo == NULL)
	{
		pDutyInfo = GetRecvWeeklyActiveMission();
	}
	if (pDutyInfo == NULL)
	{
		pDutyInfo = GetRecvArchieveDuty();
	}
	if (pDutyInfo == NULL)
	{
		pDutyInfo = GetRecvEventDuty();
	}

	return pDutyInfo;
}

DutyInfo* CDuty::GetRecvDailyDuty()
{
	DutyInfo* pDutyInfo = NULL;

	for (int dwIndex = 0; dwIndex < m_dwDailyDutyCount; dwIndex++)
	{
		if(m_aryDailyDutyInfo[dwIndex].dwPtr == 0)  continue;
		if (m_aryDailyDutyInfo[dwIndex].dwId != 0)
		{
			if (m_aryDailyDutyInfo[dwIndex].dwProcess >= m_aryDailyDutyInfo[dwIndex].dwTarget && m_aryDailyDutyInfo[dwIndex].dwTarget > 0)
			{
				pDutyInfo = &m_aryDailyDutyInfo[dwIndex];
				break;
			}
		}
	}

	return pDutyInfo;
}

DutyInfo* CDuty::GetRecvDailyContent()
{
	DutyInfo* pDutyInfo = NULL;

	for (int dwIndex = 0; dwIndex < m_dwDailyContentCount; dwIndex++)
	{
		if (m_aryDailyContentInfo[dwIndex].dwPtr == 0)  continue;
		if (m_aryDailyContentInfo[dwIndex].dwId != 0)
		{
			if (m_aryDailyContentInfo[dwIndex].dwProcess >= m_aryDailyContentInfo[dwIndex].dwTarget && m_aryDailyContentInfo[dwIndex].dwTarget > 0)
			{
				pDutyInfo = &m_aryDailyContentInfo[dwIndex];
				break;
			}
		}
	}

	return pDutyInfo;
}

DutyInfo* CDuty::GetRecvWeeklyDuty()
{
	DutyInfo* pDutyInfo = NULL;

	for (int dwIndex = 0; dwIndex < m_dwWeeklyDutyCount; dwIndex++)
	{
		if (m_aryWeeklyDutyInfo[dwIndex].dwPtr == 0)  continue;
		if (m_aryWeeklyDutyInfo[dwIndex].dwId != 0)
		{
			if (m_aryWeeklyDutyInfo[dwIndex].dwProcess >= m_aryWeeklyDutyInfo[dwIndex].dwTarget && m_aryWeeklyDutyInfo[dwIndex].dwTarget > 0)
			{
				pDutyInfo = &m_aryWeeklyDutyInfo[dwIndex];
				break;
			}
		}
	}

	return pDutyInfo;
}

DutyInfo* CDuty::GetRecvWeeklyActiveMission()
{
	DutyInfo* pDutyInfo = NULL;

	for (int dwIndex = 0; dwIndex < m_dwWeeklyActiveMissionCount; dwIndex++)
	{
		if (m_aryWeeklyActiveMissionInfo[dwIndex].dwPtr == 0)  continue;
		if (m_aryWeeklyActiveMissionInfo[dwIndex].dwId != 0)
		{
			if (m_aryWeeklyActiveMissionInfo[dwIndex].dwProcess >= m_aryWeeklyActiveMissionInfo[dwIndex].dwTarget && m_aryWeeklyActiveMissionInfo[dwIndex].dwTarget > 0)
			{
				pDutyInfo = &m_aryWeeklyActiveMissionInfo[dwIndex];
				break;
			}
		}
	}

	return pDutyInfo;
}

PDutyInfo CDuty::GetCollectEquipWeeklyDuty(WCHAR* wszWeeklyDutyType)
{
	PDutyInfo pDutyInfo = NULL;
	for (int dwIndex = 0; dwIndex < m_dwWeeklyDutyCount; dwIndex++)
	{
		if (m_aryWeeklyDutyInfo[dwIndex].dwPtr == 0)  continue;
		if (wcscmp(m_aryWeeklyDutyInfo[dwIndex].szType, wszWeeklyDutyType) == 0)
		{
			if (m_aryWeeklyDutyInfo[dwIndex].dwProcess < m_aryWeeklyDutyInfo[dwIndex].dwTarget && m_aryWeeklyDutyInfo[dwIndex].dwTarget > 0)
				pDutyInfo = &m_aryWeeklyDutyInfo[dwIndex];
		}
	}
	return pDutyInfo;
}

PDutyInfo CDuty::GetRecvEventDuty()
{
	DutyInfo* pDutyInfo = NULL;

	for (int dwIndex = 0; dwIndex < m_dwEventDutyCount; dwIndex++)
	{
		if (m_aryEventDutyInfo[dwIndex].dwId != 0)
		{
			if (m_aryEventDutyInfo[dwIndex].dwProcess >= m_aryEventDutyInfo[dwIndex].dwTarget && 
				m_aryEventDutyInfo[dwIndex].bEventReceived == FALSE &&
				m_aryEventDutyInfo[dwIndex].dwTarget > 0)
			{
				pDutyInfo = &m_aryEventDutyInfo[dwIndex];
				break;
			}
		}
	}

	return pDutyInfo;
}

DutyInfo* CDuty::GetRecvArchieveDuty()
{
	DutyInfo* pDutyInfo = NULL;

	for (int dwIndex = 0; dwIndex < m_dwArchieveDutyCount; dwIndex++)
	{
		if (m_aryArchieveDutyInfo[dwIndex].dwPtr == 0)  continue;
		if (m_aryArchieveDutyInfo[dwIndex].dwId != 0)
		{
			if (m_aryArchieveDutyInfo[dwIndex].dwProcess >= m_aryArchieveDutyInfo[dwIndex].dwTarget && m_aryArchieveDutyInfo[dwIndex].dwTarget > 0)
			{
				pDutyInfo = &m_aryArchieveDutyInfo[dwIndex];
				break;
			}
		}
	}

	return pDutyInfo;
}

DutyInfo* CDuty::GetRecvBoostDuty()
{
	DutyInfo* pDutyInfo = NULL;

	for (int dwIndex = 0; dwIndex < m_dwBoostDutyCount; dwIndex++)
	{
		if (m_aryBoostDutyInfo[dwIndex].dwPtr == 0)  continue;
		if (m_aryBoostDutyInfo[dwIndex].dwId != 0)
		{
			if (m_aryBoostDutyInfo[dwIndex].dwProcess >= m_aryBoostDutyInfo[dwIndex].dwTarget && m_aryBoostDutyInfo[dwIndex].dwTarget > 0)
			{
				pDutyInfo = &m_aryBoostDutyInfo[dwIndex];
				break;
			}
		}
	}

	return pDutyInfo;
}


BOOL CDuty::IsExistDailyHuntProcess()
{
	BOOL bExist = FALSE;

	for (int dwIndex = 0; dwIndex < m_dwDailyHuntCount; dwIndex++)
	{
		if (m_aryDailyHuntInfo[dwIndex].dwPtr == 0)  continue;
		if (m_aryDailyHuntInfo[dwIndex].dwId != 0)
		{
			if (m_aryDailyHuntInfo[dwIndex].dwTarget > 0 && m_aryDailyHuntInfo[dwIndex].dwProcess < m_aryDailyHuntInfo[dwIndex].dwTarget)
			{
				bExist = TRUE;
				break;
			}
		}
	}

	return bExist;
}

DutyInfo* CDuty::GetRecvDailyHunt()
{
	DutyInfo* pDutyInfo = NULL;

	for (int dwIndex = 0; dwIndex < m_dwDailyHuntCount; dwIndex++)
	{
		if (m_aryDailyHuntInfo[dwIndex].dwPtr == 0)  continue;
		if (m_aryDailyHuntInfo[dwIndex].dwId != 0)
		{
			if (m_aryDailyHuntInfo[dwIndex].dwProcess >= m_aryDailyHuntInfo[dwIndex].dwTarget && m_aryDailyHuntInfo[dwIndex].dwTarget > 0)
			{
				pDutyInfo = &m_aryDailyHuntInfo[dwIndex];
				break;
			}
		}
	}

	return pDutyInfo;
}

UINT_PTR CDuty::ReceiveDuty(DutyInfo* pDutyInfo)
{
	UINT_PTR dwRecv = 0;

	if (pDutyInfo != NULL && pDutyInfo->dwId != 0)
	{
		dwRecv = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DUTY_REWARD_SEND), pDutyInfo->dwId);
	}

	return dwRecv;
}

UINT_PTR CDuty::ReceiveBuyDuty(DutyInfo* pDutyInfo)
{
	UINT_PTR dwRecv = 0;

	if (pDutyInfo != NULL && pDutyInfo->dwId != 0)
	{
		dwRecv = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DUTY_QA_BUYCOMPLETE_SEND), pDutyInfo->dwId);
	}

	return dwRecv;
}

UINT_PTR CDuty::ReceiveEventDuty(DutyInfo* pDutyInfo)
{
	static DWORD dwPrevDutyID = -1;
	DWORD dwRecv = 0;
	if (pDutyInfo != NULL && pDutyInfo->dwId != 0)
	{
		int nSelectIdx = -1;
		if (pDutyInfo->dwId == 0x6EA ||
			pDutyInfo->dwId == 0x6EB ||
			pDutyInfo->dwId == 0x6EC ||
			pDutyInfo->dwId == 0x6ED ||
			pDutyInfo->dwId == 0x6EE ||
			pDutyInfo->dwId == 0x6EF ||
			pDutyInfo->dwId == 0x6F0 ||
			pDutyInfo->dwId == 0x6F1 ||
			pDutyInfo->dwId == 0x6F3 ||
			pDutyInfo->dwId == 0x6F5)
		{
			XMsg(L"[EventDuty] Selectable event reward ID");
			nSelectIdx = 0;
		}

		if ((int)dwPrevDutyID > 0 && dwPrevDutyID == pDutyInfo->dwId)
		{
			XMsg(L"[EventDuty] Event ID is equal to prev ID");
			nSelectIdx = 0;
		}
		XMsg(L"[EventDuty] Receive Event Duty, DutyID:%d(%X), SelectIdx:%d", pDutyInfo->dwId, pDutyInfo->dwId, nSelectIdx);
		dwRecv = (DWORD)CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_EVENT_REWARD_SEND), pDutyInfo->dwId, nSelectIdx, 0, 0);	// QA_EventReward_Send_m693382661
		dwPrevDutyID = pDutyInfo->dwId;
	}
	return dwRecv;
}

void CDuty::SendEventDuty(DWORD dwDutyID)
{
	CallParam4Func(Ida2Real_MemoryAddr(ADDR_FUNC_EVENT_REWARD_SEND), dwDutyID, 0xFFFFFFFF, 0, 0);	// QA_EventReward_Send_m693382661
}

BOOL CDuty::IsDailyHuntDuty(DutyInfo* pDutyInfo)
{
	BOOL bHuntDuty = FALSE;

	if (pDutyInfo != NULL && pDutyInfo->dwPtr != 0)
	{
		if (wcscmp(pDutyInfo->szType, LD_STR_DUTY_HUNT_TYPE) == 0)
		{
			if (pDutyInfo->dwProcess < pDutyInfo->dwTarget)
			{
				bHuntDuty = TRUE;
			}
		}
	}

	return bHuntDuty;
}

BOOL CDuty::IsExistDailyHunt()
{
	BOOL bExist = FALSE;
	for (int dwIndex = 0; dwIndex < m_dwDailyHuntCount; dwIndex++)
	{
		DutyInfo* pDutyInfo = &m_aryDailyHuntInfo[dwIndex];
		if (IsDailyHuntDuty(pDutyInfo) == TRUE)
		{
			XMsg(L"[Duty] Exist a daily hunt task.");
			bExist = TRUE;
			break;
		}
	}
	return bExist;
}

DutyInfo* CDuty::FindDailyHunt()
{
	DutyInfo* pHuntDutyInfo = NULL;

	int dwIndex = m_dwCurDailyHuntIndex + 1;
	int dwCount = 0;
	m_dwCurDailyHuntId = 0;

	while (dwCount < m_dwDailyHuntCount)
	{
		if (dwIndex >= m_dwDailyHuntCount)
			dwIndex = 0;
		DutyInfo* pDutyInfo = &m_aryDailyHuntInfo[dwIndex];
		if (IsDailyHuntDuty(pDutyInfo) == TRUE)
		{
			pHuntDutyInfo = pDutyInfo;
			m_dwCurDailyHuntIndex = dwIndex;
			m_dwCurDailyHuntId = pDutyInfo->dwId;
			break;
		}
		dwIndex++;
		dwCount++;
	}

	return pHuntDutyInfo;
}

BOOL CDuty::IsFinishCurDailyHunt()
{
	BOOL bFinish = TRUE;

	if (m_dwCurDailyHuntId != 0)
	{
		for (int dwIndex = 0; dwIndex < m_dwDailyHuntCount; dwIndex++)
		{
			if (m_dwCurDailyHuntId == m_aryDailyHuntInfo[dwIndex].dwId)
			{
				if (IsDailyHuntDuty(&m_aryDailyHuntInfo[m_dwCurDailyHuntIndex]) == TRUE)
				{
					if (m_aryDailyHuntInfo[dwIndex].dwProcess < m_aryDailyHuntInfo[dwIndex].dwTarget)
					{
						bFinish = FALSE;
					}
				}
			}
		}
	}
	
	return bFinish;
}

UINT_PTR CDuty::GotoDailyDutyHuntArea(DWORD dwDutyId)
{
	return CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DUTY_NAVIGATION_OPEN_IN_COMBINED_DUTY), dwDutyId);
}

void CDuty::InitDutyHuntStatus()
{
	m_dwCurDailyHuntIndex = 0;
	m_dwCurDailyHuntId = 0;
}

UINT_PTR CDuty::GetMapleAdventureField()
{
	return __Field(ADDR_FUNC_GET_MAPLE_ADVENTURE);
}

void CDuty::OpenMapleAdventurePopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_MAPLE_ADVENTURE_POPUP));
}

void CDuty::CloseMapleAdventurePopup()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_MAPLE_ADVENTURE_POPUP));
}

BOOL CDuty::IsMapleAdventureEnabled()
{
	BOOL bEnabled = FALSE;
	UINT_PTR dwAdventurePointBtn = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MENU_GET_SLOT_BUTTON), OFFSET_MENU_MAPLEADVENTURE);
	if (dwAdventurePointBtn)
		bEnabled = __BYTE(dwAdventurePointBtn + OFFSET_BUTTON_ACTIVE);

	return bEnabled;
}

BOOL CDuty::IsMapleAdventureVisible()
{
	BOOL bVisible = FALSE;
	UINT_PTR dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_MENU_GET_SLOT_BUTTON), OFFSET_MENU_MAPLEADVENTURE);
	if (dwCtrl)
		bVisible = GetGameCtrlActiveHierarchy(dwCtrl);

	return bVisible;
}

DWORD CDuty::GetMapleAdventureWaitPoint()
{
	DWORD dwWaitPoint = 0;
	UINT_PTR dwAdventureField = GetMapleAdventureField();
	if (dwAdventureField)
		dwWaitPoint = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_MAPLEADVENTURE_WAITPOINT), dwAdventureField);
	return dwWaitPoint;
}

DWORD CDuty::GetMapleAdventurePoint()
{
	DWORD dwPoint = 0;
	UINT_PTR dwAdventureField = GetMapleAdventureField();
	if (dwAdventureField)
		dwPoint = (DWORD)CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_MAPLEAVVENTURE_POINT), dwAdventureField);
	dwPoint = dwPoint / 10;
	DEBUG_PRINT(dwPoint);
	return dwPoint;
}

void CDuty::RefreshMapleAdventureData()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_REFRESH_MAPLEADVENTURE), 1);
}

void CDuty::CalcMapleAdventurePoint()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_CALC_MAPLE_ADVENTURE_POINT));
}

void CDuty::RecvAllMapleAdventureReward()
{
	CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_RECVALL_MAPLE_ADVENTURE_POINT));
}

void CDuty::RefreshFootStepDuty(BOOL bPrint)
{
	m_dwFootStepDutyCount = 0;
	memset(m_aryFootStepDutyInfo, 0, sizeof(m_aryFootStepDutyInfo));

	UINT_PTR dwDuty = GetUserDuty();

	if (dwDuty != 0)
	{
		UINT_PTR dwGrowthFootStepTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_DUTY_GROWTH_FOOTSTEP_TREE), dwDuty);
		if (dwGrowthFootStepTree)
		{
			m_dwFootStepDutyCount = Dictionary_Get_Count(dwGrowthFootStepTree);
			for (int i = 0; i < m_dwFootStepDutyCount; i++)
			{
				DutyInfo* pDutyInfo = &m_aryFootStepDutyInfo[i];
				pDutyInfo->dwPtr = Dictionary_Get_Item(dwGrowthFootStepTree, i);
				pDutyInfo->dwId = Duty_Dictionary_Get_DutyID(dwGrowthFootStepTree, i);
				GetDutyItemInfo(pDutyInfo->dwPtr, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType);

				if (bPrint == TRUE)
				{
					XMsg(L"[FootStepMission Duty] value[%llX], id[%X], flyweight[%llX], target[%d], process[%d], type[%s]",
						pDutyInfo->dwPtr, pDutyInfo->dwId, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType);
				}
			}
		}
	}
}

void CDuty::RefreshIceAndBurnMissionDuty(BOOL bPrint)
{
	m_dwIceAndBurnMissionCount = 0;
	memset(m_aryIceAndBurnMissionDutyInfo, 0, sizeof(m_aryIceAndBurnMissionDutyInfo));

	UINT_PTR dwDuty = GetUserDuty();

	if (dwDuty != 0)
	{
		UINT_PTR dwMissionTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_DUTY), dwDuty);
		if (dwMissionTree)
		{
			m_dwIceAndBurnMissionCount = Dictionary_Get_Count(dwMissionTree);
			if (m_dwIceAndBurnMissionCount >= MAX_DUTY_COUNT)
				m_dwIceAndBurnMissionCount = MAX_DUTY_COUNT;
			for (int i = 0; i < m_dwIceAndBurnMissionCount; i++)
			{
				DutyInfo* pDutyInfo = &m_aryIceAndBurnMissionDutyInfo[i];
				pDutyInfo->dwPtr = Dictionary_Get_Item(dwMissionTree, i);
				pDutyInfo->dwId = Duty_Dictionary_Get_DutyID(dwMissionTree, i);
				GetDutyItemInfo(pDutyInfo->dwPtr, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType);

				if (bPrint == TRUE)
				{
					XMsg(L"[IceAndBurnMission Duty] value[%llX], id[%X], flyweight[%llX], target[%d], process[%d], type[%s]",
						pDutyInfo->dwPtr, pDutyInfo->dwId, pDutyInfo->dwFlyweight, pDutyInfo->dwTarget, pDutyInfo->dwProcess, pDutyInfo->szType);
				}
			}
		}
	}
}

int CDuty::GetCompletedFootStepMissionCount()
{
	int nCount = 0;

	for (int i = 0; i < m_dwFootStepDutyCount; i++)
	{
		if (m_aryFootStepDutyInfo[i].dwProcess >= m_aryFootStepDutyInfo[i].dwTarget)
			nCount++;
	}

	return nCount;
}

BOOL CDuty::IsIceAndBurnMissionDuty(DWORD dwDutyID)
{
	BOOL bRet = FALSE;

	for (int i = 0; i < m_dwIceAndBurnMissionCount; i++)
	{
		if (m_aryIceAndBurnMissionDutyInfo[i].dwId == dwDutyID)
		{
			bRet = TRUE;
			break;
		}
	}

	return bRet;
}

int CDuty::GetCompletedIceAndBurnMissionCount()
{
	int nCount = 0;

	for (int i = 0; i < m_dwIceAndBurnMissionCount; i++)
	{
		if (m_aryIceAndBurnMissionDutyInfo[i].dwProcess >= m_aryIceAndBurnMissionDutyInfo[i].dwTarget)
			nCount++;
	}

	return nCount;
}

void CDuty::OpenBoostDutyMission()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_BOOST_MISSION), 0);
}

void CDuty::CloseBoostDutyMission()
{
	CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_CLOSE_BOOST_MISSION), 0);
}

BOOL CDuty::IsBoostDutyMissionOpened()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BOOSTMISSION_CHARC_NO)) != 0;
}

BOOL CDuty::IsMeBoostDutyCharac()
{
	QWORD qwCharacNo = CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BOOSTMISSION_CHARC_NO));
	if(g_Character.GetCharacNo() == qwCharacNo)
		return TRUE;
	return FALSE;
}

UINT_PTR CDuty::GetBoostDutyMission()
{
	UINT_PTR dwCtrl = 0;
	static BOOL s_bInit = FALSE;
	if (s_bInit == FALSE)
	{
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_BOOST_DUTYMISSION_OBJECT));
		s_bInit = TRUE;
	}
	UINT_PTR dwDutyMissionObj = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_BOOST_DUTYMISSION_OBJECT));
	DEBUG_PRINT(dwDutyMissionObj);
	if (dwDutyMissionObj && !IsBadReadPtr((void*)dwDutyMissionObj, 4))
	{
		UINT_PTR dwObj = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_OBJECT), dwDutyMissionObj);
		if (dwObj)
		{
			dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_BOOST_DUTY_GET_CTRL), dwObj);
		}
	}

	return dwCtrl;
}

void CDuty::OpenBoostDutySelectPopup()
{
	UINT_PTR dwCtrl = GetBoostDutyMission();
	if (dwCtrl)
	{
		UINT_PTR dwBtn = __QWORD(dwCtrl + OFFSET_BOOST_START_CONFIRM);
		if (dwBtn)
		{
			CUIButtonTouch(dwBtn);
		}
	}
}

UINT_PTR CDuty::GetBoostDutySelectPopup()
{
	UINT_PTR dwCtrl = 0;
	static BOOL s_bInit = FALSE;
	if (s_bInit == FALSE)
	{
		CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_INITIALIZE_METHOD_METADATA), Ida2Real_MemoryAddr(ADDR_GLOBAL_BOOST_DUTY_SELECT_POPUP));
		s_bInit = TRUE;
	}
	UINT_PTR dwGlobalObj = __QWORD(Ida2Real_MemoryAddr(ADDR_GLOBAL_BOOST_DUTY_SELECT_POPUP));
	DEBUG_PRINT(dwGlobalObj);
	if (dwGlobalObj && !IsBadReadPtr((void*)dwGlobalObj, 4))
	{
		UINT_PTR dwObj = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ICEANDBURN_OBJECT), dwGlobalObj);
		if (dwObj)
			dwCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BOOSTDUTY_SELECT_CTRL), dwObj);
	}

	return dwCtrl;
}

void CDuty::SelectBoostDutyCharac()
{
	UINT_PTR dwCtrl = GetBoostDutySelectPopup();
	if (dwCtrl)
	{
		UINT_PTR dwBtn = __QWORD(dwCtrl + OFFSET_BOOST_SELCONFORM);
		if (dwBtn)
			CUIButtonTouch(dwBtn);
	}
}

BOOL CDuty::IsBoostDutyMissionAvailable()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BOOSTDUTY_LEVEL)) & 0xFF;
}

BOOL CDuty::IsBoostDutyRecvAvailable()
{
	return (g_Character.GetCurLevel() < 150 &&
		g_Duty.IsBoostDutyMissionAvailable() &&
		g_Duty.IsBoostDutyMissionOpened() == TRUE);
}

BOOL CDuty::RecvBoostDutyChapterReward()
{
	UINT_PTR dwVal = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_BOOST_REWARDABLE_REWARD), 0);
	if (dwVal)
	{
		int nChapterIdx = __DWORD(dwVal + 0x10);
		int nIdx = __DWORD(dwVal + 0x14);
		if (nChapterIdx != 0)
		{
			XMsg(L"===Recv Boost Duty Mission Chaper reward:%d,%d", nChapterIdx, nIdx);
			CallParam2Func(Ida2Real_MemoryAddr(ADDR_FUNC_BOOST_DUTY_RECV_REWARD), nChapterIdx, nIdx);
			return Proc_Return;
		}
	}

	return Proc_Continue;
}

BOOL CDuty::IsHasNewAttendance()
{
	return CallNoParamFunc(Ida2Real_MemoryAddr(ADDR_FUNC_ATTENDANCE_HASNEW_REWARD));
}

void CDuty::SelectAttendanceTab()
{
#if 0
	CallParam3Func(Ida2Real_MemoryAddr(ADDR_FUNC_SELECT_COMBINEDDUTY_TAB), 8, 1, 0xFFFFFFFF);
#else
	UINT_PTR qwTab = g_Reward.GetDutyMajorTab();
	if (qwTab)
	{
		UINT_PTR qwBtn = __QWORD(qwTab + OFFSET_MAJORTAB_BTN);
		if (qwBtn)
			CUIButtonTouch(qwBtn);
	}
#endif
}

BOOL CDuty::ConfirmRewardItemResultPopup()
{
	UINT_PTR qwBtnPtr = 0;
	if (IsNowTopWidget(L"ItemResultPopup(Clone)", L"Button_Confirm_280x70", FALSE, &qwBtnPtr))
	{
		XMsg(L"Confirm Item Result popup");
		CUIButtonTouch(qwBtnPtr);
		return TRUE;
	}

	return FALSE;
}

BOOL CDuty::GetBonusReward()
{
	UINT_PTR qwAttendDay = __Field(ADDR_FUNC_FIELD_GET_ATTENDANCE_DAY);
	if (qwAttendDay)
	{
		UINT_PTR qwAttendCtrl = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_GET_ATTENDANCE_CTRL), qwAttendDay);
		if (qwAttendCtrl)
		{
			UINT_PTR qwList = __QWORD(qwAttendCtrl + OFFSET_BONUS_REWARDLIST);
			if (qwList)
			{
				int nCount = _CUIListNew_get_Count(qwList);
				for (int i = 0;i < nCount; i++)
				{
					UINT_PTR qwItem = _CUIListNew_get_ListItem(qwList, i);
					if (qwItem)
					{
						UINT_PTR qwRewardBtn = __QWORD(qwItem + OFFSET_BONUS_REWARDBTN);
						if (qwRewardBtn && CUIButton_Is_Active(qwRewardBtn))
						 {
							CUIButtonTouch(qwRewardBtn);
							return TRUE;
						}
					}
				}
			}
		}
	}

	return FALSE;
}