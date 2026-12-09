/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042da08 reviewed_launcher_0042da08
 * Signature and identifiers may be inferred. Body: 0042da08-0042da44
 * Decompiler message: 
 */

void reviewed_launcher_0042da08(int *param_1)

{
  bool bVar1;
  
  (**(code **)(*param_1 + -0x10))();
  bVar1 = FUN_0042c4c8(param_1);
  if (bVar1) {
    FUN_0042c4d8(param_1,'\0');
    if ((*(byte *)(param_1 + 0x11) & 1) != 0) {
      FUN_0042d260((int)param_1,0x202,0,0xffffffff);
      return;
    }
  }
  else {
    *(ushort *)(param_1 + 0x11) = *(ushort *)(param_1 + 0x11) & 0xfffe;
  }
  return;
}

