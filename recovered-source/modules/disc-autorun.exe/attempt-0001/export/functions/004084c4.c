/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004084c4 FUN_004084c4
 * Signature and identifiers may be inferred. Body: 004084c4-004084eb
 * Decompiler message: 
 */

DWORD FUN_004084c4(undefined *param_1,DWORD param_2)

{
  LPCSTR lpFileName;
  BOOL BVar1;
  DWORD DVar2;
  
  DVar2 = 0;
  lpFileName = FUN_00403f2c(param_1);
  BVar1 = SetFileAttributesA(lpFileName,param_2);
  if (BVar1 == 0) {
    DVar2 = GetLastError();
  }
  return DVar2;
}

