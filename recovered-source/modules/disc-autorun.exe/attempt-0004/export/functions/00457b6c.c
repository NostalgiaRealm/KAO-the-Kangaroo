/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00457b6c reviewed_launcher_00457b6c
 * Signature and identifiers may be inferred. Body: 00457b6c-00457c15
 * Decompiler message: 
 */

void reviewed_launcher_00457b6c(int param_1,WPARAM param_2)

{
  HWND pHVar1;
  UINT UVar2;
  WPARAM WVar3;
  LPARAM LVar4;
  WPARAM *lParam;
  WPARAM WStack_14;
  LRESULT LStack_10;
  
  if (-1 < (int)param_2) {
    LVar4 = 0;
    UVar2 = 0xbb;
    WVar3 = param_2;
    pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
    WStack_14 = SendMessageA(pHVar1,UVar2,WVar3,LVar4);
    if (WStack_14 != 0xffffffff) {
      LVar4 = 0;
      param_2 = param_2 + 1;
      UVar2 = 0xbb;
      pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
      LStack_10 = SendMessageA(pHVar1,UVar2,param_2,LVar4);
      if (LStack_10 == -1) {
        LVar4 = 0;
        UVar2 = 0xc1;
        WVar3 = WStack_14;
        pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
        LStack_10 = SendMessageA(pHVar1,UVar2,WVar3,LVar4);
        LStack_10 = LStack_10 + WStack_14;
      }
      lParam = &WStack_14;
      WVar3 = 0;
      UVar2 = 0x437;
      pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
      SendMessageA(pHVar1,UVar2,WVar3,(LPARAM)lParam);
      WVar3 = 0;
      UVar2 = 0xc2;
      LVar4 = DAT_0047bc28;
      pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
      SendMessageA(pHVar1,UVar2,WVar3,LVar4);
    }
  }
  return;
}

