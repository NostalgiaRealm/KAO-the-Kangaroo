/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00404f14 FUN_00404f14
 * Signature and identifiers may be inferred. Body: 00404f14-00404f37
 * Decompiler message: 
 */

int FUN_00404f14(int param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0047b014;
  while( true ) {
    if (puVar1 == (undefined4 *)0x0) {
      return param_1;
    }
    if (((param_1 == puVar1[1]) || (param_1 == puVar1[2])) || (param_1 == puVar1[3])) break;
    puVar1 = (undefined4 *)*puVar1;
  }
  return puVar1[4];
}

