/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004011b3 thunk_FUN_00424840
 * Signature and identifiers may be inferred. Body: 004011b3-004011b7
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_00424840(int param_1,undefined4 *param_2,uint param_3)

{
  int iVar1;
  
  DAT_00523964 = param_3 | 0x60;
  DAT_00523d94 = param_1;
  DAT_00523990 = 0;
  _DAT_00523984 = (*(float *)(param_1 + 4) + *(float *)(param_1 + 0x10)) * 0.5;
  _DAT_00523988 = (*(float *)(param_1 + 8) + *(float *)(param_1 + 0x14)) * 0.5;
  _DAT_0052398c = (*(float *)(param_1 + 0xc) + *(float *)(param_1 + 0x18)) * 0.5;
  _DAT_00523974 = *(float *)(param_1 + 4);
  _DAT_00523978 = *(float *)(param_1 + 8);
  _DAT_0052397c = *(float *)(param_1 + 0xc);
  _DAT_00523968 = *(float *)(param_1 + 0x10);
  _DAT_0052396c = *(undefined4 *)(param_1 + 0x14);
  _DAT_00523970 = *(undefined4 *)(param_1 + 0x18);
  _DAT_00523d98 =
       (_DAT_00523988 - _DAT_00523978) * (_DAT_00523988 - _DAT_00523978) +
       (_DAT_0052398c - _DAT_0052397c) * (_DAT_0052398c - _DAT_0052397c) +
       (_DAT_00523984 - _DAT_00523974) * (_DAT_00523984 - _DAT_00523974);
  _DAT_00523980 = SQRT(_DAT_00523d98);
  iVar1 = FUN_00424a00(DAT_0063573c,DAT_00635738,0);
  if (((iVar1 == 0) && (iVar1 = FUN_00424a00(DAT_00635744,DAT_00635740,1), iVar1 == 0)) &&
     (iVar1 = FUN_00424a00(DAT_0063574c,DAT_00635748,0), iVar1 == 0)) {
    if (param_2 != (undefined4 *)0x0) {
      *param_2 = 0;
    }
    return 0;
  }
  if (param_2 != (undefined4 *)0x0) {
    *param_2 = DAT_00523990;
  }
  return 1;
}

