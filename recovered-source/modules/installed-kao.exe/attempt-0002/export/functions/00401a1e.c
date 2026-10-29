/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401a1e thunk_FUN_00425240
 * Signature and identifiers may be inferred. Body: 00401a1e-00401a22
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4
thunk_FUN_00425240(undefined *param_1,undefined4 param_2,float *param_3,float param_4,uint param_5)

{
  int iVar1;
  
  if (param_4 <= 0.0) {
    return 0;
  }
  if (param_1 == (undefined *)0x0) {
    param_1 = &DAT_00523eb0;
  }
  DAT_00523eac = param_2;
  DAT_00523e78 = param_5 | 0x60;
  _DAT_00523ed4 = param_4 * param_4;
  DAT_00523ea8 = 0;
  _DAT_00523e9c = *param_3;
  _DAT_00523ea0 = param_3[1];
  _DAT_00523ea4 = param_3[2];
  _DAT_00523e98 = param_4;
  DAT_00523e8c = *param_3 - param_4;
  DAT_00523e80 = param_4 + *param_3;
  DAT_00523e90 = param_3[1] - param_4;
  DAT_00523e84 = param_4 + param_3[1];
  DAT_00523e94 = param_3[2] - param_4;
  DAT_00523e88 = param_4 + param_3[2];
  DAT_00523e7c = param_1;
  iVar1 = FUN_004253d0(DAT_0063573c,DAT_00635738,0,0);
  if (iVar1 == 0) {
    iVar1 = FUN_004253d0(DAT_00635744,DAT_00635740,1,0);
    if (iVar1 == 0) {
      iVar1 = FUN_004253d0(DAT_0063574c,DAT_00635748,0,1);
      if (iVar1 == 0) {
        FUN_004253d0(DAT_00635754,DAT_00635750,1,0);
      }
    }
  }
  return DAT_00523ea8;
}

