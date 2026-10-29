/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004371e8 reviewed_launcher_004371e8
 * Signature and identifiers may be inferred. Body: 004371e8-0043722f
 * Decompiler message: 
 */

void reviewed_launcher_004371e8
               (int param_1,int param_2,undefined4 param_3,code *param_4,undefined4 param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(*(int *)(param_1 + 0x24) + 8);
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      iVar1 = FUN_0040f860(*(undefined4 **)(param_1 + 0x24),iVar3);
      if (*(int *)(iVar1 + 4) == param_2) {
        (*param_4)(param_5,iVar1);
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

