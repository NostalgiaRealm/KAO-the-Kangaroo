/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004271dc FUN_004271dc
 * Signature and identifiers may be inferred. Body: 004271dc-00427262
 * Decompiler message: 
 */

void FUN_004271dc(int *param_1,char param_2)

{
  bool bVar1;
  uint uVar2;
  HWND hWnd;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  UINT Msg;
  LPARAM lParam;
  
  if (param_2 != *(char *)((int)param_1 + 0x1f9)) {
    *(char *)((int)param_1 + 0x1f9) = param_2;
    FUN_004325c0((int)param_1,param_2);
    bVar1 = FUN_00432690((int)param_1);
    if (bVar1) {
      lParam = 0;
      uVar2 = (**(code **)(*param_1 + 0xb4))();
      uVar2 = uVar2 & 0x7f;
      Msg = 0xf1;
      hWnd = (HWND)FUN_00432394(param_1);
      SendMessageA(hWnd,Msg,uVar2,lParam);
    }
    if (param_2 != '\0') {
      FUN_00427174();
      FUN_0042bf28((int)param_1);
      if ((char)param_1[0x7c] == '\0') {
        FUN_00403020(param_1,extraout_EDX,extraout_ECX);
      }
    }
  }
  return;
}

