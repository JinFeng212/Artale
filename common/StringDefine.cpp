#include "stdafx.h"
#include "config.h"
#include "StringDefine.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

__declspec(naked, noinline)
void	GD_STR_CANT_CONNECT_SERVER()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcd}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x76}; __asm {__emit 0xa2}; __asm {__emit 0x4d}; __asm {__emit 0xac};
	__asm {__emit 0x68}; __asm {__emit 0x9}; __asm {__emit 0x93}; __asm {__emit 0x16}; __asm {__emit 0x80};
	__asm {__emit 0x7e}; __asm {__emit 0x48}; __asm {__emit 0x3f}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_MULTI_INPUTABLE_CARD()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc9}; __asm {__emit 0x9a};
	__asm {__emit 0x51}; __asm {__emit 0x21}; __asm {__emit 0xb6}; __asm {__emit 0x2a}; __asm {__emit 0x22};
	__asm {__emit 0x25}; __asm {__emit 0xb2}; __asm {__emit 0x2e}; __asm {__emit 0x38}; __asm {__emit 0x39};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHECK_IP_URL()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xd9}; __asm {__emit 0x9a};
	__asm {__emit 0x7e}; __asm {__emit 0x64}; __asm {__emit 0xf0}; __asm {__emit 0x69}; __asm {__emit 0x2c};
	__asm {__emit 0x3f}; __asm {__emit 0xab}; __asm {__emit 0x7a}; __asm {__emit 0x7e}; __asm {__emit 0x75};
	__asm {__emit 0xe7}; __asm {__emit 0x72}; __asm {__emit 0x7f}; __asm {__emit 0x60}; __asm {__emit 0xaa};
	__asm {__emit 0x7d}; __asm {__emit 0x6f}; __asm {__emit 0x7e}; __asm {__emit 0xe0}; __asm {__emit 0x77};
	__asm {__emit 0x65}; __asm {__emit 0x3e}; __asm {__emit 0xeb}; __asm {__emit 0x6b}; __asm {__emit 0x67};
	__asm {__emit 0x2f}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_EXTERNAL_IP_TITLE_PARSER()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xda}; __asm {__emit 0x9a};
	__asm {__emit 0x2a}; __asm {__emit 0x72}; __asm {__emit 0xeb}; __asm {__emit 0x7d}; __asm {__emit 0x6f};
	__asm {__emit 0x2e}; __asm {__emit 0xc7}; __asm {__emit 0x6c}; __asm {__emit 0x64}; __asm {__emit 0x62};
	__asm {__emit 0xe1}; __asm {__emit 0x77}; __asm {__emit 0x62}; __asm {__emit 0x30}; __asm {__emit 0xcd};
	__asm {__emit 0x49}; __asm {__emit 0x36}; __asm {__emit 0x51}; __asm {__emit 0xe0}; __asm {__emit 0x7d};
	__asm {__emit 0x64}; __asm {__emit 0x75}; __asm {__emit 0xf7}; __asm {__emit 0x6a}; __asm {__emit 0x3a};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_SETTING_FILE_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xd5}; __asm {__emit 0x9a};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xaa};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x69}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_DEFAULT_SETTING_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcd}; __asm {__emit 0x9a};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x70};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_SETTING_DIRECTORY_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcd}; __asm {__emit 0x9a};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x67}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_NPSNSPREF_FILE_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xd9}; __asm {__emit 0x9a};
	__asm {__emit 0x58}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x45};
	__asm {__emit 0x10}; __asm {__emit 0xca}; __asm {__emit 0x19}; __asm {__emit 0x45}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x70}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x6c};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GAME_ID_FILE_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcf}; __asm {__emit 0x9a};
	__asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x6d}; __asm {__emit 0x0};
	__asm {__emit 0x6c}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GUEST_SETTING_FILE_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xe3}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xdb}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x0};
	__asm {__emit 0x74}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_PROGRAM_MUTEX_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xe3}; __asm {__emit 0x9a};
	__asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xc5}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xc8}; __asm {__emit 0x19}; __asm {__emit 0x53}; __asm {__emit 0x10};
	__asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd6};
	__asm {__emit 0x19}; __asm {__emit 0x59}; __asm {__emit 0x10}; __asm {__emit 0xdb}; __asm {__emit 0x19};
	__asm {__emit 0x51}; __asm {__emit 0x10}; __asm {__emit 0xc8}; __asm {__emit 0x19}; __asm {__emit 0x59};
	__asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x41}; __asm {__emit 0x0};
	__asm {__emit 0x4c}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_MAPLE_ACTIVITY_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x47}; __asm {__emit 0x9a};
	__asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe3};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xaa};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xaa};
	__asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xfd};
	__asm {__emit 0x19}; __asm {__emit 0x57}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x0};
	__asm {__emit 0x79}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_MAPLE_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xed}; __asm {__emit 0x9a};
	__asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe3};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6c};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_MAPLE_SHARED_PREFS_PATH()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x9d}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xaa};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xdb}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xe2}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_MAPLE_APP_WEBVIEW_PATH()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x9f}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xaa};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x49}; __asm {__emit 0x10}; __asm {__emit 0xf3}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x0};
	__asm {__emit 0x77}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_SHADOWSOCKSR_CONF_PATH()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xa1}; __asm {__emit 0x9a};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xfe}; __asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xee};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x61}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x7d}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x3b}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x3b}; __asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_PLAYERPREFS_FILE_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x97}; __asm {__emit 0x9a};
	__asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe3};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x70}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x6d}; __asm {__emit 0x0}; __asm {__emit 0x6c}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

#ifdef ARM_ENGINE
__declspec(naked, noinline)
void	GD_STR_RESOURCE_ENGINE_PATH()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf6}; __asm {__emit 0x9a};
	__asm {__emit 0x38}; __asm {__emit 0x3e}; __asm {__emit 0xd8}; __asm {__emit 0x45}; __asm {__emit 0x74};
	__asm {__emit 0x79}; __asm {__emit 0xea}; __asm {__emit 0x45}; __asm {__emit 0x4a}; __asm {__emit 0x7e};
	__asm {__emit 0xeb}; __asm {__emit 0x61}; __asm {__emit 0x49}; __asm {__emit 0x72}; __asm {__emit 0xed};
	__asm {__emit 0x77}; __asm {__emit 0x4a}; __asm {__emit 0x4c}; __asm {__emit 0xc5}; __asm {__emit 0x6c};
	__asm {__emit 0x62}; __asm {__emit 0x7f}; __asm {__emit 0xc1}; __asm {__emit 0x77}; __asm {__emit 0x71};
	__asm {__emit 0x79}; __asm {__emit 0xea}; __asm {__emit 0x7c}; __asm {__emit 0x4a}; __asm {__emit 0x4c};
	__asm {__emit 0xe5}; __asm {__emit 0x6b}; __asm {__emit 0x7b}; __asm {__emit 0x75}; __asm {__emit 0xe5};
	__asm {__emit 0x7b}; __asm {__emit 0x7f}; __asm {__emit 0x3d}; __asm {__emit 0xf2}; __asm {__emit 0x2e};
	__asm {__emit 0x77}; __asm {__emit 0x4c}; __asm {__emit 0xd8}; __asm {__emit 0x75}; __asm {__emit 0x7f};
	__asm {__emit 0x72}; __asm {__emit 0xe3}; __asm {__emit 0x6a}; __asm {__emit 0x62}; __asm {__emit 0x74};
	__asm {__emit 0xaa}; __asm {__emit 0x6a}; __asm {__emit 0x6f}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_ORG_AUTO_ENGINE_PATH()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x97}; __asm {__emit 0x9a};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x49}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xc5}; __asm {__emit 0x19};
	__asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xc1}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xa9};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xb3}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10};
	__asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x6f}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}
#else
__declspec(naked, noinline)
void	GD_STR_RESOURCE_ENGINE_PATH()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xee}; __asm {__emit 0x9a};
	__asm {__emit 0x38}; __asm {__emit 0x3e}; __asm {__emit 0xd8}; __asm {__emit 0x45}; __asm {__emit 0x74};
	__asm {__emit 0x79}; __asm {__emit 0xea}; __asm {__emit 0x45}; __asm {__emit 0x4a}; __asm {__emit 0x7e};
	__asm {__emit 0xeb}; __asm {__emit 0x61}; __asm {__emit 0x49}; __asm {__emit 0x72}; __asm {__emit 0xed};
	__asm {__emit 0x77}; __asm {__emit 0x4a}; __asm {__emit 0x4c}; __asm {__emit 0xc5}; __asm {__emit 0x6c};
	__asm {__emit 0x62}; __asm {__emit 0x7f}; __asm {__emit 0xc1}; __asm {__emit 0x77}; __asm {__emit 0x71};
	__asm {__emit 0x79}; __asm {__emit 0xea}; __asm {__emit 0x7c}; __asm {__emit 0x4a}; __asm {__emit 0x4c};
	__asm {__emit 0xfc}; __asm {__emit 0x21}; __asm {__emit 0x20}; __asm {__emit 0x4c}; __asm {__emit 0xd8};
	__asm {__emit 0x75}; __asm {__emit 0x7f}; __asm {__emit 0x72}; __asm {__emit 0xe3}; __asm {__emit 0x6a};
	__asm {__emit 0x62}; __asm {__emit 0x74}; __asm {__emit 0xaa}; __asm {__emit 0x6a}; __asm {__emit 0x6f};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_ORG_AUTO_ENGINE_PATH()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x87}; __asm {__emit 0x9a};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x49}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xc5}; __asm {__emit 0x19};
	__asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xc1}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19}; __asm {__emit 0x20};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xe3};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x0}; __asm {__emit 0x6f}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}
#endif

