/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040105a thunk_FUN_004234e0
 * Signature and identifiers may be inferred. Body: 0040105a-0040105e
 * Decompiler message: 
 */

float10 thunk_FUN_004234e0(float *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                          undefined4 param_5)

{
  float fVar1;
  float fVar2;
  int iVar3;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  fVar2 = DAT_004cf658 * 100.0;
  fStack_c = fVar2 * *param_1;
  fStack_8 = fVar2 * param_1[1];
  fStack_10 = 0.0;
  fStack_4 = fVar2 * param_1[2];
  iVar3 = thunk_FUN_00423310(param_2,param_3,param_4,param_5,&fStack_c);
  fVar1 = fVar2;
  if (iVar3 != 0) {
    return (float10)0.0;
  }
  while (0.1 <= ABS(fVar1)) {
    fVar1 = (fVar2 + fStack_10) * 0.5;
    fStack_c = fVar1 * *param_1;
    fStack_8 = fVar1 * param_1[1];
    fStack_4 = fVar1 * param_1[2];
    iVar3 = thunk_FUN_00423310(param_2,param_3,param_4,param_5,&fStack_c);
    fStack_14 = fVar1;
    if (iVar3 != 0) {
      fStack_14 = fVar2;
      fStack_10 = fVar1;
    }
    fVar2 = fStack_14;
    fVar1 = fStack_14 - fStack_10;
  }
  return (float10)fVar2;
}

