/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0044fda0 reviewed_ilt_target_0044fda0
 * Signature and identifiers may be inferred. Body: 0044fda0-0044fdf4
 * Decompiler message: 
 */

void reviewed_ilt_target_0044fda0(float *param_1,int param_2,float *param_3,undefined4 param_4)

{
  int iVar1;
  float10 fVar2;
  
  fVar2 = (float10)FUN_0044fe20(param_4,*(undefined4 *)(param_2 + 0x38),param_3[0xd]);
  param_2 = param_2 - (int)param_3;
  iVar1 = 3;
  do {
    param_3 = param_3 + 1;
    iVar1 = iVar1 + -1;
    *param_1 = (float)(fVar2 * (float10)*param_3 +
                      ((float10)1.0 - fVar2) * (float10)*(float *)(param_2 + (int)param_3));
    param_1 = param_1 + 1;
  } while (iVar1 != 0);
  return;
}

