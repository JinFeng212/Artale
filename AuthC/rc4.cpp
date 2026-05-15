#include "stdafx.h"
#include "rc4.h"
#include "../common/VMP.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

void RC4Init(s_box box,unsigned char* key,unsigned int length)
{
	_VM_BEGIN_("RC4Init");

	unsigned short i = 0, j = 0;
	unsigned int k = 0,swap = 0;
	
	for (i = 0; i < S_BOX_LENGTH; i++)
	{
		box[i] = i;
	}

	for (i = 0; i < S_BOX_LENGTH; i++)
	{
		j = (box[i] + key[k] + j) % S_BOX_LENGTH;

		swap = box[i];
		box[i] = box[j];
		box[j] = swap;

		k = (++k) % length;
	}

	_VM_END_;
}
void RC4Crypt(s_box box,unsigned char* data,unsigned int length)
{
	_VM_BEGIN_("RC4Crypt");

	unsigned int i = 0, j = 0, k = 0, swap = 0;
	for (i = 0; i < length; i++)
	{
		k = (++k) % S_BOX_LENGTH;
		j = (j + box[k]) % S_BOX_LENGTH;

		//swap box[i] and box[j].
		swap = box[k];
		box[k] = box[j];
		box[j] = swap;

		//XOR with plain byte.
		data[i] ^= box[(box[k] + box[j]) % S_BOX_LENGTH];
	}

	_VM_END_;
}