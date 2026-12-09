/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401550 reviewed_ilt_target_00445db0
 * Signature and identifiers may be inferred. Body: 00401550-00401554
 * Decompiler message: 
 */

undefined4 reviewed_ilt_target_00445db0(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  if (*(uint *)(param_1 + 0x41c) == 0) {
    return 0;
  }
  iVar1 = (int)(((ulonglong)(uint)(*(int *)(param_1 + 0x420) * param_3) / 0x7d) %
               (ulonglong)*(uint *)(param_1 + 0x41c));
  if (param_2 == 0) {
    if (*(int *)(param_1 + 0x418) == iVar1) {
      return 0;
    }
  }
  else if (*(int *)(param_1 + 0x418) == iVar1) goto LAB_00445e10;
  do {
    thunk_FUN_00445a70(param_1);
  } while (*(int *)(param_1 + 0x418) != iVar1);
LAB_00445e10:
  thunk_FUN_004471e0(*(undefined4 *)(param_1 + 0x408),param_1 + 8,*(int *)(param_1 + 0x410),
                     *(int *)(param_1 + 0x414),(uint)(DAT_00632c88 - *(int *)(param_1 + 0x410)) >> 1
                     ,(uint)(DAT_00628c74 + *(int *)(param_1 + 0x414) * -2) >> 1,2,1);
  return 1;
}

