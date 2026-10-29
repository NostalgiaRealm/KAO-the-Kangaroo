/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044e628 FUN_0044e628
 * Signature and identifiers may be inferred. Body: 0044e628-0044e688
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0044e628(void)

{
  byte *lpString;
  undefined4 uVar1;
  byte local_30 [32];
  undefined4 local_10;
  undefined1 local_c;
  DWORD local_8;
  undefined1 local_4;
  
  _DAT_0047d818 = RegisterWindowMessageA("commdlg_help");
  _DAT_0047d81c = RegisterWindowMessageA("commdlg_FindReplace");
  uVar1 = 1;
  local_10 = DAT_0047d4d8;
  local_c = 0;
  local_8 = GetCurrentThreadId();
  local_4 = 0;
  lpString = FUN_00408dd8(local_30,(byte *)"WndProcPtr%.8X%.8X",&local_10,uVar1);
  DAT_0047ba58 = GlobalAddAtomA((LPCSTR)lpString);
  return;
}

