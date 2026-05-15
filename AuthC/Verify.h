#ifndef _VERIFY_H_
#define _VERIFY_H_
#include "../common/VMP.h"
#include <vector>

#pragma warning(disable : 4200)

using namespace std;

const unsigned int MAX_CONFIG_LEN = 1024;
const unsigned int MAX_CONFIG_EX_LEN = 3000;
typedef struct VerifyRequestC_
{
	unsigned char card_number[MAX_CARD_LEN];//卡号
	unsigned char card_password[MAX_CARD_LEN];//卡密
	unsigned char machine_id[MAX_CARD_LEN];//机器码
	unsigned char client_id[MAX_CARD_LEN];//游戏账号信息
	unsigned char client_version[MAX_CARD_LEN];//客户端IP
	unsigned int time_stmap; //请求时间戳
	unsigned int data_len; //附加数据长度
	unsigned int data[0];//附加数据
}VerifyRequestC,*PVerifyRequestC;

//验证结果
enum enumVerifyResult
{
	IDENTIFY_OK = 0, // 验证通过
	IDENTIFY_ENCRYPT = 1, // 加密数据错误
	IDENTIFY_SINGTRUE = 2, // 签名验证错误
	IDENTIFY_TOO_FAST = 3, // 连接过快
	IDENTIFY_ERR_TRIPLE = 4, // 错误三次以上
	IDENTIFY_CARD_EXPIRE = 5, // 卡密已过有效期
	IDENTIFY_CARD_PASS = 6, // 卡密错误
	IDENTIFY_MAC_MISMATCH = 7, // MAC地址不对
	IDENTIFY_MAX_CLIENT = 8, // 超过多开限制
	IDENTIFY_CARD_DENIED = 9, // 卡号被禁用
	IDENTIFY_LOW_VERSION = 16, // 客户端版本过低
};

typedef struct VerifyResultC_
{
	enumVerifyResult verify_result;//验证结果
	unsigned int avilable_time; //有效时间
	unsigned char machine_id[MAX_CARD_LEN];//机器码
	unsigned char client_id[MAX_CARD_LEN];//有效账号
	unsigned int max_client;
	unsigned int data_len;//附加数据长度
	unsigned long next_verify_time;//下次验证的时间，单位s
	unsigned char extra_data[0];//附加数据

}VerifyResultC,*PVerifyResultC;


typedef struct _ReBindMacRequest
{
	unsigned char card_number[MAX_CARD_LEN];//卡号
	unsigned char card_password[MAX_CARD_LEN];//卡密
	unsigned char machine_id[MAX_CARD_LEN];//机器码
	unsigned char result[MAX_CARD_LEN];//重新绑定的结果
}ReBindMacRequest, *PReBindMacRequest;

typedef struct _OutLineRequest
{
	unsigned char card_number[MAX_CARD_LEN];//卡号
	unsigned int window_number;
	unsigned char machine_id[MAX_CARD_LEN];//机器码
}OutLineRequest, *POutLineRequest;

typedef struct _GetConfigRequest
{
	unsigned char card_number[MAX_CARD_LEN];
	unsigned char card_password[MAX_CARD_LEN];
	unsigned int configNo;
	unsigned int real_buffer_count;
	char extra_data[MAX_CONFIG_EX_LEN];
}GetConfigRequest, *PGetConfigRequest;

#define KEY_LENGTH 16
#define MAX_ENCRYPT_LENGTH (1024*10)

//加解密函数定义，需要等长加密
typedef int (_stdcall* pfn_cipher)(unsigned char* pbyBuffer, unsigned int dwSize, unsigned int key_seed);

//初始化verify.dll需要的加密key，加密函数，解密函数
typedef int (WINAPI* pfn_init_verify)(int in_key, pfn_cipher in_encode, int* out_key, void* out_decode, const char* svr_ip);

//请求验证，并返回验证结果，阻塞方式
typedef int (WINAPI* pfn_do_verify_encrypt)(PVerifyRequestC request, unsigned int request_length, PVerifyResultC verify, unsigned int* result_length,bool isCreateWIndow, int window_index, int* ret_window_index);

typedef int (WINAPI* pfn_do_rebind_mac)(PReBindMacRequest request);

typedef int (WINAPI* pfn_decrypt_config_buffer)(BYTE* pbyBuffer, DWORD dwBufLen, BYTE*& pbyDecryptBuffer, DWORD& dwDecryptBufSize);

typedef int (WINAPI* pfn_close_window)(POutLineRequest request);

typedef int (WINAPI* pfn_get_config_buffer)(PGetConfigRequest request);

typedef int (WINAPI* pfn_get_func_address)(DWORD dwRand, DWORD dwKey, DWORD dwFuncId, DWORD* dwRealEnceyptAddr);

//test use
typedef int (WINAPI* pfn_get_all_unclose_window)(const char* cardNo, int* sockArray, int arraySize, int* realSize);

typedef BYTE* (WINAPI* pfn_get_item_buffer)(DWORD dwItemHash, BYTE* buff, DWORD size);

enum PROTECT_DATA_ENCODE_TYPE  //参数和返回值加密算法
{
	PROTECT_DATA_ENCODE_TYPE_0 = 20150214,
	PROTECT_DATA_ENCODE_TYPE_1,
	PROTECT_DATA_ENCODE_TYPE_2,
	PROTECT_DATA_ENCODE_TYPE_3,
	PROTECT_DATA_ENCODE_TYPE_4,
	PROTECT_DATA_ENCODE_TYPE_5,
	PROTECT_DATA_ENCODE_TYPE_6,
	PROTECT_DATA_ENCODE_TYPE_7,
	PROTECT_DATA_ENCODE_TYPE_8,
	PROTECT_DATA_ENCODE_TYPE_9,
};

inline void  EncodeData32(DWORD dwRandKey, PROTECT_DATA_ENCODE_TYPE enmEncodeType, DWORD dwValue, DWORD* pdwResult)
{
	DWORD dwResult = dwValue;

	for (int nIndex = 0; nIndex < 2; nIndex++)
	{
		dwResult += dwRandKey;
		dwResult ^= (DWORD)enmEncodeType;
		dwResult = (DWORD)(dwResult << 27) | (DWORD)(dwResult >> 5);
	}

	if (pdwResult != NULL)
	{
		*pdwResult = dwResult;
	}
}

inline void  DecodeData32(DWORD dwRandKey, PROTECT_DATA_ENCODE_TYPE enmEncodeType, DWORD dwValue, DWORD* pdwResult)
{
	DWORD dwResult = dwValue;

	for (int nIndex = 0; nIndex < 2; nIndex++)
	{
		dwResult = (DWORD)(dwResult >> 27) | (DWORD)(dwResult << 5);
		dwResult ^= (DWORD)enmEncodeType;
		dwResult += (DWORD)(~dwRandKey) + 1;
	}

	if (pdwResult != NULL)
	{
		*pdwResult = dwResult;
	}
}

enum ENUM_FUNC_ID
{
	init_verify_id = 0x1394,
	do_encrypt_verify_id,
	do_rebind_mac_id,
	do_decrypt_config_id,
	do_out_line_id,
	do_get_config_id,
	do_get_item_buff_id
};
#endif