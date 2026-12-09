/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401ca8 thunk_FUN_0048fd70
 * Signature and identifiers may be inferred. Body: 00401ca8-00401cac
 * Decompiler message: 
 */

void thunk_FUN_0048fd70(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  int iVar2;
  float10 fVar3;
  
  param_1[0x12] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[4] = 0;
  param_1[3] = (float)((float10)1.5 - fVar3 * (float10)3.0);
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[6] = 0;
  param_1[7] = 0xbe23d70a;
  param_1[8] = 0;
  param_1[5] = (float)((float10)1.5 - fVar3 * (float10)3.0);
  thunk_FUN_004991f0();
  uVar1 = __ftol();
  param_1[0x13] = uVar1;
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[0x11] = 0xff2020;
  param_1[0xf] = (float)((fVar3 + (float10)0.5) * (float10)8.0);
  if (param_1[0x15] == -1) {
    param_1[0x16] = 1;
    iVar2 = thunk_FUN_00496250(param_2[0x13],DAT_0058cc2c);
    param_1[0x15] = iVar2;
    *(undefined4 *)(iVar2 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  return;
}

