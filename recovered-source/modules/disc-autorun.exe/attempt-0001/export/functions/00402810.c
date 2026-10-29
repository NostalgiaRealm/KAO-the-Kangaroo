/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00402810 FUN_00402810
 * Signature and identifiers may be inferred. Body: 00402810-0040282b
 * Decompiler message: 
 */

void FUN_00402810(undefined *param_1)

{
  LPCSTR lpPathName;
  BOOL BVar1;
  
  lpPathName = FUN_00403f2c(param_1);
  BVar1 = SetCurrentDirectoryA(lpPathName);
  if ((short)BVar1 == 0) {
    FUN_00402804();
  }
  return;
}