__declspec(naked, noinline)
void	GD_SETTING_PAGE_MAJOR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcb}; __asm {__emit 0x9a};
	__asm {__emit 0xec}; __asm {__emit 0x47}; __asm {__emit 0xa8}; __asm {__emit 0x7e}; __asm {__emit 0x2d};
	__asm {__emit 0x8a}; __asm {__emit 0x6e}; __asm {__emit 0x7f}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_SETTING_PAGE_DUNGEON()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0x6f}; __asm {__emit 0x52}; __asm {__emit 0x2c}; __asm {__emit 0x67}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_SETTING_PAGE_PARTY()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0x44}; __asm {__emit 0x7d}; __asm {__emit 0x8a}; __asm {__emit 0x96}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_SETTING_PAGE_HUNT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0xe9}; __asm {__emit 0x72}; __asm {__emit 0x75}; __asm {__emit 0x73}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_SETTING_PAGE_WORLD()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc9}; __asm {__emit 0x9a};
	__asm {__emit 0x0}; __asm {__emit 0x5e}; __asm {__emit 0xc8}; __asm {__emit 0x6c}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x64}; __asm {__emit 0x8a}; __asm {__emit 0x96};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_SETTING_PAGE_ITEM()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0x69}; __asm {__emit 0x72}; __asm {__emit 0xc1}; __asm {__emit 0x54}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_SETTING_PAGE_SCHEDULE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0xe5}; __asm {__emit 0x65}; __asm {__emit 0xb}; __asm {__emit 0x7a}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_SETTING_PAGE_AUCTION()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0xa4}; __asm {__emit 0x4e}; __asm {__emit 0x13}; __asm {__emit 0x66}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_SETTING_PAGE_FORGE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0xdd}; __asm {__emit 0x88}; __asm {__emit 0x99}; __asm {__emit 0x50}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_DUPLICATE_ACCOUNT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf1}; __asm {__emit 0x9a};
	__asm {__emit 0x37}; __asm {__emit 0x61}; __asm {__emit 0x51}; __asm {__emit 0x75}; __asm {__emit 0xdb};
	__asm {__emit 0x81}; __asm {__emit 0x2d}; __asm {__emit 0x46}; __asm {__emit 0xed}; __asm {__emit 0x7d};
	__asm {__emit 0x24}; __asm {__emit 0x4b}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc0};
	__asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc5};
	__asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_ERROR_STRING()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc9}; __asm {__emit 0x9a};
	__asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_MULTI_USER_PATTERN()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0x43}; __asm {__emit 0x4d}; __asm {__emit 0x4d}; __asm {__emit 0x4f}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_SHOW_GUEST_SUCCESS()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xe1}; __asm {__emit 0x9a};
	__asm {__emit 0x79}; __asm {__emit 0x88}; __asm {__emit 0xbe}; __asm {__emit 0x60}; __asm {__emit 0x3c};
	__asm {__emit 0x9a}; __asm {__emit 0x26}; __asm {__emit 0x42}; __asm {__emit 0x1f}; __asm {__emit 0x73};
	__asm {__emit 0x91}; __asm {__emit 0x8b}; __asm {__emit 0x9a}; __asm {__emit 0x4b}; __asm {__emit 0x94};
	__asm {__emit 0x7b}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0x4f}; __asm {__emit 0x93};
	__asm {__emit 0x49}; __asm {__emit 0x45}; __asm {__emit 0x51}; __asm {__emit 0x4b}; __asm {__emit 0x5c};
	__asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0xac}; __asm {__emit 0x68};
	__asm {__emit 0x9}; __asm {__emit 0x93}; __asm {__emit 0x2e}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_SHOW_GUEST_FAILED()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xe1}; __asm {__emit 0x9a};
	__asm {__emit 0x79}; __asm {__emit 0x88}; __asm {__emit 0xbe}; __asm {__emit 0x60}; __asm {__emit 0x3c};
	__asm {__emit 0x9a}; __asm {__emit 0x26}; __asm {__emit 0x42}; __asm {__emit 0x1f}; __asm {__emit 0x73};
	__asm {__emit 0x91}; __asm {__emit 0x8b}; __asm {__emit 0x27}; __asm {__emit 0x49}; __asm {__emit 0xd3};
	__asm {__emit 0x7c}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0x4f}; __asm {__emit 0x93};
	__asm {__emit 0xdb}; __asm {__emit 0x81}; __asm {__emit 0x34}; __asm {__emit 0x7c}; __asm {__emit 0x45};
	__asm {__emit 0x45}; __asm {__emit 0x51}; __asm {__emit 0x4b}; __asm {__emit 0x37}; __asm {__emit 0x7a};
	__asm {__emit 0x68}; __asm {__emit 0x7d}; __asm {__emit 0x68}; __asm {__emit 0x56}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHANGE_ANDROID_ID_SUCCESS()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xdd}; __asm {__emit 0x9a};
	__asm {__emit 0xf8}; __asm {__emit 0x5f}; __asm {__emit 0xbd}; __asm {__emit 0x7c}; __asm {__emit 0x9f};
	__asm {__emit 0x4b}; __asm {__emit 0xd7}; __asm {__emit 0x4a}; __asm {__emit 0x9a}; __asm {__emit 0x4b};
	__asm {__emit 0x94}; __asm {__emit 0x7b}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0x4f};
	__asm {__emit 0x93}; __asm {__emit 0x49}; __asm {__emit 0x45}; __asm {__emit 0x51}; __asm {__emit 0x4b};
	__asm {__emit 0x5c}; __asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0xac};
	__asm {__emit 0x68}; __asm {__emit 0x9}; __asm {__emit 0x93}; __asm {__emit 0x2e}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_ALARM_MESSAGE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc9}; __asm {__emit 0x9a};
	__asm {__emit 0x57}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CONNECT_SOCKET_MESSAGE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xef}; __asm {__emit 0x9a};
	__asm {__emit 0x35}; __asm {__emit 0x80}; __asm {__emit 0x21}; __asm {__emit 0x7a}; __asm {__emit 0x5c};
	__asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0x4d}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xd9};
	__asm {__emit 0x19}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xe3};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x0}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_DISCONNECT_SOCKET()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf5}; __asm {__emit 0x9a};
	__asm {__emit 0xa1}; __asm {__emit 0x75}; __asm {__emit 0xf}; __asm {__emit 0x8c}; __asm {__emit 0x5c};
	__asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0x4d}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xd9};
	__asm {__emit 0x19}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc3}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_RECEIVE_PING_PACKET()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x8d}; __asm {__emit 0x9a};
	__asm {__emit 0x44}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x7d}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xdf}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x5d}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GAME_LOGINED()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xeb}; __asm {__emit 0x9a};
	__asm {__emit 0x6}; __asm {__emit 0x72}; __asm {__emit 0x1b}; __asm {__emit 0x4b}; __asm {__emit 0x6d};
	__asm {__emit 0x66}; __asm {__emit 0x80}; __asm {__emit 0x8a}; __asm {__emit 0x5c}; __asm {__emit 0x80};
	__asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc3};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x5a};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x0}; __asm {__emit 0x29}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_AUTO_START()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xe5}; __asm {__emit 0x9a};
	__asm {__emit 0x9d}; __asm {__emit 0x85}; __asm {__emit 0x4f}; __asm {__emit 0x40}; __asm {__emit 0x8d};
	__asm {__emit 0x73}; __asm {__emit 0xdb}; __asm {__emit 0x73}; __asm {__emit 0x3e}; __asm {__emit 0x10};
	__asm {__emit 0xd7}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19}; __asm {__emit 0x63};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe3};
	__asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_AUTO_STOP()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xdd}; __asm {__emit 0x9a};
	__asm {__emit 0x4a}; __asm {__emit 0x40}; __asm {__emit 0xe6}; __asm {__emit 0x72}; __asm {__emit 0x8d};
	__asm {__emit 0x73}; __asm {__emit 0xdb}; __asm {__emit 0x73}; __asm {__emit 0x3e}; __asm {__emit 0x10};
	__asm {__emit 0xc5}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x45}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GAME_DISCONNECTED()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xed}; __asm {__emit 0x9a};
	__asm {__emit 0xa1}; __asm {__emit 0x75}; __asm {__emit 0xf}; __asm {__emit 0x8c}; __asm {__emit 0x5c};
	__asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0x3e}; __asm {__emit 0x10};
	__asm {__emit 0xc3}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x29};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_DISCONNECT_GAME_SOCKET()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf5}; __asm {__emit 0x9a};
	__asm {__emit 0x35}; __asm {__emit 0x80}; __asm {__emit 0x21}; __asm {__emit 0x7a}; __asm {__emit 0x9};
	__asm {__emit 0x5e}; __asm {__emit 0xb5}; __asm {__emit 0x40}; __asm {__emit 0x90}; __asm {__emit 0x5e};
	__asm {__emit 0xac}; __asm {__emit 0x19}; __asm {__emit 0x51}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GAME_EXITED_MANUALLY()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xfb}; __asm {__emit 0x9a};
	__asm {__emit 0x5d}; __asm {__emit 0x72}; __asm {__emit 0x51}; __asm {__emit 0x4b}; __asm {__emit 0xca};
	__asm {__emit 0x85}; __asm {__emit 0xd}; __asm {__emit 0x8c}; __asm {__emit 0x5c}; __asm {__emit 0x80};
	__asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc3};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x63};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x0}; __asm {__emit 0x29};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GAME_FINISH_BINDING()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x8b}; __asm {__emit 0x9a};
	__asm {__emit 0x97}; __asm {__emit 0x6d}; __asm {__emit 0x1e}; __asm {__emit 0x42}; __asm {__emit 0x6};
	__asm {__emit 0x72}; __asm {__emit 0x1b}; __asm {__emit 0x4b}; __asm {__emit 0x3a}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0xd9}; __asm {__emit 0x7b}; __asm {__emit 0xb1};
	__asm {__emit 0x46}; __asm {__emit 0x77}; __asm {__emit 0x43}; __asm {__emit 0x42}; __asm {__emit 0x42};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0x6b}; __asm {__emit 0x4a}; __asm {__emit 0x5b};
	__asm {__emit 0x41}; __asm {__emit 0x3f}; __asm {__emit 0x95}; __asm {__emit 0x97}; __asm {__emit 0x6d};
	__asm {__emit 0x1e}; __asm {__emit 0x42}; __asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0xa5};
	__asm {__emit 0x72}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0xa5}; __asm {__emit 0x72}; __asm {__emit 0xf3};
	__asm {__emit 0x5e}; __asm {__emit 0x8e}; __asm {__emit 0x57}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0x4b}; __asm {__emit 0x72}; __asm {__emit 0x37}; __asm {__emit 0x7b}; __asm {__emit 0xe7};
	__asm {__emit 0x7b}; __asm {__emit 0x72}; __asm {__emit 0x86}; __asm {__emit 0xb5}; __asm {__emit 0x19};
	__asm {__emit 0x3f}; __asm {__emit 0x49}; __asm {__emit 0xed}; __asm {__emit 0x4b}; __asm {__emit 0x4f};
	__asm {__emit 0x5f}; __asm {__emit 0xc6}; __asm {__emit 0x7f}; __asm {__emit 0x93}; __asm {__emit 0x95};
	__asm {__emit 0x2e}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_LOG_FORMAT_STRING()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf3}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x3b}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x2c}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x32};
	__asm {__emit 0x0}; __asm {__emit 0x64}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_ADB_CONNECT_ERROR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf7}; __asm {__emit 0x9a};
	__asm {__emit 0x57}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x74};
	__asm {__emit 0x10}; __asm {__emit 0xa7}; __asm {__emit 0x89}; __asm {__emit 0xb3}; __asm {__emit 0x73};
	__asm {__emit 0xab}; __asm {__emit 0x8a}; __asm {__emit 0xb2}; __asm {__emit 0x9a}; __asm {__emit 0xac};
	__asm {__emit 0x19}; __asm {__emit 0x57}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x0};
	__asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_LOGIN_FAIL()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xe9}; __asm {__emit 0x9a};
	__asm {__emit 0x6d}; __asm {__emit 0x66}; __asm {__emit 0x80}; __asm {__emit 0x8a}; __asm {__emit 0x39};
	__asm {__emit 0x83}; __asm {__emit 0x20}; __asm {__emit 0x93}; __asm {__emit 0x4d}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd9};
	__asm {__emit 0x19}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc8}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xc1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_MAX_LOGIN_FAIL_COUNT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xeb}; __asm {__emit 0x9a};
	__asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xed};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x70}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x0}; __asm {__emit 0x74}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CARD_EXPIRES()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xe7}; __asm {__emit 0x9a};
	__asm {__emit 0x77}; __asm {__emit 0x43}; __asm {__emit 0xdb}; __asm {__emit 0x9f}; __asm {__emit 0x26};
	__asm {__emit 0x42}; __asm {__emit 0x9b}; __asm {__emit 0x7e}; __asm {__emit 0x3e}; __asm {__emit 0x10};
	__asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x29};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CARD_ERROR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xe3}; __asm {__emit 0x9a};
	__asm {__emit 0x77}; __asm {__emit 0x43}; __asm {__emit 0xdb}; __asm {__emit 0x9f}; __asm {__emit 0x39};
	__asm {__emit 0x83}; __asm {__emit 0x20}; __asm {__emit 0x93}; __asm {__emit 0x3e}; __asm {__emit 0x10};
	__asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x0};
	__asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_MACHINE_ID_WRONG()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf3}; __asm {__emit 0x9a};
	__asm {__emit 0x77}; __asm {__emit 0x43}; __asm {__emit 0xdb}; __asm {__emit 0x9f}; __asm {__emit 0x97};
	__asm {__emit 0x6d}; __asm {__emit 0x1e}; __asm {__emit 0x42}; __asm {__emit 0x39}; __asm {__emit 0x83};
	__asm {__emit 0x20}; __asm {__emit 0x93}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc9};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19};
	__asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x61}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x67};
	__asm {__emit 0x0}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CARD_IS_BLOCKED()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xed}; __asm {__emit 0x9a};
	__asm {__emit 0xbd}; __asm {__emit 0x98}; __asm {__emit 0x85}; __asm {__emit 0x45}; __asm {__emit 0x4a};
	__asm {__emit 0x40}; __asm {__emit 0x0}; __asm {__emit 0x6f}; __asm {__emit 0x77}; __asm {__emit 0x43};
	__asm {__emit 0xdb}; __asm {__emit 0x9f}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xef}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x29};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_VERSION_ERROR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf1}; __asm {__emit 0x9a};
	__asm {__emit 0x5e}; __asm {__emit 0x62}; __asm {__emit 0xa8}; __asm {__emit 0x7e}; __asm {__emit 0x1b};
	__asm {__emit 0x5e}; __asm {__emit 0xa2}; __asm {__emit 0x62}; __asm {__emit 0x3e}; __asm {__emit 0x10};
	__asm {__emit 0xc5}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CARD_NUMBER_LIMIT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf3}; __asm {__emit 0x9a};
	__asm {__emit 0xc}; __asm {__emit 0x49}; __asm {__emit 0xf}; __asm {__emit 0x8c}; __asm {__emit 0x6e};
	__asm {__emit 0x75}; __asm {__emit 0x76}; __asm {__emit 0x44}; __asm {__emit 0xe9}; __asm {__emit 0x7e};
	__asm {__emit 0xac}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x63};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x74};
	__asm {__emit 0x0}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_BINDONG_FAIL()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xe7}; __asm {__emit 0x9a};
	__asm {__emit 0x97}; __asm {__emit 0x6d}; __asm {__emit 0x1e}; __asm {__emit 0x42}; __asm {__emit 0x27};
	__asm {__emit 0x49}; __asm {__emit 0xd3}; __asm {__emit 0x7c}; __asm {__emit 0x3e}; __asm {__emit 0x10};
	__asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x6c}; __asm {__emit 0x0}; __asm {__emit 0x29};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_REBIND_SUCCESS()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xed}; __asm {__emit 0x9a};
	__asm {__emit 0x97}; __asm {__emit 0x6d}; __asm {__emit 0x1e}; __asm {__emit 0x42}; __asm {__emit 0x6};
	__asm {__emit 0x72}; __asm {__emit 0x1b}; __asm {__emit 0x4b}; __asm {__emit 0x3e}; __asm {__emit 0x10};
	__asm {__emit 0xd6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x29};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_ALREADY_REBIND()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xe5}; __asm {__emit 0x9a};
	__asm {__emit 0xe4}; __asm {__emit 0x4d}; __asm {__emit 0x5}; __asm {__emit 0x64}; __asm {__emit 0x8c};
	__asm {__emit 0x4b}; __asm {__emit 0xac}; __asm {__emit 0x19}; __asm {__emit 0x57}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x74};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GAME_CONNECT_ERROR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf7}; __asm {__emit 0x9a};
	__asm {__emit 0x5c}; __asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0x35};
	__asm {__emit 0x80}; __asm {__emit 0x21}; __asm {__emit 0x7a}; __asm {__emit 0x39}; __asm {__emit 0x83};
	__asm {__emit 0x20}; __asm {__emit 0x93}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc3};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x0};
	__asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GAME_LOGIN_ERROR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf3}; __asm {__emit 0x9a};
	__asm {__emit 0x5c}; __asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0x6d};
	__asm {__emit 0x66}; __asm {__emit 0x80}; __asm {__emit 0x8a}; __asm {__emit 0x39}; __asm {__emit 0x83};
	__asm {__emit 0x20}; __asm {__emit 0x93}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc3};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x5a};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x0}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_PING_ERROR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xed}; __asm {__emit 0x9a};
	__asm {__emit 0x5c}; __asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0xd6};
	__asm {__emit 0x62}; __asm {__emit 0xcf}; __asm {__emit 0x78}; __asm {__emit 0x66}; __asm {__emit 0x65};
	__asm {__emit 0xbc}; __asm {__emit 0x47}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc3};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x29};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GAME_UNKOWN_ERROR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf7}; __asm {__emit 0x9a};
	__asm {__emit 0x5c}; __asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0x3c};
	__asm {__emit 0x77}; __asm {__emit 0x61}; __asm {__emit 0x6e}; __asm {__emit 0x39}; __asm {__emit 0x83};
	__asm {__emit 0x20}; __asm {__emit 0x93}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc3};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x7d}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf3};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x0};
	__asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GAME_INTERNAL_ERROR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf5}; __asm {__emit 0x9a};
	__asm {__emit 0x5c}; __asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0x71};
	__asm {__emit 0x41}; __asm {__emit 0x6c}; __asm {__emit 0x89}; __asm {__emit 0x39}; __asm {__emit 0x83};
	__asm {__emit 0x20}; __asm {__emit 0x93}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc3};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_AUCTION_REGISTERED()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x81}; __asm {__emit 0x9a};
	__asm {__emit 0xbf}; __asm {__emit 0x9c}; __asm {__emit 0xaa}; __asm {__emit 0x4c}; __asm {__emit 0x6d};
	__asm {__emit 0x66}; __asm {__emit 0x80}; __asm {__emit 0x8a}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x2b}; __asm {__emit 0x10}; __asm {__emit 0xba}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xac}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x3a};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x29};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_DBGVIEW_CLASS()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xdb}; __asm {__emit 0x9a};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x61}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_PROCESS_HACKER()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xd9}; __asm {__emit 0x9a};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xcc};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19};
	__asm {__emit 0x7d}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_PROCMON_WINDOW()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xeb}; __asm {__emit 0x9a};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd6}; __asm {__emit 0x19}; __asm {__emit 0x59};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10};
	__asm {__emit 0xcb}; __asm {__emit 0x19}; __asm {__emit 0x58}; __asm {__emit 0x10}; __asm {__emit 0xdb};
	__asm {__emit 0x19}; __asm {__emit 0x41}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19};
	__asm {__emit 0x58}; __asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x59};
	__asm {__emit 0x10}; __asm {__emit 0xd3}; __asm {__emit 0x19}; __asm {__emit 0x49}; __asm {__emit 0x10};
	__asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x5a}; __asm {__emit 0x10}; __asm {__emit 0xc5};
	__asm {__emit 0x19}; __asm {__emit 0x53}; __asm {__emit 0x0}; __asm {__emit 0x53}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_PROC_EXPL()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xd1}; __asm {__emit 0x9a};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd6}; __asm {__emit 0x19}; __asm {__emit 0x59};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x49}; __asm {__emit 0x10};
	__asm {__emit 0xc1}; __asm {__emit 0x19}; __asm {__emit 0x4e}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x4c}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_OLLYDBG()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcd}; __asm {__emit 0x9a};
	__asm {__emit 0x59}; __asm {__emit 0x10}; __asm {__emit 0xc8}; __asm {__emit 0x19}; __asm {__emit 0x5a};
	__asm {__emit 0x10}; __asm {__emit 0xdd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x47}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_X64DBG()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcf}; __asm {__emit 0x9a};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x22};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x0};
	__asm {__emit 0x67}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_RECAPTCJA_URL()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x5f}; __asm {__emit 0x9a};
	__asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x2c}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xec};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x20}; __asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x23};
	__asm {__emit 0x10}; __asm {__emit 0xbd}; __asm {__emit 0x19}; __asm {__emit 0x23}; __asm {__emit 0x10};
	__asm {__emit 0xbd}; __asm {__emit 0x19}; __asm {__emit 0x27}; __asm {__emit 0x10}; __asm {__emit 0xb2};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x3b};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xec};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x3b};
	__asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6c};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x61}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19};
	__asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x6d}; __asm {__emit 0x0}; __asm {__emit 0x6c};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_DISPLAY_ACCOUNT_TIME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xef}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x22};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19};
	__asm {__emit 0x30}; __asm {__emit 0x0}; __asm {__emit 0x30}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_ITERATE_FILE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcb}; __asm {__emit 0x9a};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xae}; __asm {__emit 0x19}; __asm {__emit 0x2e};
	__asm {__emit 0x0}; __asm {__emit 0x2a}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_IDA_FILE_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc5}; __asm {__emit 0x9a};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x41};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_HACK_KEY_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcb}; __asm {__emit 0x9a};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xef}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x0}; __asm {__emit 0x79}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_HACK_DLL_EXIST()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcb}; __asm {__emit 0x9a};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x6c};
	__asm {__emit 0x0}; __asm {__emit 0x6c}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

