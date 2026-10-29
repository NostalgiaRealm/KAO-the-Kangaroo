/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00401c78 FUN_00401c78
 * Signature and identifiers may be inferred. Body: 00401c78-00401ca6
 * Decompiler message: 
 */

undefined4 * FUN_00401c78(uint param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0047d490;
  while( true ) {
    if ((undefined4 **)puVar1 == &DAT_0047d490) {
      DAT_0047d430 = 3;
      return (undefined4 *)0x0;
    }
    if (((uint)puVar1[2] <= param_1) && (param_1 < (uint)(puVar1[2] + puVar1[3]))) break;
    puVar1 = (undefined4 *)*puVar1;
  }
  return puVar1;
}

