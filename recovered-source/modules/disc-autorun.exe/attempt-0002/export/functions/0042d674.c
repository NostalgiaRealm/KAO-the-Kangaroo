/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042d674 FUN_0042d674
 * Signature and identifiers may be inferred. Body: 0042d674-0042d6b9
 * Decompiler message: 
 */

void FUN_0042d674(int *param_1,int param_2)

{
  FUN_0042be8c(param_1,param_1);
  (**(code **)(*param_1 + -0x10))(param_1,param_2);
  if ((*(byte *)(param_1 + 0x10) & 2) != 0) {
    FUN_0042c4d8(param_1,'\x01');
  }
  if ((*(byte *)(param_1 + 0x10) & 8) != 0) {
    *(ushort *)(param_1 + 0x11) = *(ushort *)(param_1 + 0x11) | 2;
  }
  FUN_0042d630(param_1,param_2,0,0);
  return;
}

