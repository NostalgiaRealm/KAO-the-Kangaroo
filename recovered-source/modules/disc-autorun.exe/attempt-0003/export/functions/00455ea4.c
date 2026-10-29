/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455ea4 FUN_00455ea4
 * Signature and identifiers may be inferred. Body: 00455ea4-00455f1e
 * Decompiler message: 
 */

undefined4 FUN_00455ea4(int param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 local_14;
  
  if (*(short *)(param_1 + 0x23a) == 0) {
    iVar3 = 0;
    local_14 = 0;
    iVar4 = *(int *)(*(int *)(param_1 + 0x240) + 8);
    if (-1 < iVar4 + -1) {
      iVar5 = 0;
      do {
        iVar2 = FUN_00455f70(param_1,iVar5);
        if (*(char *)(iVar2 + 0x1f8) == '\0') {
          local_14 = local_14 + 1;
        }
        else {
          iVar3 = iVar3 + 1;
        }
        if (iVar3 == param_2 + 1) break;
        iVar5 = iVar5 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    iVar4 = FUN_00455f70(param_1,param_2 + local_14);
    uVar1 = *(undefined4 *)(iVar4 + 0x1f0);
  }
  else {
    uVar1 = FUN_00454ccc(param_1,param_2);
  }
  return uVar1;
}

