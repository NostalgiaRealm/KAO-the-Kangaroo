/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455960 FUN_00455960
 * Signature and identifiers may be inferred. Body: 00455960-0045597d
 * Decompiler message: 
 */

void FUN_00455960(int param_1)

{
  char cVar1;
  
  if ((*(int *)(param_1 + 500) == 0) || (*(char *)(param_1 + 0x1f8) == '\0')) {
    cVar1 = '\0';
  }
  else {
    cVar1 = '\x01';
  }
  FUN_00455908(param_1,cVar1);
  return;
}

