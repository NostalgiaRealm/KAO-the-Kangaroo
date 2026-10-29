/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00436884 FUN_00436884
 * Signature and identifiers may be inferred. Body: 00436884-0043695c
 * Decompiler message: 
 */

void FUN_00436884(undefined4 param_1,char param_2)

{
  int iVar1;
  
  if ((PTR_DAT_0047cde8[8] != '\0') && (param_2 != '\x03')) {
    if (param_2 == '\0') {
      FUN_00436868();
    }
    else {
      FUN_00436868();
      if (DAT_0047b804 != 0) {
        iVar1 = (*DAT_0047d790)();
        if (iVar1 != 0) {
          (*DAT_0047d798)();
          if (param_2 == '\x01') {
            (*DAT_0047d7a0)();
          }
          else if (param_2 == '\x02') {
            (*DAT_0047d7a0)();
          }
          else {
            (*DAT_0047d7a0)();
            (*DAT_0047d798)();
          }
          (*DAT_0047d79c)();
          (*DAT_0047d794)();
        }
      }
    }
  }
  return;
}

