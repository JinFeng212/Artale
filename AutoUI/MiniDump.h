#pragma once
#include <iostream>
#include <windows.h>
#include <tchar.h>

class CMiniDump
{
public:
	static BOOL Begin(VOID);
	static BOOL End(VOID);
};