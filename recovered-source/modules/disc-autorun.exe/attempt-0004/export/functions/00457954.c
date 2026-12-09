/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00457954 FUN_00457954
 * Signature and identifiers may be inferred. Body: 00457954-004579df
 * Decompiler message: 
 */

void FUN_00457954(int param_1,WPARAM param_2,undefined *param_3)

{
  HWND pHVar1;
  WPARAM WVar2;
  LRESULT LVar3;
  undefined *lParam;
  UINT UVar4;
  LPARAM LVar5;
  WPARAM *lParam_00;
  WPARAM local_18;
  int local_14;
  
  if (-1 < (int)param_2) {
    LVar5 = 0;
    UVar4 = 0xbb;
    pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
    WVar2 = SendMessageA(pHVar1,UVar4,param_2,LVar5);
    if (WVar2 != 0xffffffff) {
      LVar5 = 0;
      UVar4 = 0xc1;
      local_18 = WVar2;
      pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
      LVar3 = SendMessageA(pHVar1,UVar4,WVar2,LVar5);
      lParam_00 = &local_18;
      local_14 = LVar3 + local_18;
      WVar2 = 0;
      UVar4 = 0x437;
      pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
      SendMessageA(pHVar1,UVar4,WVar2,(LPARAM)lParam_00);
      lParam = FUN_00403f2c(param_3);
      WVar2 = 0;
      UVar4 = 0xc2;
      pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
      SendMessageA(pHVar1,UVar4,WVar2,(LPARAM)lParam);
    }
  }
  return;
}

