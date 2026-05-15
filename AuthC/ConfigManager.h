#ifndef _CONFIG_MANAGER_H_
#define _CONFIG_MANAGER_H_

#include <windows.h>
#include <stdio.h>
#include "Verify.h"
#include <time.h>
#include "../common/CryString.h"
/*
2019-05-22 00:16:06|2924|10016|INFO |get_keyinfo_response|key item: itemName:1668466079,key:1551981557,rand1:64,rand2:368,result:16,encrypt_buffer:240
2019-05-22 00:16:06|2924|10016|INFO |get_keyinfo_response|key item: itemName:2106779178,key:1552002167,rand1:408,rand2:360,result:224,encrypt_buffer:424
2019-05-22 00:16:06|2924|10016|INFO |get_keyinfo_response|key item: itemName:164262555,key:1551980173,rand1:264,rand2:48,result:328,encrypt_buffer:152
2019-05-22 00:16:06|2924|10016|INFO |get_keyinfo_response|key item: itemName:1737214751,key:1551994974,rand1:488,rand2:272,result:304,encrypt_buffer:128
2019-05-22 00:16:06|2924|10016|INFO |get_keyinfo_response|key item: itemName:983953225,key:1551982720,rand1:312,rand2:392,result:416,encrypt_buffer:440
2019-05-22 00:16:06|2924|10016|INFO |get_keyinfo_response|key item: itemName:502168555,key:1552004583,rand1:376,rand2:176,result:192,encrypt_buffer:232
2019-05-22 00:16:06|2924|10016|INFO |get_keyinfo_response|key item: itemName:1681581143,key:1551980189,rand1:56,rand2:144,result:400,encrypt_buffer:336
2019-05-22 00:16:06|2924|10016|INFO |get_keyinfo_response|key item: itemName:327859669,key:1551979880,rand1:136,rand2:216,result:104,encrypt_buffer:448
2019-05-22 00:16:06|2924|10016|INFO |get_keyinfo_response|key item: itemName:255573635,key:1551974835,rand1:88,rand2:120,result:296,encrypt_buffer:168
2019-05-22 00:16:06|2924|10016|INFO |get_keyinfo_response|key item: itemName:1066347269,key:1551974402,rand1:472,rand2:72,result:32,encrypt_buffer:248
*/

#define GD_LIB_IL2CPP_CHECKSUM_RESULT 1668466079
#define GD_LIB_NGSM_CHECKSUM_RESULT 2106779178
#define ADDR_FUNC_GAME_THREAD 164262555
#define ADDR_FUNC_LOGIN_BY_TOUCH 1737214751
#define ADDR_FUNC_LOGIN_START_GAME 983953225
#define ADDR_FUNC_GET_AUTOPLAY_POPUP 502168555
#define ADDR_FUNC_GET_BATTLER 1681581143
#define ADDR_FUNC_OBJECT_STAIC_GET_CONTAINER 327859669
#define ADDR_FUNC_OBJECT_CONTAINER_GET_ENUMERATOR 255573635
#define ADDR_FUNC_PLAYER_GET_PARTY 1066347269

class ConfigManager
{
public:

	static inline BOOL InitDynamicConfigFromBuffer(const char* pszMemFile, int nLength)
	{
		BOOL ret = FALSE;
		do
		{
			CString strSecretDir = GetAppFolderPath();
			gCryString(GD_STR_AUTH_ENGINE_FILE_UNICODE);
			CString strEngineFile = g_strGD_STR_AUTH_ENGINE_FILE_UNICODE;
			CString strFileName = strSecretDir + strEngineFile;
			HMODULE dll_handle = LoadLibrary(strFileName);
			if (NULL == dll_handle)
			{
				break;
			}

			pfn_get_func_address getFuncAddress = (pfn_get_func_address)GetProcAddress(dll_handle, "g0308");
			if (getFuncAddress == NULL)
			{
				break;
			}

			DWORD rand_no = (DWORD)time(NULL) + rand();
			DWORD real_address = 0;
			DWORD func_id = 0;
			EncodeData32(rand_no, PROTECT_DATA_ENCODE_TYPE_0, do_decrypt_config_id, &func_id);
			if (0 != getFuncAddress(rand_no, PROTECT_DATA_ENCODE_TYPE_0, func_id, &real_address))
			{
				break;
			}
			DecodeData32(rand_no, PROTECT_DATA_ENCODE_TYPE_0, real_address, (DWORD*)&m_decryptFunc);

			BYTE* pbyBuffer = NULL;
			DWORD dwBufLen = 0;
			if (0 != m_decryptFunc((BYTE*)pszMemFile,nLength,pbyBuffer,dwBufLen))
			{
				break;
			}
			m_pbyConfigBuffer = pbyBuffer;
			m_dwSize = dwBufLen;
			ret = TRUE;
		} while (FALSE);
		return ret;
	}