/*
__declspec(naked, noinline)
void	GD_STR_HACK_DRV_EXIST()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcb}; __asm {__emit 0x9a};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x0}; __asm {__emit 0x76}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}*/

__declspec(naked, noinline)
void	GD_STR_NO_EMULATOR2RUN()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x9b}; __asm {__emit 0x9a};
	__asm {__emit 0x57}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xe2}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19};
	__asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x0}; __asm {__emit 0x64}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_LOG_EXEC_EMUL()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf5}; __asm {__emit 0x9a};
	__asm {__emit 0x49}; __asm {__emit 0x45}; __asm {__emit 0x51}; __asm {__emit 0x4b}; __asm {__emit 0x37};
	__asm {__emit 0x7a}; __asm {__emit 0x68}; __asm {__emit 0x7d}; __asm {__emit 0x7e}; __asm {__emit 0x46};
	__asm {__emit 0xdf}; __asm {__emit 0x19}; __asm {__emit 0xe1}; __asm {__emit 0x86}; __asm {__emit 0x7f};
	__asm {__emit 0x8f}; __asm {__emit 0x4b}; __asm {__emit 0x10}; __asm {__emit 0xac}; __asm {__emit 0x19};
	__asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_LOG_MODIFY_SETTING()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x51}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe2};
	__asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x3b}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19}; __asm {__emit 0x3b};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xa1};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19}; __asm {__emit 0x3b}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xf1};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x3b};
	__asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xfd}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_OPEN()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcb}; __asm {__emit 0x9a};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x0}; __asm {__emit 0x6e}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CMD_EXE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcd}; __asm {__emit 0x9a};
	__asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_LAUNCH_MOMO()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xff}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x3b}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x0}; __asm {__emit 0x64}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_NOX_DOT_EXE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xd3}; __asm {__emit 0x9a};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xca}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x0}; __asm {__emit 0x65};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_EXECUTE_NOX()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf5}; __asm {__emit 0x9a};
	__asm {__emit 0x49}; __asm {__emit 0x45}; __asm {__emit 0x51}; __asm {__emit 0x4b}; __asm {__emit 0x37};
	__asm {__emit 0x7a}; __asm {__emit 0x68}; __asm {__emit 0x7d}; __asm {__emit 0x7e}; __asm {__emit 0x46};
	__asm {__emit 0xdf}; __asm {__emit 0x19}; __asm {__emit 0xa}; __asm {__emit 0x49}; __asm {__emit 0xda};
	__asm {__emit 0x60}; __asm {__emit 0x4b}; __asm {__emit 0x10}; __asm {__emit 0xac}; __asm {__emit 0x19};
	__asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_NOX_SETTING()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x8d}; __asm {__emit 0x9a};
	__asm {__emit 0x3b}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x2c}; __asm {__emit 0x10}; __asm {__emit 0xca};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x49}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x3b}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x3b};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x2c}; __asm {__emit 0x10}; __asm {__emit 0xa1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_MOMO_QUIT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xfb}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf5}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x3b}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x0}; __asm {__emit 0x64};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_NOX_QUIT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x89}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xca}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xbe};
	__asm {__emit 0x19}; __asm {__emit 0x58}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xdb}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xa9}; __asm {__emit 0x19}; __asm {__emit 0x67}; __asm {__emit 0x10}; __asm {__emit 0xf1};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x2c}; __asm {__emit 0x10}; __asm {__emit 0xca}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x49}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_LOCAL_IP_ADDR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xd7}; __asm {__emit 0x9a};
	__asm {__emit 0x27}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x21};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xaa};
	__asm {__emit 0x19}; __asm {__emit 0x31}; __asm {__emit 0x0}; __asm {__emit 0x3a}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_EMULATOR_MINUS()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xd1}; __asm {__emit 0x9a};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x63};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x2d}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHAR_INT_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xd7}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x0}; __asm {__emit 0x74}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_ADB_DEVICES()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xed}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xba};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x22};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_ADB_ERROR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x81}; __asm {__emit 0x9a};
	__asm {__emit 0x37}; __asm {__emit 0x7a}; __asm {__emit 0x68}; __asm {__emit 0x7d}; __asm {__emit 0x7e};
	__asm {__emit 0x46}; __asm {__emit 0xae}; __asm {__emit 0x7e}; __asm {__emit 0x35}; __asm {__emit 0x80};
	__asm {__emit 0x21}; __asm {__emit 0x7a}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc1};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xf1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x29};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_PREPARE_EXECUTE_VPN()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x8f}; __asm {__emit 0x9a};
	__asm {__emit 0x9d}; __asm {__emit 0x85}; __asm {__emit 0x4f}; __asm {__emit 0x40}; __asm {__emit 0x35};
	__asm {__emit 0x80}; __asm {__emit 0x21}; __asm {__emit 0x7a}; __asm {__emit 0x40}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x58}; __asm {__emit 0x10}; __asm {__emit 0xdf};
	__asm {__emit 0x19}; __asm {__emit 0x45}; __asm {__emit 0x10}; __asm {__emit 0xd7}; __asm {__emit 0x19};
	__asm {__emit 0x44}; __asm {__emit 0x10}; __asm {__emit 0xd9}; __asm {__emit 0x19}; __asm {__emit 0x3e};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19};
	__asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x0}; __asm {__emit 0x29};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_PREPARE_RUN_GAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf9}; __asm {__emit 0x9a};
	__asm {__emit 0x80}; __asm {__emit 0x7e}; __asm {__emit 0x1d}; __asm {__emit 0x49}; __asm {__emit 0x49};
	__asm {__emit 0x45}; __asm {__emit 0x51}; __asm {__emit 0x4b}; __asm {__emit 0x5c}; __asm {__emit 0x80};
	__asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_EXECUTED_GAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf1}; __asm {__emit 0x9a};
	__asm {__emit 0x49}; __asm {__emit 0x45}; __asm {__emit 0x51}; __asm {__emit 0x4b}; __asm {__emit 0x5c};
	__asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0x3e}; __asm {__emit 0x10};
	__asm {__emit 0xc1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xf1}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x45}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x6f};
	__asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_RUN_GAME_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x8d}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x22}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_FORCE_STOP_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xff}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xef}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x0}; __asm {__emit 0x64}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_DISABLE_GAME_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x8b}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xed};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x0};
	__asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_ENABLE_GAME_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x85}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_DEL_ENGINE_FILE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x81}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x3b}; __asm {__emit 0x10}; __asm {__emit 0xe2};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_DEL_HOOK_FILE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x81}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x3b}; __asm {__emit 0x10}; __asm {__emit 0xe2};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_PUSH_HOOK_FILE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x81}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x22};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_PUSH_ENGINE_FILE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x81}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x22};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_CHANGE_HOOK_PERMISSION()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x85}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb3}; __asm {__emit 0x19};
	__asm {__emit 0x21}; __asm {__emit 0x10}; __asm {__emit 0xb3}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHANGE_ENGINE_PERMISSION()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x89}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb3}; __asm {__emit 0x19};
	__asm {__emit 0x21}; __asm {__emit 0x10}; __asm {__emit 0xb3}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHANGE_FILE_PERMISSION()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x89}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb3}; __asm {__emit 0x19};
	__asm {__emit 0x21}; __asm {__emit 0x10}; __asm {__emit 0xb3}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHECK_EMUL_VER()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf9}; __asm {__emit 0x9a};
	__asm {__emit 0xac}; __asm {__emit 0x68}; __asm {__emit 0x9}; __asm {__emit 0x93}; __asm {__emit 0x5c};
	__asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0x5e}; __asm {__emit 0x62};
	__asm {__emit 0xa8}; __asm {__emit 0x7e}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xef}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_MAKE_AUTO_FOLDER()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xfd}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x7d}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_MAKE_AUTO_SETTING_FILE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x87}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x0}; __asm {__emit 0x22}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHANGE_LOCATION_SHELL_1()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xbf}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xaa};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x68}; __asm {__emit 0x0}; __asm {__emit 0x6b}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHANGE_LOCATION_SHELL_2()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xb9}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xaa};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf1}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x22}; __asm {__emit 0x10}; __asm {__emit 0xb1};
	__asm {__emit 0x19}; __asm {__emit 0x22}; __asm {__emit 0x10}; __asm {__emit 0xb5}; __asm {__emit 0x19};
	__asm {__emit 0x35}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHANGE_LOCATION_SHELL_3()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xa5}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7e};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x49}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xfd};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19};
	__asm {__emit 0x6b}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHANGE_LOCATION_SHELL_4()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xad}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7e};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x49}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x22}; __asm {__emit 0x10}; __asm {__emit 0xb1}; __asm {__emit 0x19}; __asm {__emit 0x22};
	__asm {__emit 0x10}; __asm {__emit 0xb5}; __asm {__emit 0x19}; __asm {__emit 0x35}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHANGE_LOCATION_SHELL_5()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xbf}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7e};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x49}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x45}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x42}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x0}; __asm {__emit 0x65}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHANGE_LOCATION_SHELL_6()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xbf}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7e};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x49}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x45}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x42}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x0}; __asm {__emit 0x65}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_RESOURCE_BINARY()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc9}; __asm {__emit 0x9a};
	__asm {__emit 0x5f}; __asm {__emit 0x54}; __asm {__emit 0xd6}; __asm {__emit 0x46}; __asm {__emit 0x54};
	__asm {__emit 0x59}; __asm {__emit 0xca}; __asm {__emit 0x58}; __asm {__emit 0x52}; __asm {__emit 0x59};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_LOG_CPU_TYPE_ARM()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x8b}; __asm {__emit 0x9a};
	__asm {__emit 0xac}; __asm {__emit 0x68}; __asm {__emit 0x9}; __asm {__emit 0x93}; __asm {__emit 0x5c};
	__asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0xa6}; __asm {__emit 0x64};
	__asm {__emit 0x7}; __asm {__emit 0x41}; __asm {__emit 0x4d}; __asm {__emit 0x10}; __asm {__emit 0xc5};
	__asm {__emit 0x19}; __asm {__emit 0x44}; __asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19};
	__asm {__emit 0x4b}; __asm {__emit 0x10}; __asm {__emit 0xac}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x7d}; __asm {__emit 0x10}; __asm {__emit 0xed};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10};
	__asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xed};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x6f};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x0};
	__asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_LOG_CPU_TYPE_X86()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x8b}; __asm {__emit 0x9a};
	__asm {__emit 0xac}; __asm {__emit 0x68}; __asm {__emit 0x9}; __asm {__emit 0x93}; __asm {__emit 0x5c};
	__asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0xa6}; __asm {__emit 0x64};
	__asm {__emit 0x7}; __asm {__emit 0x41}; __asm {__emit 0x4d}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19};
	__asm {__emit 0x4b}; __asm {__emit 0x10}; __asm {__emit 0xac}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x7d}; __asm {__emit 0x10}; __asm {__emit 0xed};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10};
	__asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xed};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x6f};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x0};
	__asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_LOG_EXECUTED_ARM()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xfb}; __asm {__emit 0x9a};
	__asm {__emit 0x51}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x57}; __asm {__emit 0x10}; __asm {__emit 0xd6}; __asm {__emit 0x19}; __asm {__emit 0x5b};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x0}; __asm {__emit 0x65};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_EXPORT_ID_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x87}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x0}; __asm {__emit 0x22}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_LOG_EXPORT_ID_SUCCESS()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xff}; __asm {__emit 0x9a};
	__asm {__emit 0x18}; __asm {__emit 0x4c}; __asm {__emit 0x7e}; __asm {__emit 0x48}; __asm {__emit 0x25};
	__asm {__emit 0x4e}; __asm {__emit 0xdb}; __asm {__emit 0x9f}; __asm {__emit 0x6}; __asm {__emit 0x72};
	__asm {__emit 0x1b}; __asm {__emit 0x4b}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xcd};
	__asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x45}; __asm {__emit 0x10}; __asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x0}; __asm {__emit 0x29}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_LOG_EXPORT_FAILED()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf5}; __asm {__emit 0x9a};
	__asm {__emit 0x18}; __asm {__emit 0x4c}; __asm {__emit 0x7e}; __asm {__emit 0x48}; __asm {__emit 0x25};
	__asm {__emit 0x4e}; __asm {__emit 0xdb}; __asm {__emit 0x9f}; __asm {__emit 0x27}; __asm {__emit 0x49};
	__asm {__emit 0xd3}; __asm {__emit 0x7c}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xcd};
	__asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x50}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_DEL_GUEST_FILE_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x81}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa1};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x22};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_PUSH_GUEST_FILE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x87}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x0}; __asm {__emit 0x22}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_LOG_IMPORT_ID_SUCCESS()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xff}; __asm {__emit 0x9a};
	__asm {__emit 0x18}; __asm {__emit 0x4c}; __asm {__emit 0xe1}; __asm {__emit 0x48}; __asm {__emit 0x25};
	__asm {__emit 0x4e}; __asm {__emit 0xdb}; __asm {__emit 0x9f}; __asm {__emit 0x6}; __asm {__emit 0x72};
	__asm {__emit 0x1b}; __asm {__emit 0x4b}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xcd};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xcd};
	__asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x45}; __asm {__emit 0x10}; __asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x0}; __asm {__emit 0x29}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_LOG_IMPORT_FAILED()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf5}; __asm {__emit 0x9a};
	__asm {__emit 0x18}; __asm {__emit 0x4c}; __asm {__emit 0xe1}; __asm {__emit 0x48}; __asm {__emit 0x25};
	__asm {__emit 0x4e}; __asm {__emit 0xdb}; __asm {__emit 0x9f}; __asm {__emit 0x27}; __asm {__emit 0x49};
	__asm {__emit 0xd3}; __asm {__emit 0x7c}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xcd};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xcd};
	__asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x50}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_EMPTY_GUEST_SHELL_1()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x81}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x3b}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x22};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_EMPTY_GUEST_SHELL_2()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x81}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x3b}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x22};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_EMPTY_GUEST_SHELL_3()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x81}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x7d}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x22};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_EMPTY_GUEST_SHELL_4()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x87}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x0}; __asm {__emit 0x22}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GET_APP_PATH_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x8f}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x28}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x0}; __asm {__emit 0x73};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_GET_FILE_LIST_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x99}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa1};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x74};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xba}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x22}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_ARM()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc5}; __asm {__emit 0x9a};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x6d};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_X86()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc5}; __asm {__emit 0x9a};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_SHELL_INPUT_TAP()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x8f}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x0}; __asm {__emit 0x64};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_LOG_EXECUTED_X86()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xfb}; __asm {__emit 0x9a};
	__asm {__emit 0x51}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x4e}; __asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19}; __asm {__emit 0x20};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x0}; __asm {__emit 0x65};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_SHELL_MKDIR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xfd}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x7d}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_PUSH_SETTING_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x87}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x0}; __asm {__emit 0x22}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_MOMO_PATH_REGISTRY()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xef}; __asm {__emit 0x9a};
	__asm {__emit 0x45}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x70};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x61}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xca}; __asm {__emit 0x19};
	__asm {__emit 0x59}; __asm {__emit 0x10}; __asm {__emit 0xdc}; __asm {__emit 0x19}; __asm {__emit 0x51};
	__asm {__emit 0x10}; __asm {__emit 0xc5}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10};
	__asm {__emit 0xc1}; __asm {__emit 0x19}; __asm {__emit 0x45}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xcb}; __asm {__emit 0x19};
	__asm {__emit 0x4d}; __asm {__emit 0x0}; __asm {__emit 0x4f}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHANGZHI_PATH()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf9}; __asm {__emit 0x9a};
	__asm {__emit 0x45}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x70};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x61}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x6c}; __asm {__emit 0x10};
	__asm {__emit 0xec}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x3b}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHANGZHI_PATH2()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf5}; __asm {__emit 0x9a};
	__asm {__emit 0x45}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x70};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x61}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x4c}; __asm {__emit 0x10};
	__asm {__emit 0xec}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xb6};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_NOX_INSTALLED_PATH()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x9b}; __asm {__emit 0x9a};
	__asm {__emit 0x45}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x70};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x61}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xca}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xec}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x0}; __asm {__emit 0x64}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_SHELL_EXECUTE_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf1}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_AUTO_WORK_PATH_UNICODE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xfb}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe2}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x7d};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x0}; __asm {__emit 0x65};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_HOST_IP_NOX_DEFAULT_ANSI()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc8}; __asm {__emit 0x9a};
	__asm {__emit 0x27}; __asm {__emit 0x27}; __asm {__emit 0xb6}; __asm {__emit 0x37}; __asm {__emit 0x27};
	__asm {__emit 0x27}; __asm {__emit 0xaa}; __asm {__emit 0x20}; __asm {__emit 0x39}; __asm {__emit 0x2e};
	__asm {__emit 0x32}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_HOST_IP_MOMO_DEFAULT_ANSI()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc9}; __asm {__emit 0x9a};
	__asm {__emit 0x27}; __asm {__emit 0x27}; __asm {__emit 0xb6}; __asm {__emit 0x37}; __asm {__emit 0x27};
	__asm {__emit 0x26}; __asm {__emit 0xaa}; __asm {__emit 0x2b}; __asm {__emit 0x2e}; __asm {__emit 0x32};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_MAPLE_LIB_PATH_UNICODE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x8d}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xaa};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x2f}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GAME_HOOK_FILE_UNICODE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xd7}; __asm {__emit 0x9a};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x74};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xaa};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x6f}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_AUTH_ENGINE_FILE_UNICODE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xdb}; __asm {__emit 0x9a};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x6c}; __asm {__emit 0x0}; __asm {__emit 0x6c}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_DEVELOPER_TEST_LOGIN_SUCCESS()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf9}; __asm {__emit 0x9a};
	__asm {__emit 0x5a}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf1};
	__asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xac}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_LOGOUT_SUCCESS()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xe3}; __asm {__emit 0x9a};
	__asm {__emit 0x6d}; __asm {__emit 0x66}; __asm {__emit 0x7e}; __asm {__emit 0x48}; __asm {__emit 0x9a};
	__asm {__emit 0x4b}; __asm {__emit 0x94}; __asm {__emit 0x7b}; __asm {__emit 0x3e}; __asm {__emit 0x10};
	__asm {__emit 0xc8}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x0};
	__asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_LOGOUT_CODE_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xef}; __asm {__emit 0x9a};
	__asm {__emit 0x6d}; __asm {__emit 0x66}; __asm {__emit 0x7e}; __asm {__emit 0x48}; __asm {__emit 0x27};
	__asm {__emit 0x49}; __asm {__emit 0xd3}; __asm {__emit 0x7c}; __asm {__emit 0x4d}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xd9};
	__asm {__emit 0x19}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc8}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x0}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_INT_STR_STR_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc5}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x74}; __asm {__emit 0xa1}; __asm {__emit 0x6a}; __asm {__emit 0x25};
	__asm {__emit 0x73}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_LOGIN_ERROR_MINUS_1()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0xb2}; __asm {__emit 0x7d}; __asm {__emit 0x61}; __asm {__emit 0x7d}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_LOGIN_ERROR_MINUS_2()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0x85}; __asm {__emit 0x8d}; __asm {__emit 0x50}; __asm {__emit 0x96}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_LOGIN_ERROR_MINUS_3()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0x2a}; __asm {__emit 0x67}; __asm {__emit 0xe5}; __asm {__emit 0x77}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_LOGIN_ERROR_1()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcf}; __asm {__emit 0x9a};
	__asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x27};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x0};
	__asm {__emit 0x35}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_LOGIN_ERROR_2()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcf}; __asm {__emit 0x9a};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd5}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xb1}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x0};
	__asm {__emit 0x33}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_LOGIN_ERROR_3()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcf}; __asm {__emit 0x9a};
	__asm {__emit 0x44}; __asm {__emit 0x10}; __asm {__emit 0xc1}; __asm {__emit 0x19}; __asm {__emit 0x27};
	__asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x31}; __asm {__emit 0x0};
	__asm {__emit 0x33}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_LOGIN_ERROR_4()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcf}; __asm {__emit 0x9a};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xdc}; __asm {__emit 0x19}; __asm {__emit 0x25};
	__asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x37}; __asm {__emit 0x0};
	__asm {__emit 0x38}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_LOGIN_ERROR_5()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcf}; __asm {__emit 0x9a};
	__asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xd5}; __asm {__emit 0x19}; __asm {__emit 0x21};
	__asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19}; __asm {__emit 0x35}; __asm {__emit 0x0};
	__asm {__emit 0x31}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_LOGIN_ERROR_6()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcf}; __asm {__emit 0x9a};
	__asm {__emit 0x58}; __asm {__emit 0x10}; __asm {__emit 0xd0}; __asm {__emit 0x19}; __asm {__emit 0x2f};
	__asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x0};
	__asm {__emit 0x35}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_LOGIN_ERROR_7()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcf}; __asm {__emit 0x9a};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xb0}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x0};
	__asm {__emit 0x35}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_LOGIN_ERROR_8()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcf}; __asm {__emit 0x9a};
	__asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xd5}; __asm {__emit 0x19}; __asm {__emit 0x20};
	__asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x0};
	__asm {__emit 0x32}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_LOGIN_ERROR_9()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcf}; __asm {__emit 0x9a};
	__asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xd5}; __asm {__emit 0x19}; __asm {__emit 0x20};
	__asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x0};
	__asm {__emit 0x32}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_LOGIN_ERROR_10()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcf}; __asm {__emit 0x9a};
	__asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x22};
	__asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19}; __asm {__emit 0x31}; __asm {__emit 0x0};
	__asm {__emit 0x35}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_LOGIN_ERROR_11()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcf}; __asm {__emit 0x9a};
	__asm {__emit 0x4f}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x25};
	__asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x0};
	__asm {__emit 0x35}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_LOGIN_ERROR_12()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcf}; __asm {__emit 0x9a};
	__asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x2e};
	__asm {__emit 0x10}; __asm {__emit 0xb0}; __asm {__emit 0x19}; __asm {__emit 0x35}; __asm {__emit 0x0};
	__asm {__emit 0x32}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_STR_INT_INT_FORMAT()
{
/*
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xd1}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x3e};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xa8}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};*/
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xdb}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x3e};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xa8}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x0}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

