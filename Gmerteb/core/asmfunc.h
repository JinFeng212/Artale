#pragma once

extern "C" DWORD64 FnButtonHandlerCommon(__int64 qwParameter, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallwithoutParam(__int64 qwFuncAddress);
extern "C" DWORD64 FnCallwith1Param(__int64 qwParameter, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallwith1ParamCall(__int64 qwParameter, __int64 qwFuncAddress);
extern "C" DWORD64 FnGetValuewith1Param(__int64 qwParameter, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallwith2Param(__int64 qwParameter1, __int64 qwParameter2, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallwith3Param(__int64 qwParameter1, __int64 qwParameter2, __int64 qwParameter3, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallwith3ParamJmp(__int64 qwParameter1, __int64 qwParameter2, __int64 qwParameter3, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallwith4Param(__int64 qwParameter1, __int64 qwParameter2, __int64 qwParameter3, __int64 qwParameter4, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallwith5Param(__int64 qwParameter1, __int64 qwParameter2, __int64 qwParameter3, __int64 qwParameter4, __int64 qwParameter5, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallwith6Param(__int64 qwParameter1, __int64 qwParameter2, __int64 qwParameter3, __int64 qwparameter4, __int64 qwParameter5, __int64 qwParameter6, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallwith7Param(__int64 qwParameter1, __int64 qwParameter2, __int64 qwParameter3, __int64 qwparameter4, __int64 qwParameter5, __int64 qwParameter6, __int64 qwParameter7, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallwith8Param(__int64 qwParameter1, __int64 qwParameter2, __int64 qwParameter3, __int64 qwparameter4, __int64 qwParameter5, __int64 qwParameter6, __int64 qwParameter7, __int64 qwParameter8, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallwith9Param(__int64 qwParameter1, __int64 qwParameter2, __int64 qwParameter3, __int64 qwparameter4, __int64 qwParameter5, __int64 qwParameter6, __int64 qwParameter7, __int64 qwParameter8, __int64 qwParameter9, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallwith10Param(__int64 qwParameter1, __int64 qwParameter2, __int64 qwParameter3, __int64 qwparameter4, __int64 qwParameter5, __int64 qwParameter6, __int64 qwParameter7, __int64 qwParameter8, __int64 qwParameter9, __int64 qwParameter10, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallwith11Param(__int64 qwParameter1, __int64 qwParameter2, __int64 qwParameter3, __int64 qwparameter4, __int64 qwParameter5, __int64 qwParameter6, __int64 qwParameter7, __int64 qwParameter8, __int64 qwParameter9, __int64 qwParameter10, __int64 qwParameter11, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallwith12Param(__int64 qwParameter1, __int64 qwParameter2, __int64 qwParameter3, __int64 qwparameter4, __int64 qwParameter5, __int64 qwParameter6, __int64 qwParameter7, __int64 qwParameter8, __int64 qwParameter9, __int64 qwParameter10, __int64 qwParameter11, __int64 qwParameter12, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallwith13Param(__int64 qwParameter1, __int64 qwParameter2, __int64 qwParameter3, __int64 qwparameter4, __int64 qwParameter5, __int64 qwParameter6, __int64 qwParameter7, __int64 qwParameter8, __int64 qwParameter9, __int64 qwParameter10, __int64 qwParameter11, __int64 qwParameter12, __int64 qwParameter13, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallwith19Param(__int64 qwParameter1, __int64 qwParameter2, __int64 qwParameter3, __int64 qwparameter4, __int64 qwParameter5, __int64 qwParameter6, __int64 qwParameter7, __int64 qwParameter8, __int64 qwParameter9, __int64 qwParameter10, __int64 qwParameter11, __int64 qwParameter12, __int64 qwParameter13, __int64 qwParameter14, __int64 qwParameter15, __int64 qwParameter16, __int64 qwParameter17, __int64 qwParameter18, __int64 qwParameter19, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallwith2ParamJmp(__int64 qwParameter1, __int64 qwParameter2, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallwith2ParamLongFunc(__int64 qwParameter1, __int64 qwParameter2, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallMoveXYZ(__int64 qwParameter1, __int64 qwParameter2, __int64 qwFuncAddress);
extern "C" DWORD64 FnCallSetPercent(__int64 qwParameter1, __int64 qwParameter2, __int64 qwFuncAddress);
extern "C" DWORD64 FnMatrixCommandFly(__int64 qwParameter1, __int64 qwParameter2, __int64 qwParameter3, __int64 qwParameter4, __int64 qwParameter5, __int64 qwParameter6, __int64 qwFuncAddress);

extern "C" float FnCallWith2ParamQF(__int64 qwParameter1, __int64 qwParameter2, __int64 qwFuncAddress);



//typedef __int64(__fastcall *FnMoveCharacter)(__int64 qwParameter1, __int64 qwParameter2, __int64 qwParameter3, __int64 qwParameter4, float fParamter5, __int64 qwParameter6);