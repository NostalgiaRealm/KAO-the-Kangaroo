/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042daf8 reviewed_launcher_0042daf8
 * Signature and identifiers may be inferred. Body: 0042daf8-0042db1d
 * Decompiler message: 
 */

void reviewed_launcher_0042daf8(int param_1)

{
  char cVar1;
  
  if (((*(byte *)(param_1 + 0x20) & 0x10) == 0) || ((*(byte *)(param_1 + 0x41) & 4) != 0)) {
    if ((*(char *)(param_1 + 0x47) == '\0') || ((*(byte *)(param_1 + 0x40) & 0x40) == 0)) {
      cVar1 = '\0';
    }
    else {
      cVar1 = '\x01';
    }
    FUN_0042c6e8(param_1,'\x01',cVar1);
  }
  return;
}

