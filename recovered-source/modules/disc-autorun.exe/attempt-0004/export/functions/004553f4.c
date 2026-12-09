/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004553f4 reviewed_launcher_004553f4
 * Signature and identifiers may be inferred. Body: 004553f4-00455481
 * Decompiler message: 
 */

void reviewed_launcher_004553f4(int *param_1)

{
  int iVar1;
  int *piVar2;
  HWND hWnd;
  HWND pHVar3;
  BOOL BVar4;
  undefined4 extraout_ECX;
  
  if ((int *)param_1[0x84] != (int *)0x0) {
    iVar1 = (**(code **)(*(int *)param_1[0x84] + 0x14))();
    if (0 < iVar1) {
      piVar2 = (int *)FUN_00402e14((int *)&PTR_FUN_0040e4e8,'\x01',extraout_ECX);
      param_1[0x82] = (int)piVar2;
      (**(code **)(*piVar2 + 8))(piVar2,param_1[0x84]);
      iVar1 = FUN_00454cf4(param_1);
      param_1[0x81] = iVar1;
    }
  }
  hWnd = GetFocus();
  if (hWnd != (HWND)0x0) {
    pHVar3 = (HWND)FUN_00432394(param_1);
    if (hWnd != pHVar3) {
      pHVar3 = (HWND)FUN_00432394(param_1);
      BVar4 = IsChild(pHVar3,hWnd);
      if (BVar4 == 0) goto LAB_0045546d;
    }
    SetFocus((HWND)0x0);
  }
LAB_0045546d:
  FUN_00431684(param_1);
  param_1[0x53] = 0;
  return;
}

