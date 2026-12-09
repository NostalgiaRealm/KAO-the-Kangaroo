/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042a6cc FUN_0042a6cc
 * Signature and identifiers may be inferred. Body: 0042a6cc-0042a83b
 * Decompiler message: 
 */

void FUN_0042a6cc(int *param_1,char param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 uVar2;
  HWND pHVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int iVar4;
  
  DAT_0047d75c = param_1;
  param_1[1] = 0;
  GetCursorPos((LPPOINT)&DAT_0047d768);
  piVar1 = DAT_0047d75c;
  DAT_0047d75c[3] = DAT_0047d768;
  piVar1[4] = DAT_0047d76c;
  DAT_0047d770 = GetCursor();
  DAT_0047d764 = FUN_004299c0();
  DAT_0047d774 = param_3;
  uVar2 = FUN_00402fbc(param_1,(int)&PTR_FUN_00427808);
  if ((char)uVar2 == '\0') {
    if (param_2 == '\0') {
      DAT_0047d778 = '\0';
    }
    else {
      DAT_0047d778 = '\x01';
    }
  }
  else {
    iVar4 = param_1[0x11];
    if (param_1[0x13] == iVar4 || param_1[0x13] - iVar4 < 0) {
      param_1[8] = 0;
      param_1[9] = 0;
    }
    else {
      *(double *)(param_1 + 8) =
           (double)(param_1[3] - iVar4) / (double)(param_1[0x13] - param_1[0x11]);
    }
    if (param_1[0x14] - param_1[0x12] < 1) {
      param_1[10] = 0;
      param_1[0xb] = 0;
    }
    else {
      *(double *)(param_1 + 10) =
           (double)(param_1[4] - param_1[0x12]) / (double)(param_1[0x14] - param_1[0x12]);
    }
    if (param_2 == '\0') {
      DAT_0047d778 = '\0';
    }
    else {
      DAT_0047d778 = '\x02';
      (**(code **)(*param_1 + 0x2c))();
    }
  }
  DAT_0047d77c = (int *)(**(code **)(*DAT_0047d75c + 8))();
  uVar2 = extraout_ECX;
  if (DAT_0047d77c != (int *)0x0) {
    iVar4 = DAT_0047d76c;
    pHVar3 = GetDesktopWindow();
    FUN_00433b98(DAT_0047d77c,pHVar3,DAT_0047d768,iVar4);
    uVar2 = extraout_ECX_00;
  }
  DAT_0047d784 = FUN_00402e14((int *)&PTR_reviewed_launcher_0040f888_00429814,'\x01',uVar2);
  if (DAT_0047d778 != '\0') {
    FUN_0042a3f8((POINT *)&DAT_0047d768);
  }
  return;
}

