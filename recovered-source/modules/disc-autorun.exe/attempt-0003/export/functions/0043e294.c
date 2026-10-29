/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043e294 FUN_0043e294
 * Signature and identifiers may be inferred. Body: 0043e294-0043e2cb
 * Decompiler message: 
 */

void FUN_0043e294(int *param_1,int param_2)

{
  param_1[0xb] = param_2;
  FUN_0043e184(param_1);
  if ((PTR_DAT_0047cde8[9] != '\0') && (param_2 != 0)) {
    if (*(char *)((int)param_1 + 0x35) == '\0') {
      FUN_0043e218(param_1);
    }
    else {
      FUN_0043e74c(param_1);
    }
  }
  return;
}

