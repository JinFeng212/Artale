#include "stdafx.h"
#include <stdio.h>
#include "VerifyRequest.h"
#include "rc4.h"
#include <time.h>
#include "../common/CryString.h"
#include "../common/VMP.h"
#include "../AutoUI/AutoUI.h"
#include "../AutoUI/AutoUIDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

HMODULE CVerifyRequest::dll_handle = NULL;
pfn_init_verify CVerifyRequest::initAuthc = NULL;
pfn_do_verify_encrypt CVerifyRequest::verifyCheck = NULL;
pfn_cipher CVerifyRequest::outDecode = NULL;
pfn_do_rebind_mac CVerifyRequest::rebindMac = NULL;
pfn_close_window CVerifyRequest::closeAuthWindow = NULL;
pfn_get_config_buffer CVerifyRequest::getConfig = NULL;
pfn_get_func_address CVerifyRequest::getFuncAddress = NULL;
unsigned int CVerifyRequest::config_len = 0;
char* CVerifyRequest::config_buffer = NULL;

CVerifyRequest::CVerifyRequest(void)
{
}

CVerifyRequest::~CVerifyRequest(void)
{
}

bool CVerifyRequest::init_function() {
	_VM_BEGIN_("init_function");
	bool ret = false;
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

		if (initAuthc && verifyCheck && rebindMac
			&& closeAuthWindow && getConfig)
		{
			ret = true;
			break;
		}

		srand((DWORD)time(NULL));
		getFuncAddress = (pfn_get_func_address)GetProcAddress(dll_handle, "g0308");
		if (NULL == getFuncAddress)
		{
			break;
		}

		DWORD rand_no = (DWORD)time(NULL) + rand();

		DWORD real_address = 0;
		DWORD func_id = 0;
		EncodeData32(rand_no, PROTECT_DATA_ENCODE_TYPE_1, init_verify_id, &func_id);
		if (0 != getFuncAddress(rand_no, PROTECT_DATA_ENCODE_TYPE_1, func_id, &real_address))
		{
			break;
		}
		DWORD tmpAddr = 0;
		DecodeData32(rand_no, PROTECT_DATA_ENCODE_TYPE_1, real_address, (DWORD*)&tmpAddr);
		initAuthc = (pfn_init_verify)(tmpAddr^PROTECT_DATA_ENCODE_TYPE_1);

		rand_no++;
		func_id = 0;
		EncodeData32(rand_no, PROTECT_DATA_ENCODE_TYPE_2, do_encrypt_verify_id, &func_id);
		if (0 != getFuncAddress(rand_no, PROTECT_DATA_ENCODE_TYPE_2, func_id, &real_address))
		{
			break;
		}
		tmpAddr = 0;
		DecodeData32(rand_no, PROTECT_DATA_ENCODE_TYPE_2, real_address, (DWORD*)&tmpAddr);
		verifyCheck = (pfn_do_verify_encrypt)(tmpAddr^PROTECT_DATA_ENCODE_TYPE_2);

		rand_no++;
		func_id = 0;
		EncodeData32(rand_no, PROTECT_DATA_ENCODE_TYPE_3, do_rebind_mac_id, &func_id);
		if (0 != getFuncAddress(rand_no, PROTECT_DATA_ENCODE_TYPE_3, func_id, &real_address))
		{
			break;
		}
		tmpAddr = 0;
		DecodeData32(rand_no, PROTECT_DATA_ENCODE_TYPE_3, real_address, (DWORD*)&tmpAddr);
		rebindMac = (pfn_do_rebind_mac)(tmpAddr^PROTECT_DATA_ENCODE_TYPE_3);

		rand_no++;
		func_id = 0;
		EncodeData32(rand_no, PROTECT_DATA_ENCODE_TYPE_5, do_out_line_id, &func_id);
		if (0 != getFuncAddress(rand_no, PROTECT_DATA_ENCODE_TYPE_5, func_id, &real_address))
		{
			break;
		}
		tmpAddr = 0;
		DecodeData32(rand_no, PROTECT_DATA_ENCODE_TYPE_5, real_address, (DWORD*)&tmpAddr);
		closeAuthWindow = (pfn_close_window)(tmpAddr^PROTECT_DATA_ENCODE_TYPE_5);

		rand_no++;
		func_id = 0;
		EncodeData32(rand_no, PROTECT_DATA_ENCODE_TYPE_6, do_get_config_id, &func_id);
		if (0 != getFuncAddress(rand_no, PROTECT_DATA_ENCODE_TYPE_6, func_id, &real_address))
		{
			break;
		}
		tmpAddr = 0;
		DecodeData32(rand_no, PROTECT_DATA_ENCODE_TYPE_6, real_address, (DWORD*)&tmpAddr);
		getConfig = (pfn_get_config_buffer)(tmpAddr^PROTECT_DATA_ENCODE_TYPE_6);
		ret = true;

	} while (false);
	return ret;
	_VM_END_;
}


