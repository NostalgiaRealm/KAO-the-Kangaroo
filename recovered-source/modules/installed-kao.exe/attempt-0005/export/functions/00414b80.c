/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00414b80 reviewed_ilt_target_00414b80
 * Signature and identifiers may be inferred. Body: 00414b80-00414bba
 * Decompiler message: 
 */

void reviewed_ilt_target_00414b80(int param_1,float *param_2,int param_3,int param_4)

{
  int iVar1;
  
  param_4 = *(int *)(*(int *)(param_1 + 0x38) + 0x24 + param_3 * 0x28) + param_4;
  iVar1 = *(int *)(param_1 + 0x4c) + param_4 * 0xc;
  *param_2 = -*(float *)(*(int *)(param_1 + 0x4c) + param_4 * 0xc);
  param_2[1] = *(float *)(iVar1 + 8);
  param_2[2] = -*(float *)(iVar1 + 4);
  return;
}

