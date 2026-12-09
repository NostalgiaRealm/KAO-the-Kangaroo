/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00479e40 reviewed_ilt_target_00479e40
 * Signature and identifiers may be inferred. Body: 00479e40-00479f2c
 * Decompiler message: 
 */

void reviewed_ilt_target_00479e40(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  float10 fVar2;
  
  param_1[0x12] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  fVar2 = (float10)thunk_FUN_004991f0();
  param_1[4] = 0x3f800000;
  param_1[3] = (float)((float10)0.6 - fVar2 * (float10)1.2000000476837158);
  fVar2 = (float10)thunk_FUN_004991f0();
  param_1[6] = 0;
  param_1[7] = 0xbc23d70a;
  param_1[8] = 0;
  param_1[5] = (float)((float10)0.6 - fVar2 * (float10)1.2000000476837158);
  param_1[0xf] = (float)param_2[0xc] * 4.0;
  if (param_1[0x15] == -1) {
    iVar1 = thunk_FUN_00496020(param_2[0x13]);
    param_1[0x15] = iVar1;
    param_1[0x16] = 0;
    *(undefined1 *)(iVar1 + 0x20) = 2;
    iVar1 = param_1[0x15];
    *(undefined4 *)(iVar1 + 0x18) = 0xffa0a0ff;
    *(undefined4 *)(iVar1 + 0x1c) = 0xffc8c8ff;
  }
  if (param_1[0x15] == -2) {
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[0x16] = 1;
    param_1[1] = (float)param_1[1] + 4.0;
    iVar1 = thunk_FUN_00496250(param_2[0x13],DAT_0058cbf4);
    param_1[0x15] = iVar1;
    *(undefined4 *)(iVar1 + 0x34) = 0x80ff0000;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  return;
}

