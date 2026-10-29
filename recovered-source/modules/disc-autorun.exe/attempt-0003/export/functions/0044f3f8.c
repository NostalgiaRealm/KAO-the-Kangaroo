/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044f3f8 reviewed_launcher_0044f3f8
 * Signature and identifiers may be inferred. Body: 0044f3f8-0044f410
 * Decompiler message: 
 */

void reviewed_launcher_0044f3f8(int param_1)

{
  LPCSTR lpFileName;
  
  lpFileName = FUN_00403f2c(*(undefined **)(param_1 + 4));
  WritePrivateProfileStringA((LPCSTR)0x0,(LPCSTR)0x0,(LPCSTR)0x0,lpFileName);
  return;
}

