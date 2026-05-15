#include "stdafx.h"
#include <string.h>
#include "Parser.h"
#ifndef _WIN32
#include "../debug/log.h"
#endif

CPacketParser::CPacketParser()
{
	m_dwSeek = 0;
	m_dwMaxSize = MAX_PACKET_SIZE * 2;
	m_pBuffer = new char[m_dwMaxSize];
	memset(m_pBuffer, 0, m_dwMaxSize);
}

CPacketParser::~CPacketParser()
{
	if (m_pBuffer != NULL)
	{
		delete[] m_pBuffer;
		m_pBuffer = NULL;
	}
}

BasePacket* CPacketParser::SetBinary(char* pBuffer, int nSize)
{
	BasePacket* pProtocal = NULL;

	// nSize < m_nMaxSize 이여야 한다.
	if (nSize > 0)
	{
		//////////////////////////////////////////////////////////////////////////
		// 례외처리
		if (m_dwSeek + nSize > m_dwMaxSize)
		{
			memset(m_pBuffer, 0, m_dwMaxSize);
			m_dwSeek = 0;
		}

		memcpy(m_pBuffer + m_dwSeek, pBuffer, nSize);
		m_dwSeek += nSize;
	}

	DWORD nHeaderSize = *(DWORD*)(m_pBuffer + LD_SIZE_OFFSET);

	if (nHeaderSize <= m_dwSeek)
		pProtocal = CreateProtocal();

	return pProtocal;
}

