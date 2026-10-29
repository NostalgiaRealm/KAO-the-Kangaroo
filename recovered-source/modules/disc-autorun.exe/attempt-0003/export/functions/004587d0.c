/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004587d0 reviewed_launcher_004587d0
 * Signature and identifiers may be inferred. Body: 004587d0-0045882c
 * Decompiler message: 
 */

void reviewed_launcher_004587d0(int *param_1,int *param_2)

{
  HWND pHVar1;
  LRESULT LVar2;
  UINT UVar3;
  WPARAM WVar4;
  undefined1 *lParam;
  int lParam_00;
  LPARAM lParam_01;
  undefined1 auStack_10 [4];
  int iStack_c;
  
  lParam = auStack_10;
  WVar4 = 0;
  UVar3 = 0x434;
  pHVar1 = (HWND)FUN_00432394(param_1);
  SendMessageA(pHVar1,UVar3,WVar4,(LPARAM)lParam);
  *param_2 = iStack_c;
  lParam_00 = *param_2;
  WVar4 = 0;
  UVar3 = 0x436;
  pHVar1 = (HWND)FUN_00432394(param_1);
  LVar2 = SendMessageA(pHVar1,UVar3,WVar4,lParam_00);
  param_2[1] = LVar2;
  lParam_01 = 0;
  WVar4 = 0xffffffff;
  UVar3 = 0xbb;
  pHVar1 = (HWND)FUN_00432394(param_1);
  LVar2 = SendMessageA(pHVar1,UVar3,WVar4,lParam_01);
  *param_2 = *param_2 - LVar2;
  return;
}