	static inline BOOL getItemBuffer(unsigned int itemHash, BYTE* itemBuff, DWORD dwBufSize)
	{
		return FALSE;
	}

	static inline void FreeDynamicConfig()
	{
		if (m_pbyConfigBuffer != NULL)
		{
			delete[] m_pbyConfigBuffer;
			m_pbyConfigBuffer = NULL;
			m_dwSize = 0;
		}
	}
	static inline BOOL GetDynConfigDWORD_ShellCfg_GD_LIB_IL2CPP_CHECKSUM_RESULT(DWORD& dwRet)
	{
		if(m_pbyConfigBuffer != NULL)
		{
			DWORD dwRand1 = *(DWORD*)(m_pbyConfigBuffer + 64);
			DWORD dwRand2 = *(DWORD*)(m_pbyConfigBuffer + 368);
			DWORD dwResult = *(DWORD*)(m_pbyConfigBuffer + 16); 
			DWORD dwEncryptValue = *(DWORD*)(m_pbyConfigBuffer+ 240); 
			DWORD dwDecryptValue = 0;
			if((dwRand1 ^ dwRand2) == dwResult)
			{
				dwDecryptValue = dwEncryptValue ^ 0x3D880534;
				dwDecryptValue ^= 0x2B90CE84;
				dwDecryptValue += 0x8BFBB67E;
				dwDecryptValue += 0x23146652;
				dwRet = dwDecryptValue;
				return TRUE;
			}
		}
		return FALSE;
	}


	static inline BOOL GetDynConfigDWORD_ShellCfg_GD_LIB_NGSM_CHECKSUM_RESULT(DWORD& dwRet)
	{
		if(m_pbyConfigBuffer != NULL)
		{
			DWORD dwRand1 = *(DWORD*)(m_pbyConfigBuffer + 408) ;
			DWORD dwRand2 = *(DWORD*)(m_pbyConfigBuffer + 360);
			DWORD dwResult = *(DWORD*)(m_pbyConfigBuffer + 224);
			DWORD dwEncryptValue = *(DWORD*)(m_pbyConfigBuffer+ 424) ;
			DWORD dwDecryptValue = 0;
			if(dwRand1 + dwRand2 == dwResult)
			{
				dwDecryptValue = dwEncryptValue ^ 0x53A01253;
				dwDecryptValue ^= 0xAE2F980E;
				dwDecryptValue += 0x68EAB36E;
				dwDecryptValue += 0x48184DB5;
				dwRet = dwDecryptValue;
				return TRUE;
			}
		}
		return FALSE;
	}


	static inline BOOL GetDynConfigDWORD_ShellCfg_ADDR_FUNC_GAME_THREAD(DWORD& dwRet)
	{
		if(m_pbyConfigBuffer != NULL)
		{
			DWORD dwRand1 = *(DWORD*)(m_pbyConfigBuffer + 264) ;
			DWORD dwRand2 = *(DWORD*)(m_pbyConfigBuffer + 48) ;
			DWORD dwResult = *(DWORD*)(m_pbyConfigBuffer + 328) ;
			DWORD dwEncryptValue = *(DWORD*)(m_pbyConfigBuffer+ 152) ;
			DWORD dwDecryptValue = 0;
			if(dwRand1 - dwRand2 == dwResult)
			{
				dwDecryptValue = dwEncryptValue ^ 0xE84F1AE8;
				dwDecryptValue ^= 0x28C3DD0C;
				dwDecryptValue += 0x9895B654;
				dwDecryptValue += 0x62EA2947;
				dwRet = dwDecryptValue;
				return TRUE;
			}
		}
		return FALSE;
	}


