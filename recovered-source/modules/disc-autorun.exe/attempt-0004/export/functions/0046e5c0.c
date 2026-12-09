/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046e5c0 FUN_0046e5c0
 * Signature and identifiers may be inferred. Body: 0046e5c0-0046e67d
 * Decompiler message: 
 */

void FUN_0046e5c0(int *param_1)

{
  undefined4 uVar1;
  HRGN pHVar2;
  HWND hWnd;
  BOOL bRedraw;
  
  uVar1 = (**(code **)(*(int *)param_1[0x50] + 0x2c))();
  FUN_0042bb20((int *)param_1[9],uVar1);
  uVar1 = (**(code **)(*(int *)param_1[0x50] + 0x20))();
  FUN_0042bb40((int *)param_1[9],uVar1);
  uVar1 = (**(code **)(*(int *)param_1[0x50] + 0x2c))();
  FUN_0042bd38((int *)param_1[9],uVar1);
  uVar1 = (**(code **)(*(int *)param_1[0x50] + 0x20))();
  FUN_0042bd7c((int *)param_1[9],uVar1);
  FUN_0044cbd8((int)param_1);
  uVar1 = (**(code **)(*(int *)param_1[0x50] + 0x2c))();
  FUN_0042bb20(param_1,uVar1);
  uVar1 = (**(code **)(*(int *)param_1[0x50] + 0x20))();
  FUN_0042bb40(param_1,uVar1);
  pHVar2 = FUN_00470adc((int *)param_1[0x50],param_1[0x58],param_1[0x59]);
  param_1[0x57] = (int)pHVar2;
  bRedraw = -1;
  pHVar2 = (HRGN)param_1[0x57];
  hWnd = (HWND)FUN_00432394((int *)param_1[9]);
  SetWindowRgn(hWnd,pHVar2,bRedraw);
  return;
}

