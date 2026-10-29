/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00408f84 FUN_00408f84
 * Signature and identifiers may be inferred. Body: 00408f84-00408fbe
 * Decompiler message: 
 */

void FUN_00408f84(undefined *param_1)

{
  byte *pbVar1;
  undefined4 uVar2;
  float10 local_18;
  undefined *local_c;
  undefined1 local_8;
  
  pbVar1 = FUN_00403f2c(param_1);
  uVar2 = FUN_0040cedc(pbVar1,&local_18,'\0');
  if ((char)uVar2 == '\0') {
    local_8 = 0xb;
    local_c = param_1;
    FUN_00407dc0((undefined4 *)PTR_PTR_0047ca84,&local_c,0);
  }
  return;
}

