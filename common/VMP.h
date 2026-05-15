#pragma once
#include "config.h"

//#ifdef _PRODUCT
#if 0
#include "..\\Packer\\VMP\\Include\\C\\VMProtectSDK.h"

#define		_VM_BEGIN_(MARK)		VMProtectBegin(MARK);
#define		_VM_END_				VMProtectEnd();
#else
#define		_VM_BEGIN_(MARK)
#define		_VM_END_
#endif