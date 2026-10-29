/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401023 thunk_FUN_00483500
 * Signature and identifiers may be inferred. Body: 00401023-00401027
 * Decompiler message: 
 */

void thunk_FUN_00483500(undefined4 *param_1,int param_2)

{
  float fVar1;
  float fVar2;
  undefined4 uVar3;
  int iVar4;
  float fStack_8;
  float fStack_4;
  
  param_1[0x12] = 0;
  *param_1 = *(undefined4 *)(param_2 + 0xc);
  param_1[1] = *(undefined4 *)(param_2 + 0x10);
  param_1[2] = *(undefined4 *)(param_2 + 0x14);
  fVar1 = *(float *)(param_2 + 0x18) - *(float *)(param_2 + 0xc);
  fStack_8 = *(float *)(param_2 + 0x1c) - *(float *)(param_2 + 0x10);
  fStack_4 = *(float *)(param_2 + 0x20) - *(float *)(param_2 + 0x14);
  fVar2 = SQRT(fVar1 * fVar1 + fStack_8 * fStack_8 + fStack_4 * fStack_4);
  if (0.0 < fVar2) {
    fVar2 = 1.0 / fVar2;
    fVar1 = fVar2 * fVar1;
    fStack_8 = fStack_8 * fVar2;
    fStack_4 = fStack_4 * fVar2;
  }
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[3] = fVar1 * 4.0;
  param_1[4] = fStack_8 * 4.0;
  param_1[5] = fStack_4 * 4.0;
  uVar3 = __ftol();
  param_1[0x13] = uVar3;
  param_1[0x11] = *(undefined4 *)(param_2 + 0x44);
  param_1[0x10] = 0;
  param_1[0x17] = 1;
  if (param_1[0x15] == -1) {
    param_1[0x16] = 1;
    iVar4 = thunk_FUN_00496250(*(undefined4 *)(param_2 + 0x4c),DAT_0058cc50);
    param_1[0x15] = iVar4;
    *(undefined4 *)(iVar4 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  return;
}