void GD_STR_HACK_DETECTED()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xe5}; __asm {__emit 0x9a};
	__asm {__emit 0x9f}; __asm {__emit 0x4b}; __asm {__emit 0xec}; __asm {__emit 0x48}; __asm {__emit 0xb4};
	__asm {__emit 0x7a}; __asm {__emit 0xa8}; __asm {__emit 0x77}; __asm {__emit 0x3e}; __asm {__emit 0x10};
	__asm {__emit 0xcc}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x7d}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHANGE_CPU_BAT_FILE_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xdf}; __asm {__emit 0x9a};
	__asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x22};
	__asm {__emit 0x10}; __asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x47}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x61};
	__asm {__emit 0x0}; __asm {__emit 0x74}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_VM_EMUL_VM_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xe3}; __asm {__emit 0x9a};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x2b}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x0};
	__asm {__emit 0x64}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHANGE_CPU_SHELL()
 {
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x6f}; __asm {__emit 0x90};
	__asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x2c};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x50};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf2};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xc9};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xcc}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10};
	__asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xc0};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x20}; __asm {__emit 0x10};
	__asm {__emit 0xb1}; __asm {__emit 0x19}; __asm {__emit 0x21}; __asm {__emit 0x10}; __asm {__emit 0xb0};
	__asm {__emit 0x19}; __asm {__emit 0x20}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x22}; __asm {__emit 0x10}; __asm {__emit 0xbd}; __asm {__emit 0x19}; __asm {__emit 0x1b};
	__asm {__emit 0x10}; __asm {__emit 0x8e}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10};
	__asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x2c}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10}; __asm {__emit 0xed};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfd};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xcc}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xbd}; __asm {__emit 0x19};
	__asm {__emit 0x23}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19}; __asm {__emit 0x20}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x1b}; __asm {__emit 0x10}; __asm {__emit 0x8e};
	__asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x2c}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x50}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xb6};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd2}; __asm {__emit 0x19};
	__asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe3};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa1};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xd2}; __asm {__emit 0x19};
	__asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10};
	__asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xcc};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10};
	__asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xbc};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x21};
	__asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x20}; __asm {__emit 0x10};
	__asm {__emit 0xe2}; __asm {__emit 0x19}; __asm {__emit 0x22}; __asm {__emit 0x10}; __asm {__emit 0xb7};
	__asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x1b}; __asm {__emit 0x10}; __asm {__emit 0x8e}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x2c}; __asm {__emit 0x10};
	__asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xc9};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xcd};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xcc}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1};
	__asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x22}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x23}; __asm {__emit 0x10}; __asm {__emit 0xb0}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19}; __asm {__emit 0x20};
	__asm {__emit 0x10}; __asm {__emit 0xb1}; __asm {__emit 0x19}; __asm {__emit 0x1b}; __asm {__emit 0x10};
	__asm {__emit 0x8e}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x2c}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfd}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd2};
	__asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xd2};
	__asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xcc}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xbc}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x25};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x22}; __asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10};
	__asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xbd};
	__asm {__emit 0x19}; __asm {__emit 0x1b}; __asm {__emit 0x10}; __asm {__emit 0x8e}; __asm {__emit 0x19};
	__asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x2c};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x50};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf2};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xc9};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xcc}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10};
	__asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xc0};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x23}; __asm {__emit 0x10}; __asm {__emit 0xb1}; __asm {__emit 0x19};
	__asm {__emit 0x23}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x1b};
	__asm {__emit 0x10}; __asm {__emit 0x8e}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10};
	__asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x2c}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10}; __asm {__emit 0xed};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfd};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xcc}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x1b}; __asm {__emit 0x10}; __asm {__emit 0x8e};
	__asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x2c}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x50}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xb6};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd2}; __asm {__emit 0x19};
	__asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe3};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa1};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xd2}; __asm {__emit 0x19};
	__asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10};
	__asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xcc};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10};
	__asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xbc};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x1b}; __asm {__emit 0x10}; __asm {__emit 0x8e}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x2c}; __asm {__emit 0x10};
	__asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xc9};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xcd};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xcc}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1};
	__asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x22}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x25};
	__asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x1b}; __asm {__emit 0x10};
	__asm {__emit 0x8e}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x2c}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfd}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd2};
	__asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xd2};
	__asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xcc}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xbc}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x22};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x22};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x1b}; __asm {__emit 0x10}; __asm {__emit 0x8e}; __asm {__emit 0x19};
	__asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x2c};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x50};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf2};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xc9};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xcc}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10};
	__asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xc0};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x22}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0xb0};
	__asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x1b};
	__asm {__emit 0x10}; __asm {__emit 0x8e}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10};
	__asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x2c}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10}; __asm {__emit 0xed};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfd};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xcc}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x22}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x21}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x22};
	__asm {__emit 0x10}; __asm {__emit 0xbc}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x0};
	__asm {__emit 0x37}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHANGE_CPU_Snapdragon_MSM8974()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x65}; __asm {__emit 0x97};
	__asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x2c};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x50};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x74};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xcc}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x27}; __asm {__emit 0x10};
	__asm {__emit 0xb3}; __asm {__emit 0x19}; __asm {__emit 0x23}; __asm {__emit 0x10}; __asm {__emit 0xb1};
	__asm {__emit 0x19}; __asm {__emit 0x27}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19};
	__asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x1b}; __asm {__emit 0x10}; __asm {__emit 0x8e}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x2c}; __asm {__emit 0x10};
	__asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xd2};
	__asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xcc}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xb2};
	__asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19};
	__asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c};
	__asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb3}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x27}; __asm {__emit 0x10};
	__asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xb1};
	__asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19};
	__asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19};
	__asm {__emit 0x21}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x27};
	__asm {__emit 0x10}; __asm {__emit 0xb3}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10};
	__asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x22}; __asm {__emit 0x10}; __asm {__emit 0x89};
	__asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10};
	__asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19};
	__asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19};
	__asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb0};
	__asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x53};
	__asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10};
	__asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19};
	__asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40};
	__asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1};
	__asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd};
	__asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x2f}; __asm {__emit 0x10}; __asm {__emit 0xb7};
	__asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb0}; __asm {__emit 0x19};
	__asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xb1}; __asm {__emit 0x19}; __asm {__emit 0x25};
	__asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10};
	__asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10};
	__asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10};
	__asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb7};
	__asm {__emit 0x19}; __asm {__emit 0x22}; __asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19};
	__asm {__emit 0x21}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c};
	__asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19};
	__asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0x89};
	__asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10};
	__asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19};
	__asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19};
	__asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19};
	__asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40};
	__asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1};
	__asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd};
	__asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb0};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10};
	__asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10};
	__asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10};
	__asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb0}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c};
	__asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb0}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19};
	__asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb0}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x30}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHANGE_CPU_Snapdragon_MSM8994()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x65}; __asm {__emit 0x97};
	__asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x2c};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x50};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x74};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xcc}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x27}; __asm {__emit 0x10};
	__asm {__emit 0xb3}; __asm {__emit 0x19}; __asm {__emit 0x23}; __asm {__emit 0x10}; __asm {__emit 0xb1};
	__asm {__emit 0x19}; __asm {__emit 0x27}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19};
	__asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x1b}; __asm {__emit 0x10}; __asm {__emit 0x8e}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x2c}; __asm {__emit 0x10};
	__asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xd2};
	__asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xcc}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xb2};
	__asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19};
	__asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c};
	__asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb3}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x27}; __asm {__emit 0x10};
	__asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xb1};
	__asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19};
	__asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19};
	__asm {__emit 0x21}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x27};
	__asm {__emit 0x10}; __asm {__emit 0xb3}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10};
	__asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x22}; __asm {__emit 0x10}; __asm {__emit 0x89};
	__asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10};
	__asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19};
	__asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19};
	__asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb0};
	__asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x53};
	__asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10};
	__asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19};
	__asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40};
	__asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1};
	__asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd};
	__asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x2f}; __asm {__emit 0x10}; __asm {__emit 0xb7};
	__asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb0}; __asm {__emit 0x19};
	__asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xb1}; __asm {__emit 0x19}; __asm {__emit 0x25};
	__asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10};
	__asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10};
	__asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10};
	__asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb7};
	__asm {__emit 0x19}; __asm {__emit 0x22}; __asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19};
	__asm {__emit 0x2f}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c};
	__asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19};
	__asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0x89};
	__asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10};
	__asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19};
	__asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19};
	__asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19};
	__asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40};
	__asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1};
	__asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd};
	__asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb0};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10};
	__asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10};
	__asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10};
	__asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb0}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c};
	__asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb0}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19};
	__asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb0}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x30}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHANGE_CPU_Snapdragon_MSM8996()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x65}; __asm {__emit 0x97};
	__asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x2c};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x50};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x74};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xcc}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x27}; __asm {__emit 0x10};
	__asm {__emit 0xb3}; __asm {__emit 0x19}; __asm {__emit 0x23}; __asm {__emit 0x10}; __asm {__emit 0xb1};
	__asm {__emit 0x19}; __asm {__emit 0x27}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19};
	__asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x1b}; __asm {__emit 0x10}; __asm {__emit 0x8e}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x2c}; __asm {__emit 0x10};
	__asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xd2};
	__asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xcc}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xb2};
	__asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19};
	__asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c};
	__asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb3}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x27}; __asm {__emit 0x10};
	__asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xb1};
	__asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19};
	__asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19};
	__asm {__emit 0x21}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x27};
	__asm {__emit 0x10}; __asm {__emit 0xb3}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10};
	__asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x22}; __asm {__emit 0x10}; __asm {__emit 0x89};
	__asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10};
	__asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19};
	__asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19};
	__asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb0};
	__asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x53};
	__asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10};
	__asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19};
	__asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40};
	__asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1};
	__asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd};
	__asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x2f}; __asm {__emit 0x10}; __asm {__emit 0xb7};
	__asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb0}; __asm {__emit 0x19};
	__asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xb1}; __asm {__emit 0x19}; __asm {__emit 0x25};
	__asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10};
	__asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10};
	__asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10};
	__asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb7};
	__asm {__emit 0x19}; __asm {__emit 0x20}; __asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19};
	__asm {__emit 0x2f}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c};
	__asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19};
	__asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0x89};
	__asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10};
	__asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19};
	__asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19};
	__asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19};
	__asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40};
	__asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1};
	__asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd};
	__asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb0};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10};
	__asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10};
	__asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10};
	__asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb0}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c};
	__asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb0}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19};
	__asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb0}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x30}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHANGE_CPU_Snapdragon_MSM8998()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x65}; __asm {__emit 0x97};
	__asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x2c};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x50};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x74};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xd2}; __asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xcc}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x27}; __asm {__emit 0x10};
	__asm {__emit 0xb3}; __asm {__emit 0x19}; __asm {__emit 0x23}; __asm {__emit 0x10}; __asm {__emit 0xb1};
	__asm {__emit 0x19}; __asm {__emit 0x27}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19};
	__asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x1b}; __asm {__emit 0x10}; __asm {__emit 0x8e}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x2c}; __asm {__emit 0x10};
	__asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xd2};
	__asm {__emit 0x19}; __asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xcc}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xb2};
	__asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19};
	__asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c};
	__asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb3}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x27}; __asm {__emit 0x10};
	__asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xb1};
	__asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19};
	__asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19};
	__asm {__emit 0x21}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x27};
	__asm {__emit 0x10}; __asm {__emit 0xb3}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10};
	__asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x22}; __asm {__emit 0x10}; __asm {__emit 0x89};
	__asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10};
	__asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19};
	__asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19};
	__asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb0};
	__asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x53};
	__asm {__emit 0x10}; __asm {__emit 0xb2}; __asm {__emit 0x19}; __asm {__emit 0x50}; __asm {__emit 0x10};
	__asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19};
	__asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40};
	__asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1};
	__asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd};
	__asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x2f}; __asm {__emit 0x10}; __asm {__emit 0xb7};
	__asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb0}; __asm {__emit 0x19};
	__asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xb1}; __asm {__emit 0x19}; __asm {__emit 0x25};
	__asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10};
	__asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10};
	__asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10};
	__asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb7};
	__asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19};
	__asm {__emit 0x2f}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c};
	__asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19};
	__asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0x89};
	__asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10};
	__asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19};
	__asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19};
	__asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19};
	__asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40};
	__asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1};
	__asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd};
	__asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb0};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xbe};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc2};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10};
	__asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46}; __asm {__emit 0x10};
	__asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10};
	__asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb0}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19}; __asm {__emit 0x1c};
	__asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x5f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb0}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0x89}; __asm {__emit 0x19};
	__asm {__emit 0x1c}; __asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10};
	__asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xc6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x5f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x46}; __asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5b};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x5e}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19};
	__asm {__emit 0x43}; __asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x52};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb0}; __asm {__emit 0x19}; __asm {__emit 0x39};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x30}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_VM_LOG_PATH_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xff}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xc8};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x40};
	__asm {__emit 0x10}; __asm {__emit 0xc6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x0}; __asm {__emit 0x67}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_PROCESS_ID()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc8}; __asm {__emit 0x9a};
	__asm {__emit 0x46}; __asm {__emit 0x62}; __asm {__emit 0xeb}; __asm {__emit 0x7a}; __asm {__emit 0x73};
	__asm {__emit 0x63}; __asm {__emit 0xf7}; __asm {__emit 0x39}; __asm {__emit 0x49}; __asm {__emit 0x44};
	__asm {__emit 0x3a}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_ADB_AUTO_SORT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xeb}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xf3};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x0}; __asm {__emit 0x64}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GAME_VERSION_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xd3}; __asm {__emit 0x9a};
	__asm {__emit 0x5c}; __asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0x5e};
	__asm {__emit 0x62}; __asm {__emit 0xa8}; __asm {__emit 0x7e}; __asm {__emit 0x3e}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x29};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_GAME_VERSION_FORMAT2()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x9b}; __asm {__emit 0x9a};
	__asm {__emit 0x1b}; __asm {__emit 0x5e}; __asm {__emit 0xab}; __asm {__emit 0x7c}; __asm {__emit 0x17};
	__asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x6f}; __asm {__emit 0x5c}; __asm {__emit 0x80};
	__asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0x5e}; __asm {__emit 0x62}; __asm {__emit 0xa8};
	__asm {__emit 0x7e}; __asm {__emit 0x4d}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd9}; __asm {__emit 0x19}; __asm {__emit 0x3a};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x7c}; __asm {__emit 0x17}; __asm {__emit 0x73};
	__asm {__emit 0xcc}; __asm {__emit 0x6b}; __asm {__emit 0x3a}; __asm {__emit 0x77}; __asm {__emit 0xdf};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x4b}; __asm {__emit 0x10}; __asm {__emit 0xac}; __asm {__emit 0x19}; __asm {__emit 0x51};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf2};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x68};
	__asm {__emit 0x0}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GAME_VERSION_TEXT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xd5}; __asm {__emit 0x9a};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xaa};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x74}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GAME_IS_NOT_INSTALLED()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf9}; __asm {__emit 0x9a};
	__asm {__emit 0x5c}; __asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0x84};
	__asm {__emit 0x7c}; __asm {__emit 0x8d}; __asm {__emit 0x7e}; __asm {__emit 0x9f}; __asm {__emit 0x4b};
	__asm {__emit 0x59}; __asm {__emit 0x91}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc3};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GAME_IS_NOT_INSTALLED2()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc9}; __asm {__emit 0x9a};
	__asm {__emit 0x5c}; __asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0x84};
	__asm {__emit 0x7c}; __asm {__emit 0xd}; __asm {__emit 0x42}; __asm {__emit 0xdd}; __asm {__emit 0x88};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_VERSIONNAME_PREFIX()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xdb}; __asm {__emit 0x9a};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xca};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x0}; __asm {__emit 0x3d}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GET_GAME_VERSION_CMD()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x4b}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x7d}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x6a};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x70}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xca}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x28}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x0}; __asm {__emit 0x73};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_EMULATOR_PATH_INCORRECT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x8f}; __asm {__emit 0x9a};
	__asm {__emit 0x37}; __asm {__emit 0x7a}; __asm {__emit 0x68}; __asm {__emit 0x7d}; __asm {__emit 0x7e};
	__asm {__emit 0x46}; __asm {__emit 0x6b}; __asm {__emit 0x94}; __asm {__emit 0x87}; __asm {__emit 0x4f};
	__asm {__emit 0x89}; __asm {__emit 0x57}; __asm {__emit 0x75}; __asm {__emit 0x7b}; __asm {__emit 0x3e};
	__asm {__emit 0x61}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc1}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x0}; __asm {__emit 0x29};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_CHANGE_FPS_CMD()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x85}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9};
	__asm {__emit 0x19}; __asm {__emit 0x3b}; __asm {__emit 0x10}; __asm {__emit 0xe2}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xb0}; __asm {__emit 0x19}; __asm {__emit 0x30}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_FPS_ALERT_MESSAGE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x7}; __asm {__emit 0x9a};
	__asm {__emit 0x60}; __asm {__emit 0x65}; __asm {__emit 0xc9}; __asm {__emit 0x4b}; __asm {__emit 0x56};
	__asm {__emit 0x4e}; __asm {__emit 0x3}; __asm {__emit 0x6a}; __asm {__emit 0x3b}; __asm {__emit 0x9a};
	__asm {__emit 0xea}; __asm {__emit 0x66}; __asm {__emit 0x39}; __asm {__emit 0x83}; __asm {__emit 0x20};
	__asm {__emit 0x93}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xac}; __asm {__emit 0x4e}; __asm {__emit 0x56}; __asm {__emit 0x4e};
	__asm {__emit 0x3}; __asm {__emit 0x6a}; __asm {__emit 0x22}; __asm {__emit 0x10}; __asm {__emit 0xb4};
	__asm {__emit 0x19}; __asm {__emit 0x92}; __asm {__emit 0x66}; __asm {__emit 0x44}; __asm {__emit 0x6b};
	__asm {__emit 0x5d}; __asm {__emit 0x71}; __asm {__emit 0x8f}; __asm {__emit 0x57}; __asm {__emit 0x24};
	__asm {__emit 0x80}; __asm {__emit 0xc8}; __asm {__emit 0x91}; __asm {__emit 0x90}; __asm {__emit 0x5e};
	__asm {__emit 0xae}; __asm {__emit 0x48}; __asm {__emit 0x0}; __asm {__emit 0x43}; __asm {__emit 0xa8};
	__asm {__emit 0x19}; __asm {__emit 0x94}; __asm {__emit 0x49}; __asm {__emit 0x18}; __asm {__emit 0x7e};
	__asm {__emit 0x58}; __asm {__emit 0x5f}; __asm {__emit 0x38}; __asm {__emit 0x7c}; __asm {__emit 0x56};
	__asm {__emit 0x4e}; __asm {__emit 0x3}; __asm {__emit 0x6a}; __asm {__emit 0x22}; __asm {__emit 0x10};
	__asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0x83};
	__asm {__emit 0x45}; __asm {__emit 0x15}; __asm {__emit 0x77}; __asm {__emit 0x7e}; __asm {__emit 0x48};
	__asm {__emit 0xe8}; __asm {__emit 0x63}; __asm {__emit 0x80}; __asm {__emit 0x4d}; __asm {__emit 0x38};
	__asm {__emit 0x6a}; __asm {__emit 0x89}; __asm {__emit 0x57}; __asm {__emit 0xf9}; __asm {__emit 0x43};
	__asm {__emit 0x94}; __asm {__emit 0x81}; __asm {__emit 0x8f}; __asm {__emit 0x75}; __asm {__emit 0x0};
	__asm {__emit 0x6f}; __asm {__emit 0x59}; __asm {__emit 0x45}; __asm {__emit 0xc8}; __asm {__emit 0x81};
	__asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0x6}; __asm {__emit 0x40}; __asm {__emit 0x8a};
	__asm {__emit 0x77}; __asm {__emit 0x5c}; __asm {__emit 0x83}; __asm {__emit 0xaa}; __asm {__emit 0x75};
	__asm {__emit 0xc4}; __asm {__emit 0x47}; __asm {__emit 0x91}; __asm {__emit 0x63}; __asm {__emit 0xb0};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19};
	__asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43};
	__asm {__emit 0x10}; __asm {__emit 0xe4}; __asm {__emit 0x4a}; __asm {__emit 0x3e}; __asm {__emit 0x65};
	__asm {__emit 0x83}; __asm {__emit 0x45}; __asm {__emit 0x88}; __asm {__emit 0x48}; __asm {__emit 0x24};
	__asm {__emit 0x4b}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x7f};
	__asm {__emit 0x30}; __asm {__emit 0x44}; __asm {__emit 0xc5}; __asm {__emit 0x48}; __asm {__emit 0x27};
	__asm {__emit 0x9a}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0x83};
	__asm {__emit 0x45}; __asm {__emit 0x56}; __asm {__emit 0x4e}; __asm {__emit 0x3}; __asm {__emit 0x6a};
	__asm {__emit 0xf8}; __asm {__emit 0x5f}; __asm {__emit 0xbd}; __asm {__emit 0x7c}; __asm {__emit 0xac};
	__asm {__emit 0x60}; __asm {__emit 0xb0}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xbb}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x4f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xca}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x0}; __asm {__emit 0x3f};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_ALERT_CAPTION()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0x66}; __asm {__emit 0x8b}; __asm {__emit 0x4a}; __asm {__emit 0x54}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_NOTICE_URL()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x93}; __asm {__emit 0x9a};
	__asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x2c}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xf3};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x70}; __asm {__emit 0x10}; __asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x6c};
	__asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10};
	__asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xaa};
	__asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xbb}; __asm {__emit 0x19}; __asm {__emit 0x60};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x0}; __asm {__emit 0x3d}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_EXE_EXTENSION()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcb}; __asm {__emit 0x9a};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x0}; __asm {__emit 0x65}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_URL_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xed}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xd7}; __asm {__emit 0x19}; __asm {__emit 0x30}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xb9}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x30};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x49}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf1};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x2b}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_NOT_SETTED()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc5}; __asm {__emit 0x9a};
	__asm {__emit 0x84}; __asm {__emit 0x7c}; __asm {__emit 0xa9}; __asm {__emit 0x93}; __asm {__emit 0x9a};
	__asm {__emit 0x5b}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_VBOXMANAGE_GET_CPU()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x27}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xbe}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd4};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xfc};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xd2}; __asm {__emit 0x19};
	__asm {__emit 0x54}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xcd}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xd4}; __asm {__emit 0x19}; __asm {__emit 0x43}; __asm {__emit 0x10};
	__asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xcc};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19}; __asm {__emit 0x46};
	__asm {__emit 0x10}; __asm {__emit 0xd1}; __asm {__emit 0x19}; __asm {__emit 0x5f}; __asm {__emit 0x10};
	__asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xbc};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19};
	__asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x22}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x28}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x25};
	__asm {__emit 0x0}; __asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_VALUE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcf}; __asm {__emit 0x9a};
	__asm {__emit 0x40}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x0};
	__asm {__emit 0x3a}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_MOMO_CONFIG_FILE_NAME_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x81}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x4a};
	__asm {__emit 0x10}; __asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xd8};
	__asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x70};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xd8}; __asm {__emit 0x19}; __asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x70}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x67};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_MODULE_NAME_LIST()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc3}; __asm {__emit 0x92};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19};
	__asm {__emit 0x7d}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0xb6};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a};
	__asm {__emit 0x10}; __asm {__emit 0xef}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10};
	__asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19};
	__asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10};
	__asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10};
	__asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xb7};
	__asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x22};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19};
	__asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x6f};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xfd};
	__asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xf2};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xed};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xf3};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xaa};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xe2}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10};
	__asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x61}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19};
	__asm {__emit 0x7d}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x61};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe2};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x70}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8};
	__asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0xb6};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a};
	__asm {__emit 0x10}; __asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x49}; __asm {__emit 0x10}; __asm {__emit 0xb7};
	__asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10};
	__asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xed};
	__asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xf3};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10};
	__asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19};
	__asm {__emit 0x61}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10}; __asm {__emit 0xb6};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a};
	__asm {__emit 0x10}; __asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a};
	__asm {__emit 0x10}; __asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x70}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x70};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xf3}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xf5}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xe2}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xf1};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xa8}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x27}; __asm {__emit 0x10}; __asm {__emit 0xb5};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x61}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10};
	__asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xa8}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x7d}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x21};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xef}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xf2}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xee}; __asm {__emit 0x19}; __asm {__emit 0x7d}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf1}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x7e};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a};
	__asm {__emit 0x10}; __asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10};
	__asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf3};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xef}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10};
	__asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xa8}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7e};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf2};
	__asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19}; __asm {__emit 0x70}; __asm {__emit 0x10};
	__asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xf1};
	__asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19};
	__asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xa8};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x10};
	__asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x27}; __asm {__emit 0x10}; __asm {__emit 0xaa};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10};
	__asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xb7};
	__asm {__emit 0x19}; __asm {__emit 0x24}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a};
	__asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19}; __asm {__emit 0x61}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x3a};
	__asm {__emit 0x10}; __asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xa8}; __asm {__emit 0x19}; __asm {__emit 0x7c}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xbd}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x70}; __asm {__emit 0x10};
	__asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xb6}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xb5}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x3a}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x61}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa8}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xb5}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10};
	__asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x6c};
	__asm {__emit 0x0}; __asm {__emit 0x2c}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_AUTO_TOOL_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcd}; __asm {__emit 0x9a};
	__asm {__emit 0xbd}; __asm {__emit 0x77}; __asm {__emit 0xcf}; __asm {__emit 0x57}; __asm {__emit 0x21};
	__asm {__emit 0x9c}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_INT_FORMAT_STR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0x25}; __asm {__emit 0x0}; __asm {__emit 0x64}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_UpperS_STRING_FORMAT_STR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0x25}; __asm {__emit 0x0}; __asm {__emit 0x53}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_LowerS_STRING_FORMAT_STR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0x25}; __asm {__emit 0x0}; __asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_FOUR_INT_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xd5}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x38};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xe0};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CLOSE_ALL_SOCKET()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf3}; __asm {__emit 0x9a};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xef};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x2a}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x0}; __asm {__emit 0x3e}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_ACCEPT_GAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xe1}; __asm {__emit 0x9a};
	__asm {__emit 0xb3}; __asm {__emit 0x73}; __asm {__emit 0x53}; __asm {__emit 0x4a}; __asm {__emit 0x5c};
	__asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0x3e}; __asm {__emit 0x10};
	__asm {__emit 0xc5}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x71};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CONNECT_NEW_GAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xed}; __asm {__emit 0x9a};
	__asm {__emit 0x35}; __asm {__emit 0x80}; __asm {__emit 0x21}; __asm {__emit 0x7a}; __asm {__emit 0xa6};
	__asm {__emit 0x75}; __asm {__emit 0xce}; __asm {__emit 0x89}; __asm {__emit 0x24}; __asm {__emit 0x72};
	__asm {__emit 0xac}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x61}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x29};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CONNECT_MANAGER()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x81}; __asm {__emit 0x9a};
	__asm {__emit 0x35}; __asm {__emit 0x80}; __asm {__emit 0x21}; __asm {__emit 0x7a}; __asm {__emit 0xb7};
	__asm {__emit 0x6b}; __asm {__emit 0x82}; __asm {__emit 0x6d}; __asm {__emit 0xf3}; __asm {__emit 0x4d};
	__asm {__emit 0xf3}; __asm {__emit 0x48}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc7};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x29};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_MANAGER_CONNECT_LOST()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x8b}; __asm {__emit 0x9a};
	__asm {__emit 0xa1}; __asm {__emit 0x75}; __asm {__emit 0xf}; __asm {__emit 0x8c}; __asm {__emit 0xb7};
	__asm {__emit 0x6b}; __asm {__emit 0x82}; __asm {__emit 0x6d}; __asm {__emit 0xf3}; __asm {__emit 0x4d};
	__asm {__emit 0xf3}; __asm {__emit 0x48}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc9};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xed};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x0};
	__asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_RECEIVE_SKILL()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xfb}; __asm {__emit 0x9a};
	__asm {__emit 0x96}; __asm {__emit 0x72}; __asm {__emit 0x79}; __asm {__emit 0x99}; __asm {__emit 0xe2};
	__asm {__emit 0x76}; __asm {__emit 0x34}; __asm {__emit 0x7c}; __asm {__emit 0x3e}; __asm {__emit 0x10};
	__asm {__emit 0xd6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xd7}; __asm {__emit 0x19}; __asm {__emit 0x7d}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc7}; __asm {__emit 0x19};
	__asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x0}; __asm {__emit 0x29};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_MINI_DG_CLEAR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xff}; __asm {__emit 0x9a};
	__asm {__emit 0xe1}; __asm {__emit 0x9f}; __asm {__emit 0x37}; __asm {__emit 0x40}; __asm {__emit 0x79};
	__asm {__emit 0x42}; __asm {__emit 0xa8}; __asm {__emit 0x7e}; __asm {__emit 0x9a}; __asm {__emit 0x4b};
	__asm {__emit 0x94}; __asm {__emit 0x7b}; __asm {__emit 0x4d}; __asm {__emit 0x10}; __asm {__emit 0xa1};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xd9}; __asm {__emit 0x19};
	__asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc9}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x52}; __asm {__emit 0x10}; __asm {__emit 0xf1};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x55}; __asm {__emit 0x10};
	__asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x0}; __asm {__emit 0x29}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_DAILY_DG_CLEAR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xfd}; __asm {__emit 0x9a};
	__asm {__emit 0x24}; __asm {__emit 0x80}; __asm {__emit 0xe1}; __asm {__emit 0x48}; __asm {__emit 0xd9};
	__asm {__emit 0x7b}; __asm {__emit 0x61}; __asm {__emit 0x7c}; __asm {__emit 0x79}; __asm {__emit 0x42};
	__asm {__emit 0xa8}; __asm {__emit 0x7e}; __asm {__emit 0x4d}; __asm {__emit 0x10}; __asm {__emit 0xa1};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xd9}; __asm {__emit 0x19};
	__asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc1}; __asm {__emit 0x19}; __asm {__emit 0x78};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xc0};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xc0}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19};
	__asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CREATE_CHARACTER()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xd7}; __asm {__emit 0x9a};
	__asm {__emit 0x63}; __asm {__emit 0x42}; __asm {__emit 0x7e}; __asm {__emit 0x47}; __asm {__emit 0xc4};
	__asm {__emit 0x99}; __asm {__emit 0xf6}; __asm {__emit 0x9b}; __asm {__emit 0x1b}; __asm {__emit 0x44};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x2c}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x25}; __asm {__emit 0x0}; __asm {__emit 0x73}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_SETTING_APPLIED()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xfb}; __asm {__emit 0x9a};
	__asm {__emit 0x6}; __asm {__emit 0x72}; __asm {__emit 0x1b}; __asm {__emit 0x4b}; __asm {__emit 0xcb};
	__asm {__emit 0x5f}; __asm {__emit 0xdc}; __asm {__emit 0x42}; __asm {__emit 0xa6}; __asm {__emit 0x75};
	__asm {__emit 0xa9}; __asm {__emit 0x93}; __asm {__emit 0x78}; __asm {__emit 0x6f}; __asm {__emit 0xac};
	__asm {__emit 0x19}; __asm {__emit 0x58}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x61}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x0}; __asm {__emit 0x29};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_APPLY_NEW_SETTING()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x95}; __asm {__emit 0x9a};
	__asm {__emit 0x6}; __asm {__emit 0x72}; __asm {__emit 0x1b}; __asm {__emit 0x4b}; __asm {__emit 0xcb};
	__asm {__emit 0x5f}; __asm {__emit 0xdc}; __asm {__emit 0x42}; __asm {__emit 0xa6}; __asm {__emit 0x75};
	__asm {__emit 0xa9}; __asm {__emit 0x93}; __asm {__emit 0x78}; __asm {__emit 0x6f}; __asm {__emit 0xa8};
	__asm {__emit 0x19}; __asm {__emit 0x37}; __asm {__emit 0x7a}; __asm {__emit 0x68}; __asm {__emit 0x7d};
	__asm {__emit 0x7e}; __asm {__emit 0x46}; __asm {__emit 0xae}; __asm {__emit 0x7e}; __asm {__emit 0x49};
	__asm {__emit 0x45}; __asm {__emit 0x51}; __asm {__emit 0x4b}; __asm {__emit 0x3e}; __asm {__emit 0x10};
	__asm {__emit 0xc2}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xed};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xfd}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x29};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CN_NO()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0xe8}; __asm {__emit 0x7d}; __asm {__emit 0x5f}; __asm {__emit 0x86}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CN_USER_ID()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0x61}; __asm {__emit 0x53}; __asm {__emit 0x5f}; __asm {__emit 0x86}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CN_USER_PWD()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0xc6}; __asm {__emit 0x5b}; __asm {__emit 0xbc}; __asm {__emit 0x78}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CN_REGION()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0x30}; __asm {__emit 0x57}; __asm {__emit 0x40}; __asm {__emit 0x53}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CN_SERVER()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc5}; __asm {__emit 0x9a};
	__asm {__emit 0x1b}; __asm {__emit 0x77}; __asm {__emit 0x5d}; __asm {__emit 0x4b}; __asm {__emit 0x68};
	__asm {__emit 0x56}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_CN_PARTY()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0x44}; __asm {__emit 0x7d}; __asm {__emit 0x8a}; __asm {__emit 0x96}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CN_STATUS()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0xc0}; __asm {__emit 0x72}; __asm {__emit 0x4b}; __asm {__emit 0x61}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CN_TIME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0x42}; __asm {__emit 0x66}; __asm {__emit 0x93}; __asm {__emit 0x95}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CN_LOG()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0xe5}; __asm {__emit 0x65}; __asm {__emit 0x8c}; __asm {__emit 0x8a}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CPU_CORE_CNT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcf}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x55};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x0};
	__asm {__emit 0x65}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_RECOMMEND()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcb}; __asm {__emit 0x9a};
	__asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0x7e}; __asm {__emit 0x47}; __asm {__emit 0x70};
	__asm {__emit 0x8b}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_MEMORY_CNT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc5}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x4d};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_TOTAL()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc7}; __asm {__emit 0x9a};
	__asm {__emit 0x68}; __asm {__emit 0x51}; __asm {__emit 0xe8}; __asm {__emit 0x90}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_THREE_STR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xd7}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x45}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xa1};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x29}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_MAC_STR_FORMAT()
{
	__asm {__emit 0x55};__asm {__emit 0x8b};__asm {__emit 0xec};__asm {__emit 0xde};__asm {__emit 0x9a};
__asm {__emit 0x33};__asm {__emit 0x20};__asm {__emit 0xb6};__asm {__emit 0x41};__asm {__emit 0x3b};
__asm {__emit 0x35};__asm {__emit 0xb4};__asm {__emit 0x2b};__asm {__emit 0x4e};__asm {__emit 0x3d};
__asm {__emit 0xa1};__asm {__emit 0x29};__asm {__emit 0x24};__asm {__emit 0x48};__asm {__emit 0xa9};
__asm {__emit 0x3c};__asm {__emit 0x26};__asm {__emit 0x22};__asm {__emit 0xdc};__asm {__emit 0x34};
__asm {__emit 0x33};__asm {__emit 0x20};__asm {__emit 0xb6};__asm {__emit 0x41};__asm {__emit 0x3b};
__asm {__emit 0x35};__asm {__emit 0xb4};__asm {__emit 0x2b};__asm {__emit 0x58};__asm {__emit 0x8b};
__asm {__emit 0xe5};__asm {__emit 0x5d};__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_MAC_STR_FORMAT_W()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf9}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xdc}; __asm {__emit 0x19}; __asm {__emit 0x3b}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6};
	__asm {__emit 0x19}; __asm {__emit 0x4e}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xdc}; __asm {__emit 0x19}; __asm {__emit 0x3b}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6};
	__asm {__emit 0x19}; __asm {__emit 0x4e}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x24};
	__asm {__emit 0x10}; __asm {__emit 0xdc}; __asm {__emit 0x19}; __asm {__emit 0x3b}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb6};
	__asm {__emit 0x19}; __asm {__emit 0x58}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_FOUR_INT_LOWER_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc8}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x74}; __asm {__emit 0xaa}; __asm {__emit 0x3c}; __asm {__emit 0x72};
	__asm {__emit 0x3e}; __asm {__emit 0xa1}; __asm {__emit 0x7d}; __asm {__emit 0x2e}; __asm {__emit 0x25};
	__asm {__emit 0x64}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_EMUL_HALTED()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xaf}; __asm {__emit 0x9a};
	__asm {__emit 0x37}; __asm {__emit 0x7a}; __asm {__emit 0x68}; __asm {__emit 0x7d}; __asm {__emit 0x7e};
	__asm {__emit 0x46}; __asm {__emit 0xd8}; __asm {__emit 0x49}; __asm {__emit 0x74}; __asm {__emit 0x7b};
	__asm {__emit 0x61}; __asm {__emit 0x44}; __asm {__emit 0x4a}; __asm {__emit 0x5f}; __asm {__emit 0xa8};
	__asm {__emit 0x19}; __asm {__emit 0xdd}; __asm {__emit 0x9a}; __asm {__emit 0x49}; __asm {__emit 0x88};
	__asm {__emit 0xa6}; __asm {__emit 0x75}; __asm {__emit 0xdb}; __asm {__emit 0x4c}; __asm {__emit 0xc3};
	__asm {__emit 0x42}; __asm {__emit 0xdf}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x5b}; __asm {__emit 0x10}; __asm {__emit 0xc6};
	__asm {__emit 0x19}; __asm {__emit 0x4b}; __asm {__emit 0x10}; __asm {__emit 0xac}; __asm {__emit 0x19};
	__asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x63};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xa8}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xd6};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xf1};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x0}; __asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CHANGE_CPU_INFO()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x25}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9};
	__asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x31}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xa8};
	__asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xf3}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa2}; __asm {__emit 0x19};
	__asm {__emit 0x30}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x3b}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x6f}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x7b};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x74}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19};
	__asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe2};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe2}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xa3}; __asm {__emit 0x19}; __asm {__emit 0x22}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_ADB_EXE_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcd}; __asm {__emit 0x9a};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x74};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_INT_STR_INT_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcd}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x49}; __asm {__emit 0x10};
	__asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_str_STR_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xcb}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x25};
	__asm {__emit 0x0}; __asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_EXECUTE_SSR_LOG()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xeb}; __asm {__emit 0x9a};
	__asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10};
	__asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xef};
	__asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x0}; __asm {__emit 0x72}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_SSR_VPN_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x4b}; __asm {__emit 0x9a};
	__asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xf0};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xfe}; __asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xee}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x7e};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x61}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19};
	__asm {__emit 0x7d}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10};
	__asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x7b}; __asm {__emit 0x10}; __asm {__emit 0xaa};
	__asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xec}; __asm {__emit 0x19}; __asm {__emit 0x63};
	__asm {__emit 0x10}; __asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x61}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x7d}; __asm {__emit 0x10};
	__asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xd7};
	__asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x61};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x6b}; __asm {__emit 0x0}; __asm {__emit 0x73};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};

}

