/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00405300 FUN_00405300
 * Signature and identifiers may be inferred. Body: 00405300-0040531e
 * Decompiler message: 
 */

void FUN_00405300(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_00402704(8);
  *puVar1 = DAT_0047b018;
  puVar1[1] = param_1;
  DAT_0047b018 = puVar1;
  return;
}

