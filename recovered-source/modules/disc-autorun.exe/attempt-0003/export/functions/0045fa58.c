/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045fa58 FUN_0045fa58
 * Signature and identifiers may be inferred. Body: 0045fa58-0045fae9
 * Decompiler message: 
 */

void FUN_0045fa58(int *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)(**(code **)param_1[1])(param_1,1,0x58);
  *(undefined4 **)((int)param_1 + 0x1be) = puVar2;
  *puVar2 = FUN_0045f968;
  puVar2[2] = &DAT_0045fa44;
  puVar2[3] = &LAB_0045fa48;
  puVar2[0x11] = 0;
  puVar2[0xd] = 0;
  if (4 < param_1[0x1d]) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x36;
    *(undefined4 *)(iVar1 + 0x18) = 4;
    (**(code **)*param_1)();
  }
  if (0x100 < param_1[0x17]) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x38;
    *(undefined4 *)(iVar1 + 0x18) = 0x100;
    (**(code **)*param_1)();
  }
  FUN_0045efd4(param_1);
  FUN_0045f188((int)param_1);
  if (param_1[0x15] == 2) {
    FUN_0045f928((int)param_1);
  }
  return;
}

