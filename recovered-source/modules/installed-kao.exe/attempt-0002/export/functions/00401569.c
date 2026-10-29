/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401569 reviewed_ilt_target_0041a190
 * Signature and identifiers may be inferred. Body: 00401569-0040156d
 * Decompiler message: 
 */

void reviewed_ilt_target_0041a190
               (undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5)

{
  undefined4 uVar1;
  
  if (*(int *)(&DAT_00522e38 + param_2 * 0x18) == 0) {
    thunk_FUN_00419de0(param_1,param_2,param_3,param_4,param_5);
  }
  else if (*(int *)(&DAT_00522e38 + param_2 * 0x18) == 1) {
    uVar1 = thunk_FUN_00454550(*(undefined4 *)(&DAT_00522e44 + param_2 * 0x18),DAT_00557d3c >> 2);
    thunk_FUN_004441e0(param_1,param_4,param_5,*(undefined4 *)(&DAT_00522e3c + param_2 * 0x18),
                       *(undefined4 *)(&DAT_00522e40 + param_2 * 0x18),uVar1,
                       param_3 << 0x18 | 0xffffff);
    return;
  }
  return;
}

