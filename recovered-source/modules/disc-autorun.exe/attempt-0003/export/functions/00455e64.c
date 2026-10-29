/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455e64 FUN_00455e64
 * Signature and identifiers may be inferred. Body: 00455e64-00455ea3
 * Decompiler message: 
 */

void FUN_00455e64(int param_1,undefined4 param_2,undefined4 param_3,undefined *param_4,
                 undefined4 param_5)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(*(int *)(param_1 + 0x240) + 8);
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      uVar1 = FUN_0040f860(*(undefined4 **)(param_1 + 0x240),iVar3);
      (*(code *)param_4)(param_5,uVar1);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

