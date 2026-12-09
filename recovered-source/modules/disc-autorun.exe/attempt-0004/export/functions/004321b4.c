/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004321b4 reviewed_launcher_004321b4
 * Signature and identifiers may be inferred. Body: 004321b4-00432205
 * Decompiler message: 
 */

void reviewed_launcher_004321b4(int *param_1,int *param_2)

{
  HWND pHVar1;
  HDC pHVar2;
  int *piVar3;
  HRGN hrgnClip;
  DWORD flags;
  
  if ((*(byte *)(param_1 + 8) & 0x10) == 0) {
    pHVar1 = (HWND)FUN_00432394(param_1);
    pHVar2 = GetDC(pHVar1);
  }
  else {
    flags = 0x12;
    hrgnClip = (HRGN)0x0;
    pHVar1 = (HWND)FUN_00432394(param_1);
    pHVar2 = GetDCEx(pHVar1,hrgnClip,flags);
  }
  if (pHVar2 == (HDC)0x0) {
    piVar3 = FUN_0040b130((int *)&DAT_0040e12c,'\x01',(undefined4 *)PTR_PTR_0047cc70);
    FUN_0040359c(piVar3);
  }
  *param_2 = param_1[0x53];
  return;
}

