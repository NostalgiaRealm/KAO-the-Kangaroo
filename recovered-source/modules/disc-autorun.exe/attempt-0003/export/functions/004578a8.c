/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004578a8 reviewed_launcher_004578a8
 * Signature and identifiers may be inferred. Body: 004578a8-004578fd
 * Decompiler message: 
 */

LRESULT reviewed_launcher_004578a8(int param_1)

{
  HWND pHVar1;
  LRESULT LVar2;
  LRESULT LVar3;
  UINT UVar4;
  WPARAM WVar5;
  LPARAM LVar6;
  LPARAM lParam;
  
  LVar6 = 0;
  WVar5 = 0;
  UVar4 = 0xba;
  pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  LVar2 = SendMessageA(pHVar1,UVar4,WVar5,LVar6);
  lParam = 0;
  LVar6 = 0;
  WVar5 = LVar2 - 1;
  UVar4 = 0xbb;
  pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  WVar5 = SendMessageA(pHVar1,UVar4,WVar5,LVar6);
  UVar4 = 0xc1;
  pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  LVar3 = SendMessageA(pHVar1,UVar4,WVar5,lParam);
  if (LVar3 == 0) {
    LVar2 = LVar2 + -1;
  }
  return LVar2;
}

