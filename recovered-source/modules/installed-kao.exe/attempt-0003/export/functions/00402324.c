/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402324 thunk_FUN_0042cfb0
 * Signature and identifiers may be inferred. Body: 00402324-00402328
 * Decompiler message: 
 */

void thunk_FUN_0042cfb0(undefined4 *param_1,uint param_2)

{
  float fVar1;
  undefined4 uVar2;
  uint uVar3;
  
  uVar3 = (param_2 & 0xffff) >> 3;
  fVar1 = (float)(&DAT_00628c7c)[uVar3];
  uVar2 = (&DAT_0062ac7c)[uVar3];
  param_1[1] = 0;
  *param_1 = uVar2;
  param_1[10] = uVar2;
  param_1[3] = 0;
  param_1[2] = -fVar1;
  param_1[4] = 0;
  param_1[5] = 0x3f800000;
  param_1[8] = fVar1;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[9] = 0;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  param_1[0xe] = 0;
  param_1[0xf] = 0x3f800000;
  return;
}

