/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045bd7c FUN_0045bd7c
 * Signature and identifiers may be inferred. Body: 0045bd7c-0045be27
 * Decompiler message: 
 */

int FUN_0045bd7c(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)((int)param_1 + 0x1a6);
  if (*(int *)(iVar1 + 0x14) == 0) {
    iVar2 = (**(code **)(*(int *)((int)param_1 + 0x1aa) + 4))();
    if (iVar2 != 0) {
      if (iVar2 == 1) {
        if (*(int *)(iVar1 + 0x18) == 0) {
          if (*(int *)(iVar1 + 0x10) == 0) {
            *(undefined4 *)(*param_1 + 0x14) = 0x22;
            (**(code **)*param_1)();
          }
          FUN_0045bd34(param_1);
        }
        else {
          FUN_0045b944(param_1);
          *(undefined4 *)(iVar1 + 0x18) = 0;
        }
      }
      else if (iVar2 == 2) {
        *(undefined4 *)(iVar1 + 0x14) = 1;
        if (*(int *)(iVar1 + 0x18) == 0) {
          if (param_1[0x23] < param_1[0x25]) {
            param_1[0x25] = param_1[0x23];
          }
        }
        else if (*(int *)(*(int *)((int)param_1 + 0x1aa) + 0x54) != 0) {
          *(undefined4 *)(*param_1 + 0x14) = 0x3a;
          (**(code **)*param_1)();
        }
      }
    }
  }
  else {
    iVar2 = 2;
  }
  return iVar2;
}

