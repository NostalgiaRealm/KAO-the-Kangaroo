/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00415cc0 reviewed_ilt_target_00415cc0
 * Signature and identifiers may be inferred. Body: 00415cc0-00415d2d
 * Decompiler message: 
 */

void reviewed_ilt_target_00415cc0
               (int param_1,undefined4 *param_2,int param_3,int param_4,int param_5)

{
  undefined4 *puVar1;
  
  param_4 = param_4 + *(int *)(*(int *)(param_1 + 0x38) + 0x24 + param_3 * 0x28);
  if (*(int *)(param_1 + 0x44) == 0) {
    puVar1 = (undefined4 *)
             (*(int *)(param_1 + 0x48) + (*(int *)(param_1 + 0x3c) * param_4 + param_5) * 0xc);
  }
  else {
    puVar1 = (undefined4 *)
             (*(int *)(param_1 + 0x44) + 8 + (*(int *)(param_1 + 0x3c) * param_4 + param_5) * 0x14);
  }
  *param_2 = *puVar1;
  param_2[1] = puVar1[1];
  param_2[2] = puVar1[2];
  thunk_FUN_0042e7f0(param_2,param_2,&DAT_004cde7c);
  return;
}

