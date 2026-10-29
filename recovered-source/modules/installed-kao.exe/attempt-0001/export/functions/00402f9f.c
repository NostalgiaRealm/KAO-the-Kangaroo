/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402f9f thunk_FUN_00428ac0
 * Signature and identifiers may be inferred. Body: 00402f9f-00402fa3
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00428ac0(void)

{
  undefined *puVar1;
  undefined1 auStack_400 [1024];
  
  if (DAT_0055b1b4 != 0) {
    if (DAT_0055ace8 == 0) {
      FUN_004b364e(auStack_400,s_world__s_camera_bin_004cfb20,&DAT_0055a888);
    }
    else {
      puVar1 = &DAT_004cfb58;
      if (DAT_00559c9c == 0) {
        puVar1 = &DAT_004cfb54;
      }
      FUN_004b364e(auStack_400,s_world__s_camera__s_bin_004cfb38,&DAT_0055a888,puVar1);
    }
    thunk_FUN_0042a100(&DAT_005247f8,auStack_400);
    return;
  }
  thunk_FUN_004287b0();
  if (DAT_0055b1b4 == 0) {
    DAT_0052486c = DAT_0055ad00;
    _DAT_00524834 = DAT_0055ad0c;
    DAT_00524864 = DAT_0055ad0c;
    DAT_00524830 = DAT_0055b1c0;
    DAT_00524838 = 0;
    DAT_00524934 = 0;
    DAT_00524930 = 0;
    _DAT_005248f8 = DAT_0055b1c0;
    DAT_0052489c = DAT_0055b18c;
    _DAT_005248fc = DAT_0055b18c;
    DAT_005248dc._2_2_ = __ftol();
    DAT_005248e0 = DAT_005248dc._2_2_;
  }
  return;
}

