/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045c9fc FUN_0045c9fc
 * Signature and identifiers may be inferred. Body: 0045c9fc-0045ca66
 * Decompiler message: 
 */

void FUN_0045c9fc(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)((int)param_1 + 0x196);
  if (param_1[4] != 0xcf) {
    iVar2 = *param_1;
    *(undefined4 *)(iVar2 + 0x14) = 0x12;
    *(int *)(iVar2 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  if (((param_1[0x14] != 0) && (param_1[0x19] != 0)) && (param_1[0x21] != 0)) {
    *(undefined4 *)((int)param_1 + 0x1be) = *(undefined4 *)(iVar1 + 0x18);
    (**(code **)(*(int *)((int)param_1 + 0x1be) + 0xc))();
    *(undefined4 *)(iVar1 + 8) = 0;
    return;
  }
  *(undefined4 *)(*param_1 + 0x14) = 0x2d;
  (**(code **)*param_1)();
  return;
}