	static inline BOOL GetDynConfigDWORD_ShellCfg_ADDR_FUNC_LOGIN_BY_TOUCH(DWORD& dwRet)
	{
		if(m_pbyConfigBuffer != NULL)
		{
			DWORD dwRand1 = *(DWORD*)(m_pbyConfigBuffer + 488) ;
			DWORD dwRand2 = *(DWORD*)(m_pbyConfigBuffer + 272) ;
			DWORD dwResult = *(DWORD*)(m_pbyConfigBuffer + 304) ;
			DWORD dwEncryptValue = *(DWORD*)(m_pbyConfigBuffer+ 128) ;
			DWORD dwDecryptValue = 0;
			if((dwRand1 & dwRand2) == dwResult)
			{
				dwDecryptValue = dwEncryptValue ^ 0xC3CBF086;
				dwDecryptValue ^= 0xFC26112F;
				dwDecryptValue += 0x0C67D2A0;
				dwDecryptValue += 0x567FD3FB;
				dwRet = dwDecryptValue;
				return TRUE;
			}
		}
		return FALSE;
	}


	static inline BOOL GetDynConfigDWORD_ShellCfg_ADDR_FUNC_LOGIN_START_GAME(DWORD& dwRet)
	{
		if(m_pbyConfigBuffer != NULL)
		{
			DWORD dwRand1 = *(DWORD*)(m_pbyConfigBuffer + 312) ;
			DWORD dwRand2 = *(DWORD*)(m_pbyConfigBuffer + 392);
			DWORD dwResult = *(DWORD*)(m_pbyConfigBuffer + 416) ;
			DWORD dwEncryptValue = *(DWORD*)(m_pbyConfigBuffer+ 440) ;
			DWORD dwDecryptValue = 0;
			if(dwRand1 * dwRand2 == dwResult)
			{
				dwDecryptValue = dwEncryptValue ^ 0x9F8E34B3;
				dwDecryptValue ^= 0x0E848956;
				dwDecryptValue += 0xC51EBD1A;
				dwDecryptValue += 0x29CBCA38;
				dwRet = dwDecryptValue;
				return TRUE;
			}
		}
		return FALSE;
	}


	static inline BOOL GetDynConfigDWORD_ShellCfg_ADDR_FUNC_GET_AUTOPLAY_POPUP(DWORD& dwRet)
	{
		if(m_pbyConfigBuffer != NULL)
		{
			DWORD dwRand1 = *(DWORD*)(m_pbyConfigBuffer + 376) ;
			DWORD dwRand2 = *(DWORD*)(m_pbyConfigBuffer + 176) ;
			DWORD dwResult = *(DWORD*)(m_pbyConfigBuffer + 192) ;
			DWORD dwEncryptValue = *(DWORD*)(m_pbyConfigBuffer+ 232) ;
			DWORD dwDecryptValue = 0;
			if(dwRand1 % dwRand2 == dwResult)
			{
				dwDecryptValue = dwEncryptValue ^ 0x0D96B11B;
				dwDecryptValue ^= 0xDF7EDB8E;
				dwDecryptValue += 0xF67B4A8D;
				dwDecryptValue += 0x146F033F;
				dwRet = dwDecryptValue;
				return TRUE;
			}
		}
		return FALSE;
	}


