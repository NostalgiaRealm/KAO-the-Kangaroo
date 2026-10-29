/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00456e48 FUN_00456e48
 * Signature and identifiers may be inferred. Body: 00456e48-00456e8d
 * Decompiler message: 
 */

void FUN_00456e48(int param_1,uint param_2)

{
  undefined4 uStack_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_30;
  
  FUN_00456d4c(param_1,&uStack_44);
  local_40 = 0x40000000;
  if (param_2 == 0x80000008) {
    local_3c = 0x40000000;
  }
  else {
    local_30 = FUN_004169e8(param_2);
  }
  FUN_00456da8(param_1,(LPARAM)&uStack_44);
  return;
}