int _stdcall CVerifyRequest::encode(unsigned char* in_buffer, unsigned int in_size, unsigned int key_seed)
{
	_VM_BEGIN_("encode");
	if (in_size > MAX_ENCRYPT_LENGTH || in_buffer == NULL)
	{
		return 1;
	}

	unsigned char* out_buf = new unsigned char[in_size];
	memcpy(out_buf, in_buffer, in_size);

	//生成key
	unsigned char key[KEY_LENGTH + 1] = { 0 };
	_snprintf_s((char*)key, sizeof(key), sizeof(key) - 1, "%08x%08x", key_seed, in_size);

	//等长加解密
	s_box box;
	RC4Init(box, key, KEY_LENGTH);
	RC4Crypt(box, out_buf, in_size);
	memcpy(in_buffer, out_buf, in_size);
	delete out_buf;
	return 0;
	_VM_END_;
}

int CVerifyRequest::sendRequest(bool bIsCreate, int window_index, int& ret_window_index, const char* card_number, const char* card_password, const char* client_id, const char* machine_id,
	unsigned int& verify_result, unsigned int& next_verify_time, unsigned int& remain_time, int& nMaxClientNum, const char* szVersion)
{
	_VM_BEGIN_("sendRequest");
	PVerifyRequestC request = NULL;
	PVerifyResultC response = NULL;
	int errcode = ERROR_SUCCESS;

	if (initAuthc == NULL || verifyCheck == NULL)
	{
		errcode = 2;
		goto L_EXIT;
}
	pfn_init_verify init_verify = (pfn_init_verify)((DWORD)initAuthc^PROTECT_DATA_ENCODE_TYPE_1);
	pfn_do_verify_encrypt verify_check = (pfn_do_verify_encrypt)((DWORD)verifyCheck^PROTECT_DATA_ENCODE_TYPE_2);

	// must set ip
	int key_in = rand();
	int key_out = 0;
	int ret = 0;
	init_verify(key_in, (pfn_cipher)CVerifyRequest::encode, &key_out, &CVerifyRequest::outDecode, theMainDlg->m_szAuthServerIP);
	if (ret != 0)
	{
		errcode = 3;
		goto L_EXIT;
	}

	request = new VerifyRequestC;
	response = new VerifyResultC;
	memset(request, 0, sizeof(VerifyRequestC));
	memset(response, 0, sizeof(VerifyResultC));

	strncpy_s((char*)request->card_number, _countof(request->card_number), card_number, strlen(card_number));
	strncpy_s((char*)request->card_password, _countof(request->card_password), card_password, strlen(card_password));
	strncpy_s((char*)request->client_id, _countof(request->client_id), client_id, strlen(client_id));
	strncpy_s((char*)request->machine_id, _countof(request->machine_id), machine_id, strlen(machine_id));
	strncpy_s((char*)request->client_version, _countof(request->client_version), szVersion, strlen(szVersion));

	encode((unsigned char*)request, sizeof(VerifyRequestC), key_in);

	unsigned int out_len = sizeof(VerifyResultC);//不能为空
	int ret_index = 0;
	ret = verify_check(request, sizeof(VerifyRequestC), response, &out_len, bIsCreate, window_index, &ret_index);
	if (ret != 0)
	{
		errcode = ret;
		goto L_EXIT;
	}

	outDecode((unsigned char*)response, out_len, key_out);

	//返回值赋值
	verify_result = (unsigned int)response->verify_result;
	next_verify_time = response->next_verify_time;
	remain_time = response->avilable_time;
	nMaxClientNum = response->max_client;

	if (bIsCreate && verify_result == ERROR_SUCCESS)
	{
		ret_window_index = ret_index;
	}
L_EXIT:
	if (request != NULL)
		delete request;
	if (response != NULL)
		delete response;

	return errcode;
	_VM_END_;
}

