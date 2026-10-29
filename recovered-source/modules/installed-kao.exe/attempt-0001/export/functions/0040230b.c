/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040230b thunk_FUN_00443ee0
 * Signature and identifiers may be inferred. Body: 0040230b-0040230f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00443ee0(undefined4 param_1,undefined4 param_2,undefined4 param_3,float *param_4,
                       float param_5,undefined4 param_6,uint param_7)

{
  int iVar1;
  
  DAT_0054dd14 = param_7 | 0x60;
  _DAT_0054dd4c = param_5 * param_5;
  DAT_0054dd50 = param_6;
  DAT_0054dd18 = param_3;
  DAT_0054dd1c = param_2;
  DAT_0054dd48 = param_1;
  _DAT_0054dd38 = param_5;
  _DAT_0054dd3c = *param_4;
  _DAT_0054dd40 = param_4[1];
  _DAT_0054dd44 = param_4[2];
  _DAT_0054dd2c = *param_4 - param_5;
  _DAT_0054dd20 = param_5 + *param_4;
  _DAT_0054dd30 = param_4[1] - param_5;
  _DAT_0054dd24 = param_5 + param_4[1];
  _DAT_0054dd34 = param_4[2] - param_5;
  _DAT_0054dd28 = param_5 + param_4[2];
  iVar1 = FUN_00444010(DAT_0063573c,DAT_00635738);
  if (iVar1 == 0) {
    FUN_00444010(DAT_0063574c,DAT_00635748);
  }
  return;
}

