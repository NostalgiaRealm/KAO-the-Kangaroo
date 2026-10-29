/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004059ac FUN_004059ac
 * Signature and identifiers may be inferred. Body: 004059ac-004059d3
 * Decompiler message: 
 */

void FUN_004059ac(undefined *param_1)

{
  char cVar1;
  
  do {
    cVar1 = FUN_004058a0(param_1);
    if (cVar1 == '\x1a') {
      return;
    }
  } while (cVar1 != '\r');
  cVar1 = FUN_004058a0(param_1);
  if (cVar1 != '\n') {
    if (cVar1 == '\x1a') {
      return;
    }
    *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + -1;
  }
  return;
}