__declspec(naked, noinline)
void	GD_STR_WAIT_VPN_CONNECT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf5}; __asm {__emit 0x9a};
	__asm {__emit 0x41}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x7f}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xe6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa4};
	__asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_INPUT_TAP()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xdd}; __asm {__emit 0x9a};
	__asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xe5};
	__asm {__emit 0x19}; __asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_SLASH_TEMP()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc9}; __asm {__emit 0x9a};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xd0}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x70}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_FORMAT_XML()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xd1}; __asm {__emit 0x9a};
	__asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x49};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x6e}; __asm {__emit 0x10}; __asm {__emit 0xe9};
	__asm {__emit 0x19}; __asm {__emit 0x6c}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_PULL_XML()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x87}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x34}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x0}; __asm {__emit 0x22}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_PUSH_XML()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x87}; __asm {__emit 0x9a};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x36};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xe6};
	__asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa9}; __asm {__emit 0x19};
	__asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x33};
	__asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10};
	__asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xf4};
	__asm {__emit 0x19}; __asm {__emit 0x63}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x34};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xa6}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xa6};
	__asm {__emit 0x19}; __asm {__emit 0x33}; __asm {__emit 0x10}; __asm {__emit 0xf7}; __asm {__emit 0x19};
	__asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x0}; __asm {__emit 0x22}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5};
	__asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_V100_X86_DLL()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xdb}; __asm {__emit 0x9a};
	__asm {__emit 0x60}; __asm {__emit 0x10}; __asm {__emit 0xb5}; __asm {__emit 0x19}; __asm {__emit 0x26};
	__asm {__emit 0x10}; __asm {__emit 0xb4}; __asm {__emit 0x19}; __asm {__emit 0x49}; __asm {__emit 0x10};
	__asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x2e}; __asm {__emit 0x10}; __asm {__emit 0xb2};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19};
	__asm {__emit 0x6c}; __asm {__emit 0x0}; __asm {__emit 0x6c}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_EXPLORER_EXE()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xdb}; __asm {__emit 0x9a};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xfc}; __asm {__emit 0x19}; __asm {__emit 0x66};
	__asm {__emit 0x10}; __asm {__emit 0xe8}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x0}; __asm {__emit 0x65}; __asm {__emit 0x0}; __asm {__emit 0x8b};
	__asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_WINSPOOL_DRV()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xd9}; __asm {__emit 0x9a};
	__asm {__emit 0x4a}; __asm {__emit 0x10}; __asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x7f};
	__asm {__emit 0x10}; __asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10};
	__asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xeb};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x76};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_CODE_SECTION_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc6}; __asm {__emit 0x9a};
	__asm {__emit 0x38}; __asm {__emit 0x64}; __asm {__emit 0xe1}; __asm {__emit 0x61}; __asm {__emit 0x74};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_TVM_SECTION_NAME()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc6}; __asm {__emit 0x9a};
	__asm {__emit 0x38}; __asm {__emit 0x64}; __asm {__emit 0xf2}; __asm {__emit 0x74}; __asm {__emit 0x30};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_RETURN_SYMBOL()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xc1}; __asm {__emit 0x9a};
	__asm {__emit 0x5c}; __asm {__emit 0x6e}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_SSR_VPN_DISCONNECT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xed}; __asm {__emit 0x9a};
	__asm {__emit 0xa1}; __asm {__emit 0x75}; __asm {__emit 0xf}; __asm {__emit 0x8c}; __asm {__emit 0x45};
	__asm {__emit 0x10}; __asm {__emit 0xd7}; __asm {__emit 0x19}; __asm {__emit 0x44}; __asm {__emit 0x10};
	__asm {__emit 0xac}; __asm {__emit 0x19}; __asm {__emit 0x45}; __asm {__emit 0x10}; __asm {__emit 0xd7};
	__asm {__emit 0x19}; __asm {__emit 0x44}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x72}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x65};
	__asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10};
	__asm {__emit 0xea}; __asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x29};
	__asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GAME_NETWORK_ERROR()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0xf7}; __asm {__emit 0x9a};
	__asm {__emit 0x5c}; __asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0xa4};
	__asm {__emit 0x6d}; __asm {__emit 0x6b}; __asm {__emit 0x94}; __asm {__emit 0x39}; __asm {__emit 0x83};
	__asm {__emit 0x20}; __asm {__emit 0x93}; __asm {__emit 0x3e}; __asm {__emit 0x10}; __asm {__emit 0xc3};
	__asm {__emit 0x19}; __asm {__emit 0x77}; __asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19};
	__asm {__emit 0x73}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x58};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xf6};
	__asm {__emit 0x19}; __asm {__emit 0x7d}; __asm {__emit 0x10}; __asm {__emit 0xa4}; __asm {__emit 0x19};
	__asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x0};
	__asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void GD_STR_GET_CONFIG_FAIL()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x9f}; __asm {__emit 0x9a};
	__asm {__emit 0x5c}; __asm {__emit 0x80}; __asm {__emit 0xb6}; __asm {__emit 0x7b}; __asm {__emit 0x5d};
	__asm {__emit 0x80}; __asm {__emit 0xc8}; __asm {__emit 0x91}; __asm {__emit 0x3b}; __asm {__emit 0x5e};
	__asm {__emit 0xf8}; __asm {__emit 0x6f}; __asm {__emit 0x9}; __asm {__emit 0x65}; __asm {__emit 0xab};
	__asm {__emit 0x8a}; __asm {__emit 0xb2}; __asm {__emit 0x9a}; __asm {__emit 0xac}; __asm {__emit 0x19};
	__asm {__emit 0x53}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x64};
	__asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xa4}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xe7};
	__asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10}; __asm {__emit 0xf1}; __asm {__emit 0x19};
	__asm {__emit 0x64}; __asm {__emit 0x10}; __asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x73};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x36}; __asm {__emit 0x10};
	__asm {__emit 0xf3}; __asm {__emit 0x19}; __asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xed};
	__asm {__emit 0x19}; __asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x6e};
	__asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x75}; __asm {__emit 0x10};
	__asm {__emit 0xf1}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xed};
	__asm {__emit 0x19}; __asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19};
	__asm {__emit 0x36}; __asm {__emit 0x10}; __asm {__emit 0xe3}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x0};
	__asm {__emit 0x29}; __asm {__emit 0x0}; __asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d};
	__asm {__emit 0xc3};
}

