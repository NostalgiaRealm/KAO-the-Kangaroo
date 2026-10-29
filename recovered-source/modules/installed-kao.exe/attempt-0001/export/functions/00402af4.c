/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402af4 thunk_FUN_0047aac0
 * Signature and identifiers may be inferred. Body: 00402af4-00402af8
 * Decompiler message: 
 */

void thunk_FUN_0047aac0(undefined4 *param_1,int param_2)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  float10 fVar4;
  
  param_1[0x12] = 0;
  *param_1 = *(undefined4 *)(param_2 + 0xc);
  param_1[1] = *(undefined4 *)(param_2 + 0x10);
  param_1[2] = *(undefined4 *)(param_2 + 0x14);
  param_1[3] = 0;
  fVar4 = (float10)thunk_FUN_004991f0();
  uVar1 = *(uint *)(param_2 + 0x38);
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[4] = (float)((float10)uVar1 * (fVar4 * (float10)0.4000000059604645 + (float10)1.5) *
                      (float10)0.01);
  uVar2 = __ftol();
  param_1[0x13] = uVar2;
  param_1[0x11] = *(undefined4 *)(param_2 + 0x44);
  param_1[0x10] = 0;
  if (param_1[0x15] == -1) {
    param_1[0x16] = 1;
    iVar3 = thunk_FUN_00496250(*(undefined4 *)(param_2 + 0x4c),DAT_0058cc00);
    param_1[0x15] = iVar3;
    *(undefined4 *)(iVar3 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  return;
}

