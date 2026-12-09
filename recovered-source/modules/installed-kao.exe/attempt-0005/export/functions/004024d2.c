/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004024d2 thunk_FUN_004a34b0
 * Signature and identifiers may be inferred. Body: 004024d2-004024d6
 * Decompiler message: 
 */

void thunk_FUN_004a34b0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,int param_5)

{
  thunk_FUN_004a33c0(param_1,&DAT_005f6410 +
                             ((param_2 % *(int *)(&DAT_0061a410 + param_5 * 4)) * 0x40 + param_5) *
                             0x24,
                     &DAT_005f6410 +
                     ((param_3 % *(int *)(&DAT_0061a410 + param_5 * 4)) * 0x40 + param_5) * 0x24,
                     param_4);
  return;
}