__declspec(naked, noinline)
void	GD_STR_GET_MY_IP_ADDRESS_URL_FORMAT()
{
	__asm {__emit 0x55}; __asm {__emit 0x8b}; __asm {__emit 0xec}; __asm {__emit 0x55}; __asm {__emit 0x9a};
	__asm {__emit 0x7e}; __asm {__emit 0x10}; __asm {__emit 0xf0}; __asm {__emit 0x19}; __asm {__emit 0x62};
	__asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x2c}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xb5};
	__asm {__emit 0x19}; __asm {__emit 0x26}; __asm {__emit 0x10}; __asm {__emit 0xb7}; __asm {__emit 0x19};
	__asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xb3}; __asm {__emit 0x19}; __asm {__emit 0x27};
	__asm {__emit 0x10}; __asm {__emit 0xaa}; __asm {__emit 0x19}; __asm {__emit 0x22}; __asm {__emit 0x10};
	__asm {__emit 0xbd}; __asm {__emit 0x19}; __asm {__emit 0x38}; __asm {__emit 0x10}; __asm {__emit 0xb7};
	__asm {__emit 0x19}; __asm {__emit 0x27}; __asm {__emit 0x10}; __asm {__emit 0xab}; __asm {__emit 0x19};
	__asm {__emit 0x7f}; __asm {__emit 0x10}; __asm {__emit 0xf4}; __asm {__emit 0x19}; __asm {__emit 0x77};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x72}; __asm {__emit 0x10};
	__asm {__emit 0xf6}; __asm {__emit 0x19}; __asm {__emit 0x39}; __asm {__emit 0x10}; __asm {__emit 0xab};
	__asm {__emit 0x19}; __asm {__emit 0x61}; __asm {__emit 0x10}; __asm {__emit 0xe1}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xe7}; __asm {__emit 0x19}; __asm {__emit 0x79};
	__asm {__emit 0x10}; __asm {__emit 0xe9}; __asm {__emit 0x19}; __asm {__emit 0x73}; __asm {__emit 0x10};
	__asm {__emit 0xab}; __asm {__emit 0x19}; __asm {__emit 0x71}; __asm {__emit 0x10}; __asm {__emit 0xe1};
	__asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19};
	__asm {__emit 0x66}; __asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x72};
	__asm {__emit 0x10}; __asm {__emit 0xe0}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x10};
	__asm {__emit 0xe1}; __asm {__emit 0x19}; __asm {__emit 0x65}; __asm {__emit 0x10}; __asm {__emit 0xf7};
	__asm {__emit 0x19}; __asm {__emit 0x29}; __asm {__emit 0x10}; __asm {__emit 0xa2}; __asm {__emit 0x19};
	__asm {__emit 0x7a}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xe5}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x79}; __asm {__emit 0x10}; __asm {__emit 0xea};
	__asm {__emit 0x19}; __asm {__emit 0x2b}; __asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19};
	__asm {__emit 0x45}; __asm {__emit 0x10}; __asm {__emit 0xa2}; __asm {__emit 0x19}; __asm {__emit 0x75};
	__asm {__emit 0x10}; __asm {__emit 0xed}; __asm {__emit 0x19}; __asm {__emit 0x62}; __asm {__emit 0x10};
	__asm {__emit 0xfd}; __asm {__emit 0x19}; __asm {__emit 0x2b}; __asm {__emit 0x10}; __asm {__emit 0xa1};
	__asm {__emit 0x19}; __asm {__emit 0x45}; __asm {__emit 0x10}; __asm {__emit 0xa2}; __asm {__emit 0x19};
	__asm {__emit 0x78}; __asm {__emit 0x10}; __asm {__emit 0xeb}; __asm {__emit 0x19}; __asm {__emit 0x2b};
	__asm {__emit 0x10}; __asm {__emit 0xa1}; __asm {__emit 0x19}; __asm {__emit 0x64}; __asm {__emit 0x0};
	__asm {__emit 0x8b}; __asm {__emit 0xe5}; __asm {__emit 0x5d}; __asm {__emit 0xc3};
}