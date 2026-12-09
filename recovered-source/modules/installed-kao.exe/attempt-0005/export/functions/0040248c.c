/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040248c thunk_FUN_00422060
 * Signature and identifiers may be inferred. Body: 0040248c-00402490
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4
thunk_FUN_00422060(undefined4 *param_1,undefined4 *param_2,float *param_3,float *param_4,
                  uint param_5)

{
  undefined4 *puVar1;
  
  if (*param_3 <= *param_4) {
    _DAT_005238fc = *param_4;
  }
  else {
    _DAT_005238fc = *param_3;
  }
  if (param_3[1] <= param_4[1]) {
    _DAT_00523900 = param_4[1];
  }
  else {
    _DAT_00523900 = param_3[1];
  }
  if (param_3[2] <= param_4[2]) {
    _DAT_00523904 = param_4[2];
  }
  else {
    _DAT_00523904 = param_3[2];
  }
  if (*param_4 <= *param_3) {
    _DAT_00523908 = *param_4;
  }
  else {
    _DAT_00523908 = *param_3;
  }
  if (param_4[1] <= param_3[1]) {
    _DAT_0052390c = param_4[1];
  }
  else {
    _DAT_0052390c = param_3[1];
  }
  if (param_4[2] <= param_3[2]) {
    _DAT_00523910 = param_4[2];
  }
  else {
    _DAT_00523910 = param_3[2];
  }
  _DAT_005238ec = *param_3;
  _DAT_005238f0 = param_3[1];
  _DAT_005238f4 = param_3[2];
  _DAT_00523914 = *param_4;
  _DAT_00523918 = param_4[1];
  _DAT_0052391c = param_4[2];
  _DAT_00523920 = 0x40000000;
  _DAT_005238e8 = 0x7f7d87d7;
  DAT_005238d8 = param_5 | 0x60;
  DAT_00523924 = (undefined4 *)0x0;
  _DAT_005238f8 =
       SQRT((param_3[1] - param_4[1]) * (param_3[1] - param_4[1]) +
            (param_3[2] - param_4[2]) * (param_3[2] - param_4[2]) +
            (*param_3 - *param_4) * (*param_3 - *param_4));
  FUN_004222c0(DAT_0063573c,DAT_00635738,0,0);
  FUN_004222c0(DAT_00635744,DAT_00635740,1,0);
  FUN_004222c0(DAT_0063574c,DAT_00635748,0,1);
  FUN_004222c0(DAT_00635754,DAT_00635750,1,0);
  if (DAT_00523924 != (undefined4 *)0x0) {
    *param_2 = DAT_005238dc;
    param_2[1] = DAT_005238e0;
    param_2[2] = DAT_005238e4;
    puVar1 = DAT_00523924;
    *param_1 = *DAT_00523924;
    param_1[1] = puVar1[1];
    param_1[2] = puVar1[2];
    param_1[3] = puVar1[3];
    return 0;
  }
  return 1;
}

