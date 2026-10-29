/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00448ef8 FUN_00448ef8
 * Signature and identifiers may be inferred. Body: 00448ef8-00448f26
 * Decompiler message: 
 */

void FUN_00448ef8(HWND param_1,int param_2)

{
  bool bVar1;
  
  bVar1 = FUN_00448ea0();
  if (bVar1) {
    FUN_00448ed0('\0');
  }
  ShowWindow(param_1,param_2);
  if (bVar1) {
    FUN_00448ed0('\x01');
  }
  return;
}