BasePacket* CPacketParser::CreateProtocal()
{
	BasePacket* pPacket = NULL;
	int nSize = 0;
	BasePacket* pTempPacket = (BasePacket*)m_pBuffer;

	if (pTempPacket->dwLen > 0 && pTempPacket->dwLen <= m_dwSeek)
	{
#ifndef _WIN32
		if (pTempPacket->nOpcode != e_UI_So_Party_Info)
		{
			LOGD("**************************< Recevied a new packet from UI (%d) >**************************", pTempPacket->nOpcode);
		}
#endif // !_WIN32
		switch (pTempPacket->nOpcode)
		{
		case e_SO_UI_Ping:
		{
			PingPacket* pNewPacket = new PingPacket;
			nSize = sizeof(PingPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_UI_SO_Pong:
		{
			CheckSumBundlePacket* pNewPacket = new CheckSumBundlePacket;
			nSize = sizeof(CheckSumBundlePacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_UI_SO_Start_Auto:
		{
			StartAutoPacket* pNewPacket = new StartAutoPacket;
			nSize = sizeof(StartAutoPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_UI_SO_Send_PartyRequest:
		{
			TestPacket* pNewPacket = new TestPacket;
			nSize = sizeof(TestPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_SO_UI_InvenItem:
		{
			InvenInfoPacket* pNewPacket = new InvenInfoPacket;
			nSize = sizeof(InvenInfoPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_SO_UI_SkillInfo:
		{
			SkillInfoPacket* pNewPacket = new SkillInfoPacket;
			nSize = sizeof(SkillInfoPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_UI_SO_Get_Second_Config:
		case e_UI_SO_Request_Skill:
		case e_UI_SO_Request_Inven:
		case e_UI_So_Charac_Name_Info:
		case e_UI_SO_Stop_Auto:
		case e_UI_SO_LeavePary_DoubleLeader:
		case e_UI_SO_Get_CharacterNo:
		case e_UI_SO_Check_Npsn_Result:
		//case e_UI_SO_UnExhausted_Character_No:
		case e_UI_SO_OpenAuction_StopAuto:
		case e_UI_SO_Craft_Restore_Scroll:
		case e_SO_UI_Start_Auto:
		case e_SO_UI_Login:
		case e_SO_UI_Stop_Auto:
		case e_SO_UI_Disconnect:
		case e_SO_UI_Pong_Error:
		case e_SO_UI_GameDisconnect:
		case e_SO_UI_ExitGame_NoMpChange:
		case e_SO_UI_Set_CharacterNo:
		case e_SO_UI_StartDownload:
		case e_SO_UI_FinishDownload:
		case e_SO_UI_Touch_Screen_Displayed:
		case e_SO_UI_RunCaptcha:
		case e_SO_UI_Critical_Alert:
		case e_SO_UI_RequestName:
		case e_SO_UI_VeryGoodEquip:
		//case e_So_UI_AutoHuntTime_Exahusted:
		//case e_SO_UI_Get_UnExhausted_Character_No:
		case e_SO_UI_ExitGame_No_AutoHunt_Time:
		case e_SO_UI_Character_Selected:
		case e_SO_UI_InputTap_Request:
		case e_SO_UI_Input_KeyEvent:
		case e_SO_UI_ExitEmulater_MySelf:
		case e_SO_UI_Character_Handy_Create:
		case e_SO_UI_Pet_Expire_Soon:
		case e_UI_SO_AutoTradeMode_Changed:
		case e_UI_SO_AutoTrade_Reg_Request:
		case e_SO_UI_AutoTrade_SellComplete:
		case e_SO_UI_NoScheduleExit:
		case e_SO_UI_StorageMoney:
		case e_SO_UI_Connect:
		case e_UI_SO_SetSkill_Res:
		case e_SO_UI_Client_WndInfo:
		case e_SO_UI_Account_Blocked:
		{
			BasePacket* pNewPacket = new BasePacket;
			nSize = sizeof(BasePacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_SO_UI_InputSwipe_Request:
		{
			SwipeRequestPacket* pNewPacket = new SwipeRequestPacket;
			nSize = sizeof(SwipeRequestPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_SO_UI_MiniCount:
		case e_SO_UI_DailyCount:
		case e_SO_UI_EliteCount:
		case e_SO_UI_MonsterCount:
		case e_SO_UI_MulungCount:
		case e_SO_UI_PirateCount:
		case e_SO_UI_PyramidCount:
		case e_SO_UI_CookingCount:
		case e_SO_UI_EvolvingCount:
		case e_SO_UI_MTowerCount:
		case e_SO_UI_MonsterParkCount:
		case e_SO_UI_TreasureBuyed:
		case e_SO_UI_EpisodeCleared:
		case e_SO_UI_GuildDungeon:
		case e_SO_UI_ExpeditionDungeon:
		case e_SO_UI_DimensionInvade:
		case e_SO_UI_DisassembleFinish:
		{
			DungeonCountPacket* pNewPacket = new DungeonCountPacket;
			nSize = sizeof(DungeonCountPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_SO_UI_Log:
		case e_SO_UI_Set_Rec_Skill:
		case e_SO_UI_IsSet_Skill:
		case e_UI_SO_SettingName:
		case e_UI_SO_New_Setting:
		case e_SO_UI_ExitGame_OfflineHunt:
		{
			LogPacket* pLogPacket = new LogPacket;
			nSize = sizeof(LogPacket);
			memcpy(pLogPacket, m_pBuffer, nSize);
			pPacket = pLogPacket;
			break;
		}
		case e_SO_UI_CharInfo:
		{
			CharInfoPacket* pNewPacket = new CharInfoPacket;
			nSize = sizeof(CharInfoPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_SO_UI_LookupUser:
		case e_UI_SO_LookupUser:
		{
			UserLookupPacket* pNewPacket = new UserLookupPacket;
			nSize = sizeof(UserLookupPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_SO_UI_CaptchaUrl:
		{
			CaptchaPacket* pNewPacket = new CaptchaPacket;
			nSize = sizeof(CaptchaPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_SO_UI_NPSN_Data:
		case e_SO_UI_AccountNpsn_Data:
		{
			NpsnDataPacket* pNewPacket = new NpsnDataPacket;
			nSize = sizeof(NpsnDataPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_UI_SO_Captcha_Response:
		{
			CaptchaPacket* pNewPacket = new CaptchaPacket;
			nSize = sizeof(CaptchaPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_UI_SO_Game_Address:
		{
			PAddressPacket pNewPacket = new AddressPacket;
			nSize = sizeof(AddressPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_UI_So_Party_Info:
		{
			PFixedPartyInfoPacket pNewPacket = new FixedPartyInfoPacket;
			nSize = sizeof(FixedPartyInfoPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_UI_SO_RegistSell:
		{
			RegistSellPacket* pNewPacket = new RegistSellPacket;
			nSize = sizeof(RegistSellPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_SO_UI_RegistSell:
		{
			RegistSellPacket* pNewPacket = new RegistSellPacket;
			nSize = sizeof(RegistSellPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_SO_UI_BuyTradeItem:
		{
			BuyTradePacket* pNewPacket = new BuyTradePacket;
			nSize = sizeof(BuyTradePacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_SO_UI_Auction_Item_Log:
		{
			AuctionRegistLogPacket* pNewPacket = new AuctionRegistLogPacket;
			nSize = sizeof(AuctionRegistLogPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_UI_SO_NewCharacterName:
		{
			NewCharNamePacket* pNewPacket = new NewCharNamePacket;
			nSize = sizeof(NewCharNamePacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_UI_So_New_Second_Config:
		case e_SO_UI_Set_Second_Config:
		{
			SecondConfigBufferPacket* pSecondBuffer = new SecondConfigBufferPacket;
			nSize = sizeof(SecondConfigBufferPacket);
			memcpy(pSecondBuffer, m_pBuffer, nSize);
			pPacket = pSecondBuffer;
			break;
		}
		case e_UI_So_New_AutoUI_Setting:
		{
			PAutoUINewSettingPacket pSecondBuffer = new AutoUINewSettingPacket;
			nSize = sizeof(AutoUINewSettingPacket);
			memcpy(pSecondBuffer, m_pBuffer, nSize);
			pPacket = pSecondBuffer;
			break;
		}
#if PRODUCT_LOG_MODE
		case e_UI_SO_ReadMemory:
		{
			ReadMemoryPacket* pNewPacket = new ReadMemoryPacket;
			nSize = sizeof(ReadMemoryPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_UI_SO_WriteMemory:
		{
			WriteMemoryPacket* pNewPacket = new WriteMemoryPacket;
			nSize = sizeof(WriteMemoryPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_UI_SO_HookFunc:
		{
			HookPacket* pNewPacket = new HookPacket;
			nSize = sizeof(HookPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_UI_SO_UnhookFunc:
		{
			UnhookPacket* pNewPacket = new UnhookPacket;
			nSize = sizeof(UnhookPacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
		case e_UI_SO_RunCode:
		{
			RunCodePacket* pNewPacket = new RunCodePacket;
			nSize = sizeof(RunCodePacket);
			memcpy(pNewPacket, m_pBuffer, nSize);
			pPacket = pNewPacket;
			break;
		}
#endif
		default:
			break;
		}
	}

	if (nSize > 0)
	{
		memmove(m_pBuffer, m_pBuffer + nSize, m_dwSeek - nSize);
		m_dwSeek -= nSize;
	}

	return pPacket;
}