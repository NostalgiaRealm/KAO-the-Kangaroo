/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401735 thunk_FUN_00463570
 * Signature and identifiers may be inferred. Body: 00401735-00401739
 * Decompiler message: 
 */

void thunk_FUN_00463570(int param_1)

{
  if (((DAT_00578d4c == 0) || (99 < param_1)) &&
     (DAT_004daad0 = DAT_004daad0 - param_1, DAT_004daad0 < 1)) {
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
  return;
}

