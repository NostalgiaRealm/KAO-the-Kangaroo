/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00456f74 FUN_00456f74
 * Signature and identifiers may be inferred. Body: 00456f74-00456fcb
 * Decompiler message: 
 */

void FUN_00456f74(int param_1,byte param_2)

{
  undefined4 local_40;
  undefined4 local_3c;
  uint local_38;
  
  FUN_00456d4c(param_1,&local_40);
  local_3c = 0xf;
  if ((param_2 & 1) != 0) {
    local_38 = local_38 | 1;
  }
  if ((param_2 & 2) != 0) {
    local_38 = local_38 | 2;
  }
  if ((param_2 & 4) != 0) {
    local_38 = local_38 | 4;
  }
  if ((param_2 & 8) != 0) {
    local_38 = local_38 | 8;
  }
  FUN_00456da8(param_1,(LPARAM)&local_40);
  return;
}

