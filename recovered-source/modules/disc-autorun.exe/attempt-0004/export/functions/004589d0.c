/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004589d0 FUN_004589d0
 * Signature and identifiers may be inferred. Body: 004589d0-00458a28
 * Decompiler message: 
 */

void FUN_004589d0(int *param_1,int param_2)

{
  HWND pHVar1;
  UINT UVar2;
  WPARAM WVar3;
  int *piVar4;
  LPARAM lParam;
  int local_10;
  int local_c;
  
  piVar4 = &local_10;
  WVar3 = 0;
  UVar2 = 0x434;
  pHVar1 = (HWND)FUN_00432394(param_1);
  SendMessageA(pHVar1,UVar2,WVar3,(LPARAM)piVar4);
  piVar4 = &local_10;
  local_c = param_2 + local_10;
  WVar3 = 0;
  UVar2 = 0x437;
  pHVar1 = (HWND)FUN_00432394(param_1);
  SendMessageA(pHVar1,UVar2,WVar3,(LPARAM)piVar4);
  lParam = 0;
  WVar3 = 0;
  UVar2 = 0x431;
  pHVar1 = (HWND)FUN_00432394(param_1);
  SendMessageA(pHVar1,UVar2,WVar3,lParam);
  return;
}

