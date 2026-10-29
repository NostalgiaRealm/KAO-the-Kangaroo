/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00464ab0 reviewed_ilt_target_00464ab0
 * Signature and identifiers may be inferred. Body: 00464ab0-00464b57
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint reviewed_ilt_target_00464ab0
               (uint param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5,
               float param_6,float param_7,float param_8,float param_9)

{
  DAT_00565924 = param_4;
  _DAT_00565950 = param_5;
  DAT_00578d18 = 0;
  DAT_00566b70 = param_3;
  _DAT_00565d48 = (float)_DAT_00566bbc * param_8;
  _DAT_00566b48 = DAT_00565fe8 * param_7;
  DAT_00565fdc = DAT_00566b60 * param_6;
  DAT_00565c78 = DAT_00566a24 * param_9;
  if (param_3 == 0) {
    DAT_00578d08 = param_2;
    DAT_005660a4 = param_1;
    DAT_005660ac = param_1;
    DAT_00578d0c = (param_2 + 1U) % (uint)(&DAT_00565d5c)[param_1];
    return (param_2 + 1U) / (uint)(&DAT_00565d5c)[param_1];
  }
  DAT_00578d0c = param_2;
  DAT_005660ac = param_1;
  return param_1;
}

