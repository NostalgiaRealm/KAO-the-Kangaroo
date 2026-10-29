/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004084ec FUN_004084ec
 * Signature and identifiers may be inferred. Body: 004084ec-00408503
 * Decompiler message: 
 */

bool FUN_004084ec(undefined *param_1)

{
  LPCSTR lpFileName;
  BOOL BVar1;
  
  lpFileName = FUN_00403f2c(param_1);
  BVar1 = DeleteFileA(lpFileName);
  return BVar1 != 0;
}

