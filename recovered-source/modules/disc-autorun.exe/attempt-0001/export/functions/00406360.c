/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00406360 FUN_00406360
 * Signature and identifiers may be inferred. Body: 00406360-00406391
 * Decompiler message: 
 */

void FUN_00406360(undefined4 param_1)

{
  undefined *puVar1;
  
  DAT_0047b0ac = GetModuleHandleA((LPCSTR)0x0);
  puVar1 = &DAT_0047b0a8;
  DAT_0047b0b0 = 0;
  DAT_0047b0b4 = 0;
  DAT_0047d4d8 = DAT_0047b0ac;
  FUN_00406314();
  FUN_004038a4(param_1,(int)puVar1);
  return;
}

