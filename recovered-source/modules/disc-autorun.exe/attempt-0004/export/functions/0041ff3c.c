/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041ff3c FUN_0041ff3c
 * Signature and identifiers may be inferred. Body: 0041ff3c-0042009c
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0041ff3c(void)

{
  HMODULE hModule;
  
  hModule = GetModuleHandleA("comctl32.dll");
  if (hModule != (HMODULE)0x0) {
    DAT_0047d72c = GetProcAddress(hModule,"InitializeFlatSB");
    _DAT_0047d730 = GetProcAddress(hModule,"UninitializeFlatSB");
    _DAT_0047d724 = GetProcAddress(hModule,"FlatSB_GetScrollProp");
    DAT_0047d728 = GetProcAddress(hModule,"FlatSB_SetScrollProp");
    _DAT_0047d700 = GetProcAddress(hModule,"FlatSB_EnableScrollBar");
    if (_DAT_0047d700 == (FARPROC)0x0) {
      _DAT_0047d700 = (FARPROC)&DAT_00406984;
    }
    _DAT_0047d704 = GetProcAddress(hModule,"FlatSB_ShowScrollBar");
    if (_DAT_0047d704 == (FARPROC)0x0) {
      _DAT_0047d704 = (FARPROC)&DAT_00406d24;
    }
    _DAT_0047d708 = GetProcAddress(hModule,"FlatSB_GetScrollRange");
    if (_DAT_0047d708 == (FARPROC)0x0) {
      _DAT_0047d708 = (FARPROC)&DAT_00406acc;
    }
    DAT_0047d70c = GetProcAddress(hModule,"FlatSB_GetScrollInfo");
    if (DAT_0047d70c == (FARPROC)0x0) {
      DAT_0047d70c = (FARPROC)&DAT_00406abc;
    }
    DAT_0047d710 = GetProcAddress(hModule,"FlatSB_GetScrollPos");
    if (DAT_0047d710 == (FARPROC)0x0) {
      DAT_0047d710 = (FARPROC)&DAT_00406ac4;
    }
    DAT_0047d714 = GetProcAddress(hModule,"FlatSB_SetScrollPos");
    if (DAT_0047d714 == (FARPROC)0x0) {
      DAT_0047d714 = (FARPROC)&DAT_00406ccc;
    }
    DAT_0047d718 = GetProcAddress(hModule,"FlatSB_SetScrollInfo");
    if (DAT_0047d718 == (FARPROC)0x0) {
      DAT_0047d718 = (FARPROC)&DAT_00406cc4;
    }
    _DAT_0047d71c = GetProcAddress(hModule,"FlatSB_SetScrollRange");
    if (_DAT_0047d71c == (FARPROC)0x0) {
      _DAT_0047d71c = (FARPROC)&DAT_00406cd4;
    }
  }
  return;
}

