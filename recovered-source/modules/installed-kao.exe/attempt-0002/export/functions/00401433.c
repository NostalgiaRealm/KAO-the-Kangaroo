/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401433 thunk_FUN_00463690
 * Signature and identifiers may be inferred. Body: 00401433-00401437
 * Decompiler message: 
 */

undefined4 thunk_FUN_00463690(short param_1,int param_2,int param_3)

{
  int iVar1;
  
  if (param_2 == 0) {
    return 0;
  }
  if ((DAT_00557d44 != 0) && (DAT_00557d3c < 0xfa)) {
    return 0;
  }
  if (param_2 < 100) {
    if (param_3 == 0) {
      iVar1 = DAT_00565a84 + DAT_0056621c * 4;
    }
    else {
      iVar1 = DAT_00565a84 + 0x28;
    }
    if ((int)DAT_00557d3c < iVar1) {
      return 0;
    }
  }
  if ((DAT_005661c0 == 1) || (DAT_005661c0 == 2)) {
    DAT_00566014 = 0;
  }
  else if (((ushort)(DAT_00578d1c._2_2_ - param_1) < 0x4000) ||
          (0xc000 < (ushort)(DAT_00578d1c._2_2_ - param_1))) {
    DAT_00566014 = 2;
  }
  else {
    DAT_00566014 = 1;
  }
  DAT_00565a84 = DAT_00557d3c;
  if (((DAT_00578d4c == 0) || (99 < param_2)) &&
     (DAT_004daad0 = DAT_004daad0 - param_2, DAT_004daad0 < 1)) {
    if (DAT_00578de0 != 0) {
      DAT_00578d20 = 0;
      DAT_00578d1c._0_2_ = 0;
      DAT_00578d7c = 2;
      *(undefined4 *)(DAT_00578de0 + 0x10c) = 1;
      thunk_FUN_004ab700(DAT_00578de0,0x3f800000,0x3f800000,0x3e4ccccd,0x3f800000,0,1);
      *(undefined4 *)(DAT_00578de0 + 0x60) = 0;
      DAT_00578de0 = 0;
      thunk_FUN_00463570(100);
      DAT_005661c0 = 0;
    }
    DAT_004daad0 = 0;
    DAT_00566998 = 999999;
    thunk_FUN_0042ebd0(s___4i__Hurt_004db0c8,DAT_00557d3c);
  }
  thunk_FUN_0041aea0();
  return 1;
}

