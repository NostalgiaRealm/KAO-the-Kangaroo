/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402040 reviewed_ilt_target_004593d0
 * Signature and identifiers may be inferred. Body: 00402040-00402044
 * Decompiler message: 
 */

void reviewed_ilt_target_004593d0
               (float param_1,undefined4 param_2,float param_3,float param_4,undefined4 param_5,
               float param_6,undefined4 param_7,undefined4 param_8)

{
  if (0.0 <= param_6) {
    if (1.0 < param_6) {
      param_6 = 1.0;
    }
  }
  else {
    param_6 = 0.0;
  }
  (*DAT_005ccda8)(5,0);
  thunk_FUN_00493ab0(param_1,param_2,param_3 * 100.0,param_4 * 48.0,param_5,param_8,0,0,0x3f800000,
                     0x3f800000);
  thunk_FUN_00493ab0(param_6 * 80.0 + param_1,param_2,param_3 * 20.0,param_4 * 48.0,param_5,param_7,
                     0,0,0x3f800000,0x3f800000);
  (*DAT_005ccda8)(5,2);
  return;
}