	static inline BOOL GetDynConfigDWORD_ShellCfg_ADDR_FUNC_GET_BATTLER(DWORD& dwRet)
	{
		if(m_pbyConfigBuffer != NULL)
		{
			DWORD dwRand1 = *(DWORD*)(m_pbyConfigBuffer + 56) ;
			DWORD dwRand2 = *(DWORD*)(m_pbyConfigBuffer + 144) ;
			DWORD dwResult = *(DWORD*)(m_pbyConfigBuffer + 400) ;
			DWORD dwEncryptValue = *(DWORD*)(m_pbyConfigBuffer+ 336);
			DWORD dwDecryptValue = 0;
			if((dwRand1 ^ dwRand2) == dwResult)
			{
				dwDecryptValue = dwEncryptValue ^ 0x782D2D66;
				dwDecryptValue ^= 0xF7A1735C;
				dwDecryptValue += 0xF0EB2B4C;
				dwDecryptValue += 0x3D6FAA25;
				dwRet = dwDecryptValue;
				return TRUE;
			}
		}
		return FALSE;
	}


	static inline BOOL GetDynConfigDWORD_ShellCfg_ADDR_FUNC_OBJECT_STAIC_GET_CONTAINER(DWORD& dwRet)
	{
		if(m_pbyConfigBuffer != NULL)
		{
			DWORD dwRand1 = *(DWORD*)(m_pbyConfigBuffer +136 ) ;
			DWORD dwRand2 = *(DWORD*)(m_pbyConfigBuffer + 216) ;
			DWORD dwResult = *(DWORD*)(m_pbyConfigBuffer + 104) ;
			DWORD dwEncryptValue = *(DWORD*)(m_pbyConfigBuffer+ 448);
			DWORD dwDecryptValue = 0;
			if(dwRand1 - 2*dwRand2 == dwResult)
			{
				dwDecryptValue = dwEncryptValue ^ 0x454996DB;
				dwDecryptValue ^= 0x801EBEEA;
				dwDecryptValue += 0x80D5C388;
				dwDecryptValue += 0xF2CEE343;
				dwRet = dwDecryptValue;
				return TRUE;
			}
		}
		return FALSE;
	}


	static inline BOOL GetDynConfigDWORD_ShellCfg_ADDR_FUNC_OBJECT_CONTAINER_GET_ENUMERATOR(DWORD& dwRet)
	{
		if(m_pbyConfigBuffer != NULL)
		{
			DWORD dwRand1 = *(DWORD*)(m_pbyConfigBuffer + 88);
			DWORD dwRand2 = *(DWORD*)(m_pbyConfigBuffer + 120) ;
			DWORD dwResult = *(DWORD*)(m_pbyConfigBuffer + 296) ;
			DWORD dwEncryptValue = *(DWORD*)(m_pbyConfigBuffer+ 168) ;
			DWORD dwDecryptValue = 0;
			if(dwRand1 % dwRand2 == dwResult)
			{
				dwDecryptValue = dwEncryptValue ^ 0x4DA09C05;
				dwDecryptValue ^= 0x1F2D81E7;
				dwDecryptValue += 0xF4F60637;
				dwDecryptValue += 0x9FE5A1E5;
				dwRet = dwDecryptValue;
				return TRUE;
			}
		}
		return FALSE;
	}


	static inline BOOL GetDynConfigDWORD_ShellCfg_ADDR_FUNC_PLAYER_GET_PARTY(DWORD& dwRet)
	{
		if(m_pbyConfigBuffer != NULL)
		{
			DWORD dwRand1 = *(DWORD*)(m_pbyConfigBuffer + 472) ;
			DWORD dwRand2 = *(DWORD*)(m_pbyConfigBuffer + 72) ;
			DWORD dwResult = *(DWORD*)(m_pbyConfigBuffer + 32) ;
			DWORD dwEncryptValue = *(DWORD*)(m_pbyConfigBuffer+ 248) ;
			DWORD dwDecryptValue = 0;
			if(dwRand1 + dwRand2 == dwResult)
			{
				dwDecryptValue = dwEncryptValue ^ 0x68FFAFDA;
				dwDecryptValue ^= 0x79C05033;
				dwDecryptValue += 0x3151C96A;
				dwDecryptValue += 0x53F71B90;
				dwRet = dwDecryptValue;
				return TRUE;
			}
		}
		return FALSE;
	}




private:
  static BYTE* m_pbyConfigBuffer;
  static DWORD m_dwSize;
  static pfn_decrypt_config_buffer m_decryptFunc;
  static pfn_get_item_buffer m_getItemBuff;

};


#endif

