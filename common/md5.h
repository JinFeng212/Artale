#include <stdlib.h>
#include <string.h>
typedef unsigned int word32;
typedef unsigned int uint32;

typedef struct {
    uint32 h[4];
} MD5_Core_State;

struct MD5Context {
    MD5_Core_State core;
    unsigned char block[64];
    int blkused;
    uint32 lenhi, lenlo;
};

void MD5Init(struct MD5Context *context);
void MD5Update(struct MD5Context *context, unsigned char const *buf, unsigned len);
void MD5Final(unsigned char digest[16], struct MD5Context *context);
void MD5Simple(void const *p, unsigned len, unsigned char output[16]);
void MDPrint(unsigned char digest[16]);
void MD5String(unsigned char digest[16], char* szResult);

// 하드계렬번호가 32길이를 넘을때 MD5해쉬를 취하여 32길이로 맞추는 코드
// char s_ComputerSerial[256] = { 0, };
// char* CAuthority::GetComputerSerialA()
// {
// 	if (!s_ComputerSerial[0])
// 	{
// 		memset(s_ComputerSerial, 0, sizeof(s_ComputerSerial));
// 		CString strSerial = GetComputerSerial();
// 		sprintf(s_ComputerSerial, "%S", strSerial.GetBuffer(0));
// 		if (strlen(s_ComputerSerial) > 31)
// 		{
// 			unsigned char out[16];
// 			MD5Simple(s_ComputerSerial, (unsigned int)strlen(s_ComputerSerial), out);
// 			char szTmp[256]; memset(szTmp, 0, sizeof(szTmp));
// 			MD5String(out, szTmp);
// 			memset(s_ComputerSerial, 0, sizeof(s_ComputerSerial));
// 			strncpy(s_ComputerSerial, szTmp, 256);
// 			s_ComputerSerial[31] = 0;
// 		}
// 	}
// 
// 	return s_ComputerSerial;
// }
