/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00425134 reviewed_launcher_00425134
 * Signature and identifiers may be inferred. Body: 00425134-004251c1
 * Decompiler message: 
 */

void reviewed_launcher_00425134(int param_1,WPARAM param_2)

{
  HWND pHVar1;
  WPARAM WVar2;
  LRESULT LVar3;
  UINT UVar4;
  WPARAM wParam;
  LPARAM LVar5;
  
  LVar5 = 0;
  UVar4 = 0xbb;
  WVar2 = param_2;
  pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  WVar2 = SendMessageA(pHVar1,UVar4,WVar2,LVar5);
  if (-1 < (int)WVar2) {
    LVar5 = 0;
    param_2 = param_2 + 1;
    UVar4 = 0xbb;
    pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
    LVar3 = SendMessageA(pHVar1,UVar4,param_2,LVar5);
    if (LVar3 < 0) {
      LVar5 = 0;
      UVar4 = 0xc1;
      wParam = WVar2;
      pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
      LVar3 = SendMessageA(pHVar1,UVar4,wParam,LVar5);
      LVar3 = LVar3 + WVar2;
    }
    UVar4 = 0xb1;
    pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
    SendMessageA(pHVar1,UVar4,WVar2,LVar3);
    WVar2 = 0;
    UVar4 = 0xc2;
    LVar5 = DAT_0047b660;
    pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
    SendMessageA(pHVar1,UVar4,WVar2,LVar5);
  }
  return;
}

