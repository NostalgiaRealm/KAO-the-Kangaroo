/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00436600 FUN_00436600
 * Signature and identifiers may be inferred. Body: 00436600-00436765;0043676d-00436770
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00436600(void)

{
  UINT uMode;
  HMODULE hModule;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  
  if (PTR_DAT_0047cde8[8] != '\0') {
    uMode = SetErrorMode(0x8000);
    uStack_18 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_18;
    if (DAT_0047d78c == (FARPROC)0x0) {
      hModule = GetModuleHandleA("USER32");
      DAT_0047d78c = GetProcAddress(hModule,"WINNLSEnableIME");
    }
    if (DAT_0047b804 == (HMODULE)0x0) {
      DAT_0047b804 = LoadLibraryA("IMM32.DLL");
      if (DAT_0047b804 != (HMODULE)0x0) {
        DAT_0047d790 = GetProcAddress(DAT_0047b804,"ImmGetContext");
        DAT_0047d794 = GetProcAddress(DAT_0047b804,"ImmReleaseContext");
        DAT_0047d798 = GetProcAddress(DAT_0047b804,"ImmGetConversionStatus");
        DAT_0047d79c = GetProcAddress(DAT_0047b804,"ImmSetConversionStatus");
        DAT_0047d7a0 = GetProcAddress(DAT_0047b804,"ImmSetOpenStatus");
        _DAT_0047d7a4 = GetProcAddress(DAT_0047b804,"ImmSetCompositionWindow");
        _DAT_0047d7a8 = GetProcAddress(DAT_0047b804,"ImmSetCompositionFontA");
        _DAT_0047d7ac = GetProcAddress(DAT_0047b804,"ImmGetCompositionStringA");
        DAT_0047d7b0 = GetProcAddress(DAT_0047b804,"ImmIsIME");
        _DAT_0047d7b4 = GetProcAddress(DAT_0047b804,"ImmNotifyIME");
      }
    }
    *in_FS_OFFSET = uStack_18;
    uStack_18 = 0x436765;
    SetErrorMode(uMode);
    return;
  }
  return;
}

