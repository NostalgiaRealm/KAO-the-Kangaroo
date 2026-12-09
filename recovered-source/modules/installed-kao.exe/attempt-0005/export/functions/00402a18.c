/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402a18 thunk_FUN_0046df10
 * Signature and identifiers may be inferred. Body: 00402a18-00402a1c
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort * thunk_FUN_0046df10(int param_1,ushort *param_2,int param_3,int param_4)

{
  DAT_0057cd08 = *(undefined4 *)(param_3 + 8);
  DAT_0057cd0c = *(undefined4 *)(param_3 + 0xc);
  DAT_0057cd00 = *(undefined4 *)(param_3 + 0x10);
  DAT_0057cd04 = *(undefined4 *)(param_3 + 0x14);
  _DAT_0057cd38 = param_1 << 0x18;
  DAT_0057cd18 = *(uint *)(param_4 + (uint)*param_2 * 4) & 0xffffff | _DAT_0057cd38;
  DAT_0057cd10 = (float)param_2[1] * 0.00390625;
  DAT_0057cd14 = (float)param_2[2] * 0.00390625;
  _DAT_0057cd48 = *(undefined4 *)(param_3 + 0x28);
  _DAT_0057cd4c = *(undefined4 *)(param_3 + 0x2c);
  _DAT_0057cd40 = *(undefined4 *)(param_3 + 0x30);
  _DAT_0057cd44 = *(undefined4 *)(param_3 + 0x34);
  _DAT_0057cd58 = *(uint *)(param_4 + (uint)param_2[3] * 4) & 0xffffff | _DAT_0057cd38;
  _DAT_0057cd50 = (float)param_2[4] * 0.00390625;
  _DAT_0057cd54 = (float)param_2[5] * 0.00390625;
  DAT_0057cd28 = *(undefined4 *)(param_3 + 0x48);
  DAT_0057cd2c = *(undefined4 *)(param_3 + 0x4c);
  DAT_0057cd20 = *(undefined4 *)(param_3 + 0x50);
  DAT_0057cd24 = *(undefined4 *)(param_3 + 0x54);
  _DAT_0057cd38 = *(uint *)(param_4 + (uint)param_2[6] * 4) & 0xffffff | _DAT_0057cd38;
  _DAT_0057cd30 = (float)param_2[7] * 0.00390625;
  _DAT_0057cd34 = (float)param_2[8] * 0.00390625;
  thunk_FUN_0043a3f0(&DAT_0057cd00,3);
  return param_2 + 9;
}

