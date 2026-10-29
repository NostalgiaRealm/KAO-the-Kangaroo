/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00457050 FUN_00457050
 * Signature and identifiers may be inferred. Body: 00457050-0045708d
 * Decompiler message: 
 */

void FUN_00457050(int param_1,char param_2)

{
  undefined4 auStack_44 [6];
  undefined1 local_2b;
  
  FUN_00456d4c(param_1,auStack_44);
  if (param_2 == '\x01') {
    local_2b = 2;
  }
  else if (param_2 == '\x02') {
    local_2b = 1;
  }
  else {
    local_2b = 0;
  }
  FUN_00456da8(param_1,(LPARAM)auStack_44);
  return;
}

