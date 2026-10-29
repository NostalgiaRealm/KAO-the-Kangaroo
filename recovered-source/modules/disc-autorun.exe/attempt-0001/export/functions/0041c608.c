/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041c608 FUN_0041c608
 * Signature and identifiers may be inferred. Body: 0041c608-0041c66d
 * Decompiler message: 
 */

int FUN_0041c608(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  FUN_0041c188(param_1);
  iVar1 = *(int *)(param_1 + 0x20);
  if ((param_2 < 0) || (*(int *)(iVar1 + 0x20) < param_2)) {
    FUN_004181cc((undefined4 *)PTR_PTR_0047ccf4);
  }
  FUN_0041c6c0(param_1);
  GdiFlush();
  if (0 < *(int *)(iVar1 + 0x38)) {
    param_2 = (*(int *)(iVar1 + 0x38) - param_2) + -1;
  }
  iVar2 = FUN_004184ac(*(int *)(iVar1 + 0x34),(uint)*(ushort *)(iVar1 + 0x3e),0x20);
  return iVar2 * param_2 + *(int *)(iVar1 + 0x2c);
}

