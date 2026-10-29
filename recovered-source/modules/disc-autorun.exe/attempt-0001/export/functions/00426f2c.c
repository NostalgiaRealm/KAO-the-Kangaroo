/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00426f2c FUN_00426f2c
 * Signature and identifiers may be inferred. Body: 00426f2c-00426f7a
 * Decompiler message: 
 */

void FUN_00426f2c(int *param_1,char param_2)

{
  bool bVar1;
  uint wParam;
  HWND hWnd;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar2;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar3;
  UINT Msg;
  LPARAM lParam;
  
  if (param_2 != *(char *)((int)param_1 + 0x1fa)) {
    *(char *)((int)param_1 + 0x1fa) = param_2;
    bVar1 = FUN_00432690((int)param_1);
    uVar2 = extraout_ECX;
    uVar3 = extraout_EDX;
    if (bVar1) {
      lParam = 0;
      wParam = (uint)*(byte *)((int)param_1 + 0x1fa);
      Msg = 0xf1;
      hWnd = (HWND)FUN_00432394(param_1);
      SendMessageA(hWnd,Msg,wParam,lParam);
      uVar2 = extraout_ECX_00;
      uVar3 = extraout_EDX_00;
    }
    if ((char)param_1[0x7c] == '\0') {
      FUN_00403020(param_1,uVar3,uVar2);
    }
  }
  return;
}

