/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00449574 FUN_00449574
 * Signature and identifiers may be inferred. Body: 00449574-004495c2
 * Decompiler message: 
 */

undefined4 FUN_00449574(int param_1,int *param_2)

{
  if (*param_2 == 0x1a) {
    if (*(char *)(param_1 + 0x49) != '\0') {
      SetThreadLocale(0x400);
      FUN_0040bda8();
    }
    if (*(char *)(param_1 + 0x4a) != '\0') {
      FUN_004486d8(DAT_0047d7d4);
      if (*(char *)(param_1 + 0x78) != '\0') {
        FUN_0044a884(param_1,'\0');
        FUN_0044a884(param_1,'\x01');
      }
    }
  }
  return 0;
}

