/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044f3c8 reviewed_launcher_0044f3c8
 * Signature and identifiers may be inferred. Body: 0044f3c8-0044f3f4
 * Decompiler message: 
 */

void reviewed_launcher_0044f3c8(int param_1,undefined *param_2,undefined *param_3)

{
  LPCSTR lpFileName;
  LPCSTR lpKeyName;
  LPCSTR lpAppName;
  LPCSTR lpString;
  
  lpFileName = FUN_00403f2c(*(undefined **)(param_1 + 4));
  lpString = (LPCSTR)0x0;
  lpKeyName = FUN_00403f2c(param_3);
  lpAppName = FUN_00403f2c(param_2);
  WritePrivateProfileStringA(lpAppName,lpKeyName,lpString,lpFileName);
  return;
}

