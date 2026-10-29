/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044efdc reviewed_launcher_0044efdc
 * Signature and identifiers may be inferred. Body: 0044efdc-0044f045
 * Decompiler message: 
 */

void reviewed_launcher_0044efdc
               (int param_1,undefined *param_2,undefined *param_3,undefined *param_4)

{
  LPCSTR lpFileName;
  LPCSTR lpString;
  LPCSTR lpKeyName;
  LPCSTR lpAppName;
  BOOL BVar1;
  undefined4 uVar2;
  undefined4 uStack_c;
  undefined1 uStack_8;
  
  lpFileName = FUN_00403f2c(*(undefined **)(param_1 + 4));
  lpString = FUN_00403f2c(param_4);
  lpKeyName = FUN_00403f2c(param_3);
  lpAppName = FUN_00403f2c(param_2);
  BVar1 = WritePrivateProfileStringA(lpAppName,lpKeyName,lpString,lpFileName);
  if (BVar1 == 0) {
    uStack_c = *(undefined4 *)(param_1 + 4);
    uStack_8 = 0xb;
    uVar2 = FUN_0040b16c((int)&DAT_004072f0,'\x01',(undefined4 *)PTR_PTR_0047cd04,0,&uStack_c);
    FUN_0040359c(uVar2);
  }
  return;
}

