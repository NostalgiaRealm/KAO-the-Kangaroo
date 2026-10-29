/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045f968 FUN_0045f968
 * Signature and identifiers may be inferred. Body: 0045f968-0045fa43
 * Decompiler message: 
 */

void FUN_0045f968(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)((int)param_1 + 0x1be);
  param_1[0x21] = *(int *)(iVar2 + 0x10);
  param_1[0x20] = *(int *)(iVar2 + 0x14);
  iVar1 = param_1[0x15];
  if (iVar1 == 0) {
    if (param_1[0x1d] == 3) {
      *(code **)(iVar2 + 4) = FUN_0045f4a0;
    }
    else {
      *(code **)(iVar2 + 4) = FUN_0045f400;
    }
  }
  else if (iVar1 == 1) {
    if (param_1[0x1d] == 3) {
      *(code **)(iVar2 + 4) = FUN_0045f650;
    }
    else {
      *(code **)(iVar2 + 4) = FUN_0045f53c;
    }
    *(undefined4 *)(iVar2 + 0x30) = 0;
    if (*(int *)(iVar2 + 0x1c) == 0) {
      FUN_0045f188((int)param_1);
    }
    if (*(int *)(iVar2 + 0x34) == 0) {
      FUN_0045f398((int)param_1);
    }
  }
  else if (iVar1 == 2) {
    *(code **)(iVar2 + 4) = FUN_0045f768;
    *(undefined4 *)(iVar2 + 0x54) = 0;
    if (*(int *)(iVar2 + 0x44) == 0) {
      FUN_0045f928((int)param_1);
    }
    for (iVar2 = 0; iVar2 < param_1[0x1d]; iVar2 = iVar2 + 1) {
      FUN_004592ec();
    }
  }
  else {
    *(undefined4 *)(*param_1 + 0x14) = 0x2f;
    (**(code **)*param_1)();
  }
  return;
}

