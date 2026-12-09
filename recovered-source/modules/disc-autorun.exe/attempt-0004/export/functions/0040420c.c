/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040420c FUN_0040420c
 * Signature and identifiers may be inferred. Body: 0040420c-0040428e
 * Decompiler message: 
 */

void FUN_0040420c(BSTR param_1,LPCSTR param_2,int param_3)

{
  UINT UVar1;
  WCHAR local_810 [1024];
  
  if (param_3 < 1) {
    FUN_004041ac((undefined4 *)param_1);
  }
  else {
    if (param_3 < 0x400) {
      UVar1 = MultiByteToWideChar(0,0,param_2,param_3,local_810,0x400);
      if (0 < (int)UVar1) {
        FUN_00404290(param_1,local_810,UVar1);
        return;
      }
    }
    UVar1 = MultiByteToWideChar(0,0,param_2,param_3,(LPWSTR)0x0,0);
    FUN_00404290(param_1,(OLECHAR *)0x0,UVar1);
    MultiByteToWideChar(0,0,param_2,param_3,*(LPWSTR *)param_1,UVar1);
  }
  return;
}

