/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00407e6c FUN_00407e6c
 * Signature and identifiers may be inferred. Body: 00407e6c-00407ea0
 * Decompiler message: 
 */

void FUN_00407e6c(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_00402704(0xc);
  *puVar1 = DAT_0047b134;
  puVar1[1] = *(undefined4 *)PTR_DAT_0047ca14;
  puVar1[2] = param_1;
  DAT_0047b134 = puVar1;
  *(undefined1 **)PTR_DAT_0047ca14 = &LAB_00407e40;
  return;
}

