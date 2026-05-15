#include "stdafx.h"
#include "ConfigManager.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

BYTE* ConfigManager::m_pbyConfigBuffer = NULL;
DWORD ConfigManager::m_dwSize = 0;
pfn_decrypt_config_buffer ConfigManager::m_decryptFunc = NULL;
pfn_get_item_buffer ConfigManager::m_getItemBuff = NULL;