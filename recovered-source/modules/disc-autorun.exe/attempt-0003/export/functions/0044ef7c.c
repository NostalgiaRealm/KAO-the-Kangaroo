/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044ef7c FUN_0044ef7c
 * Signature and identifiers may be inferred. Body: 0044ef7c-0044efd9
 * Decompiler message: 
 */

void FUN_0044ef7c(int param_1,undefined *param_2,undefined *param_3,int *param_4,undefined *param_5)

{
  LPCSTR lpFileName;
  LPCSTR lpDefault;
  LPCSTR lpKeyName;
  LPCSTR lpAppName;
  CHAR *lpReturnedString;
  DWORD DVar1;
  CHAR local_804 [2048];
  
  lpFileName = FUN_00403f2c(*(undefined **)(param_1 + 4));
  DVar1 = 0x800;
  lpReturnedString = local_804;
  lpDefault = FUN_00403f2c(param_5);
  lpKeyName = FUN_00403f2c(param_3);
  lpAppName = FUN_00403f2c(param_2);
  DVar1 = GetPrivateProfileStringA(lpAppName,lpKeyName,lpDefault,lpReturnedString,DVar1,lpFileName);
  FUN_00403bd0(param_4,(undefined4 *)local_804,DVar1);
  return;
}