int CVerifyRequest::CreateVerifyRequest(int window_index, int& ret_window_index, const char* card_number, const char* card_password, const char* client_id, const char* machine_id,
	unsigned int& verify_result, unsigned int& next_verify_time, unsigned int& remain_time, int& nMaxClientNum, const char* szVersionNo) {
	_VM_BEGIN_("CreateVerifyRequest");
	int ret = sendRequest(true, window_index, ret_window_index, card_number, card_password, client_id, machine_id, verify_result, next_verify_time, remain_time, nMaxClientNum, szVersionNo);
	if (ret == ERROR_SUCCESS && verify_result == IDENTIFY_OK)
	{
		if (NULL == config_buffer)
		{
			config_buffer = new char[MAX_CONFIG_EX_LEN];
			do 
			{
				memset(config_buffer, 0, MAX_CONFIG_EX_LEN);
				ret = getConfigBuffer(0, config_buffer, MAX_CONFIG_EX_LEN, config_len, card_number, card_password);
#if PRODUCT_LOG_MODE
				theMainDlg->AddUILog(-1, _T("[LogTest]Try to get config buffer(%d) Len (%d)"), window_index, config_len);
#endif
				Sleep(2000);
			} while (ret != ERROR_SUCCESS || config_len == 0);
// 			if (ret != ERROR_SUCCESS)
// 			{
// 				gCryString(GD_STR_GET_CONFIG_FAIL);
// 				theMainDlg->AddUILog(-1, (LPCTSTR)g_strGD_STR_GET_CONFIG_FAIL, ret);
// 			}
		}
	}
	return ret;
	_VM_END_;
}

void CVerifyRequest::InitializeConfigBuffer()
{
	if (config_buffer)
	{
		delete[] config_buffer;
		config_buffer = NULL;
		config_len = 0;
	}
}

int CVerifyRequest::RebindThisDevice(const char* card_number, const char* card_password, const char* machine_id, unsigned char* result, unsigned int& result_length)
{
	_VM_BEGIN_("RebindThisDevice");
	int errcode = ERROR_SUCCESS;
	int count = 0;

	if (initAuthc == NULL || rebindMac == NULL)
	{
		errcode = 2;
		goto L_EXIT;
	}
	//only set svr_ip.
	int key_in = rand();
	int key_out = 0;
	pfn_init_verify init_verify = (pfn_init_verify)((DWORD)initAuthc^PROTECT_DATA_ENCODE_TYPE_1);
	pfn_do_rebind_mac rebind_mac = (pfn_do_rebind_mac)((DWORD)rebindMac^PROTECT_DATA_ENCODE_TYPE_3);

	int ret = init_verify(key_in, (pfn_cipher)CVerifyRequest::encode, &key_out, &CVerifyRequest::outDecode, theMainDlg->m_szAuthServerIP);
	if (ret != 0)
	{
		errcode = 3;
		goto L_EXIT;
	}

	ReBindMacRequest request;
	memset(&request, 0, sizeof(ReBindMacRequest));

	strncpy_s((char*)request.card_number, _countof(request.card_number), card_number, strlen(card_number));
	strncpy_s((char*)request.card_password, _countof(request.card_password), card_password, strlen(card_password));
	strncpy_s((char*)request.machine_id, _countof(request.machine_id), machine_id, strlen(machine_id));

	ret = rebind_mac(&request);
	if (ret != 0)
	{
		errcode = 4;
		goto L_EXIT;
	}

	if (result_length < strlen((char*)request.result))
	{
		errcode = 5;
		goto L_EXIT;
	}

	strncpy_s((char*)result, result_length, (char*)request.result, strlen((char*)request.result));
	result_length = strlen((char*)request.result);

L_EXIT:

	return errcode;
	_VM_END_;
}

int CVerifyRequest::CloseCreatedAuthWindow(DWORD dwWindowIdx, char* szCardNumber, char* szMac)
{
	_VM_BEGIN_("CloseCreatedAuthWindow");
	int errcode = 0;

	OutLineRequest stOutLineRequest;
	memset(&stOutLineRequest, 0, sizeof(OutLineRequest));

	strcpy((char*)stOutLineRequest.card_number, szCardNumber);
	strcpy((char*)stOutLineRequest.machine_id, szMac);
	stOutLineRequest.window_number = dwWindowIdx;

	do
	{
		//only set svr_ip.
		int key_in = rand();
		int key_out = 0;
		pfn_init_verify init_verify = (pfn_init_verify)((DWORD)initAuthc^PROTECT_DATA_ENCODE_TYPE_1);
		pfn_close_window close_window = (pfn_close_window)((DWORD)closeAuthWindow^PROTECT_DATA_ENCODE_TYPE_5);
		int ret = init_verify(key_in, (pfn_cipher)CVerifyRequest::encode, &key_out, &CVerifyRequest::outDecode, theMainDlg->m_szAuthServerIP);
		if (ret != 0)
		{
			errcode = 3;
			break;
		}

		errcode = close_window(&stOutLineRequest);
	} while (false);
	return errcode;
	_VM_END_;
}

