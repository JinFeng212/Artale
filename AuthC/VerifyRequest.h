#pragma once
#include "winsock2.h"
#include "windows.h"
#include "Verify.h"

class CVerifyRequest
{
public:
	CVerifyRequest(void);
	~CVerifyRequest(void);
	static bool init_function();
	int sendRequest(bool bIsCreate, int window_index, int& ret_window_index, const char* card_number, const char* card_password, const char* client_id, const char* machine_id,
		unsigned int& result, unsigned int& next_verify_time, unsigned int& remain_time, int& nMaxClientNum, const char* szVersion);
	__declspec(noinline) int CreateVerifyRequest(int window_index, int& ret_window_index, const char* card_number, const char* card_password, const char* client_id, const char* machine_id, unsigned int& verify_result, unsigned int& next_verify_time, unsigned int& remain_time, int& nMaxClientNum, const char* szVersionNo);
	static void InitializeConfigBuffer();
	int RebindThisDevice(const char* card_number, const char* card_password, const char* machine_id, unsigned char* result, unsigned int& result_length);
	int CloseCreatedAuthWindow(DWORD dwWindowIdx, char* szCardNumber, char* szMac);
	int getConfigBuffer(int configNo, char* buffer, unsigned int buff_len, unsigned int& real_buffer_len, const char* szCardNo, const char* szPwd);
	__declspec(noinline) virtual int get_all_unclose_window(const char* cardNo, std::vector<int>& vecWindows);
	__declspec(noinline) virtual int get_all_svr_cleint_window(const char* cardNo, std::vector<int>& vecWindows);
public:
	static int _stdcall encode(unsigned char* in_buffer, unsigned int in_size, unsigned int key_seed);
	static char* get_config_buffer();
	static unsigned int get_config_len();
public:
	static HMODULE dll_handle;
	static pfn_init_verify initAuthc;
	static pfn_do_verify_encrypt verifyCheck;
	static pfn_cipher outDecode;
	static pfn_do_rebind_mac rebindMac;
	static pfn_close_window closeAuthWindow;
	static pfn_get_config_buffer getConfig;
	static pfn_get_func_address getFuncAddress;
	static char* config_buffer;
	static unsigned int config_len;
};

