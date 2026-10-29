/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004013ed thunk_FUN_0045f320
 * Signature and identifiers may be inferred. Body: 004013ed-004013f1
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0045f320(uint *param_1)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = *(ushort *)((int)param_1 + 0x14a);
  *param_1 = *param_1 | 1;
  uVar2 = uVar1 >> 3;
  param_1[0x43] = 0;
  _DAT_00578dc8 = 0;
  DAT_00578dc4 = (float)(&DAT_00628c7c)[uVar2] * -1.0;
  DAT_005661c0 = 2;
  DAT_00578dcc = (float)(&DAT_0062ac7c)[uVar2] * -1.0;
  _DAT_004daaec = *(undefined4 *)(param_1[0x67] + 0x324);
  _DAT_004daae8 = *(undefined4 *)(param_1[0x67] + 800);
  DAT_004daaf0 = *(undefined4 *)(param_1[0x67] + 0x328);
  _DAT_004daaf4 = *(undefined4 *)(param_1[0x67] + 0x334);
  _DAT_004daaf8 = *(undefined4 *)(param_1[0x67] + 0x330);
  _DAT_004daafc = *(undefined4 *)(param_1[0x67] + 0x338);
  DAT_00565910 = *(undefined4 *)(param_1[0x67] + 0x1b4);
  DAT_00566b84 = *(undefined4 *)(param_1[0x67] + 0x1b0);
  *(undefined4 *)(param_1[0x67] + 0x408) = 1;
  thunk_FUN_0042ca40(param_1[0x67],1);
  DAT_00578d1c._2_2_ = uVar1;
  DAT_00578d24 = param_1[0x5e];
  DAT_00578d28 = param_1[0x5f];
  DAT_00578de0 = param_1;
  DAT_00578d2c = param_1[0x60];
  return;
}

