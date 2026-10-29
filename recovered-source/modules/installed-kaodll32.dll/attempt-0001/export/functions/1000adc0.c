/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000adc0 FUN_1000adc0
 * Signature and identifiers may be inferred. Body: 1000adc0-1000aedd
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_1000adc0(undefined4 param_1,int param_2)

{
  HMODULE hModule;
  FARPROC pFVar1;
  
  if (param_2 == 1) {
    DAT_10016b6c = GetVersion();
    if (DAT_100168bc == 0) {
      if (((char)DAT_10016b6c == '\x03') && ((DAT_10016b6c & 0x80000000) != 0)) {
        FUN_1000d760(2);
      }
      hModule = GetModuleHandleA(s_kernel32_dll_100168c8);
      if (hModule != (HMODULE)0x0) {
        pFVar1 = GetProcAddress(hModule,s_IsTNT_100168c0);
        if (pFVar1 != (FARPROC)0x0) {
          FUN_1000d760(1);
        }
      }
    }
    FUN_1000cd50();
    _DAT_10016b78 = DAT_10016b6c >> 8 & 0xff;
    _DAT_10016b74 = DAT_10016b6c & 0xff;
    DAT_100168a8 = DAT_100168a8 + 1;
    DAT_10016b6c = DAT_10016b6c >> 0x10;
    _DAT_10016b70 = _DAT_10016b74 * 0x100 + _DAT_10016b78;
    DAT_1001d02c = GetCommandLineA();
    DAT_100168ac = FUN_1000d5c0();
    if ((DAT_1001d02c == (LPSTR)0x0) || (DAT_100168ac == (LPSTR)0x0)) {
      FUN_1000cd70();
      return 0;
    }
    FUN_1000cd80();
    FUN_1000d5b0();
    __setargv();
    FUN_1000cf90();
    FUN_1000cb50();
  }
  else if (param_2 == 0) {
    if (0 < DAT_100168a8) {
      DAT_100168a8 = DAT_100168a8 + -1;
      if (DAT_10016ba4 == 0) {
        FUN_1000cba0();
      }
      FUN_1000cf60();
      FUN_1000cd70();
      return 1;
    }
    return 0;
  }
  return 1;
}