char* CVerifyRequest::get_config_buffer() {
	return config_buffer;
}

unsigned int CVerifyRequest::get_config_len() {
	return config_len;
}

int CVerifyRequest::getConfigBuffer(int configNo, char* buffer, unsigned int buff_len, unsigned int& real_buffer_len, const char* szCardNo, const char* szPwd)
{
	_VM_BEGIN_("getConfigBuffer");
	int errcode = ERROR_SUCCESS;
	int count = 0;
	do
	{
		if (initAuthc == NULL || getConfig == NULL)
		{
			errcode = 7;
			break;
		}

		pfn_init_verify init_verify = (pfn_init_verify)((DWORD)initAuthc^PROTECT_DATA_ENCODE_TYPE_1);
		pfn_get_config_buffer get_config = (pfn_get_config_buffer)((DWORD)getConfig^PROTECT_DATA_ENCODE_TYPE_6);

		//only set svr_ip.
		int key_in = rand();
		int key_out = 0;
		int ret = init_verify(key_in, (pfn_cipher)CVerifyRequest::encode, &key_out, &CVerifyRequest::outDecode, theMainDlg->m_szAuthServerIP);
		if (ret != 0)
		{
			errcode = 8;
			break;
		}

		if (get_config == NULL)
		{
			errcode = 9;
			break;
		}

		GetConfigRequest request;
		memset(&request, 0, sizeof(GetConfigRequest));

		strncpy_s((char*)request.card_number, _countof(request.card_number), szCardNo, strlen(szCardNo));
		strncpy_s((char*)request.card_password, _countof(request.card_password), szPwd, strlen(szPwd));
		request.configNo = configNo;

		ret = get_config(&request);
		if (ret != 0)
		{
			errcode = 10;
			break;
		}

		if (buff_len < request.real_buffer_count)
		{
			errcode = 11;
			break;
		}

		memcpy(buffer, request.extra_data, request.real_buffer_count);
		real_buffer_len = request.real_buffer_count;
	} while (false);


	return errcode;
	_VM_END_;
}

int CVerifyRequest::get_all_unclose_window(const char* cardNo, std::vector<int>& vecWindows) {

	_VM_BEGIN_("get_all_unclose_window");
	CString strSecretDir = GetAppFolderPath();
	gCryString(GD_STR_AUTH_ENGINE_FILE_UNICODE);
	CString strEngineFile = g_strGD_STR_AUTH_ENGINE_FILE_UNICODE;
	CString strFileName = strSecretDir + strEngineFile;
	HMODULE dll_handle = LoadLibrary(strFileName);

	pfn_get_all_unclose_window pfn = (pfn_get_all_unclose_window)::GetProcAddress(dll_handle, "f0313");
	if (pfn == NULL)
	{
		return 1;
	}

	int windowsArray[30] = { 0 };
	int windows_size = 0;
	int ret = pfn(cardNo, (int*)&windowsArray, 30, &windows_size);
	if (0 == ret && windows_size > 0)
	{
		for (int i = 0; i < windows_size; i++)
		{
			vecWindows.push_back(windowsArray[i]);
		}
	}
	return ret;
	_VM_END_;
}

int CVerifyRequest::get_all_svr_cleint_window(const char* cardNo, std::vector<int>& vecWindows) {

	_VM_BEGIN_("get_all_svr_cleint_window");
	CString strSecretDir = GetAppFolderPath();
	gCryString(GD_STR_AUTH_ENGINE_FILE_UNICODE);
	CString strEngineFile = g_strGD_STR_AUTH_ENGINE_FILE_UNICODE;
	CString strFileName = strSecretDir + strEngineFile;
	HMODULE dll_handle = LoadLibrary(strFileName);
	pfn_get_all_unclose_window pfn = (pfn_get_all_unclose_window)::GetProcAddress(dll_handle, "h0315");
	if (pfn == NULL)
	{
		return 1;
	}

	int windowsArray[30] = { 0 };
	int windows_size = 0;
	int ret = pfn(cardNo, (int*)&windowsArray, 30, &windows_size);
	if (0 == ret && windows_size > 0)
	{
		for (int i = 0; i < windows_size; i++)
		{
			vecWindows.push_back(windowsArray[i]);
		}
	}
	return ret;
	_VM_END_;
}