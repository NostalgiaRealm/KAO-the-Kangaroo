/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00426ea4 reviewed_launcher_00426ea4
 * Signature and identifiers may be inferred. Body: 00426ea4-00426ee0
 * Decompiler message: 
 */

void reviewed_launcher_00426ea4(int *param_1)

{
  char cVar1;
  
  cVar1 = *(char *)((int)param_1 + 0x1fa);
  if (cVar1 == '\0') {
    if (*(char *)((int)param_1 + 0x1f9) == '\0') {
      FUN_00426f2c(param_1,'\x01');
      return;
    }
    FUN_00426f2c(param_1,'\x02');
  }
  else {
    if (cVar1 == '\x01') {
      FUN_00426f2c(param_1,'\0');
      return;
    }
    if (cVar1 == '\x02') {
      FUN_00426f2c(param_1,'\x01');
    }
  }
  return;
}

