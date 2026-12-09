/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401b90 thunk_FUN_004805b0
 * Signature and identifiers may be inferred. Body: 00401b90-00401b94
 * Decompiler message: 
 */

void thunk_FUN_004805b0(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  int iVar2;
  float10 fVar3;
  
  if (param_2[0x12] != 0) {
    *param_2 = DAT_00578d24;
    param_2[1] = DAT_00578d28;
    param_2[2] = DAT_00578d2c;
    param_2[1] = (float)param_2[1] + 32.0;
  }
  param_1[0x12] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[4] = 0x40800000;
  param_1[3] = (float)((float10)4.0 - fVar3 * (float10)8.0);
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[6] = 0;
  param_1[7] = 0xbdcccccd;
  param_1[8] = 0;
  param_1[5] = (float)((float10)4.0 - fVar3 * (float10)8.0);
  thunk_FUN_004991f0();
  uVar1 = __ftol();
  param_1[0x13] = uVar1;
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[0x11] = 0x8080ff;
  param_1[0xf] = (float)(fVar3 + (float10)0.5);
  if (param_1[0x15] == -1) {
    param_1[0x16] = 1;
    iVar2 = thunk_FUN_00496250(param_2[0x13],DAT_0058cc34);
    param_1[0x15] = iVar2;
    *(undefined4 *)(iVar2 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  return;
}

