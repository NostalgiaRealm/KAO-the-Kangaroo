/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004466ec reviewed_launcher_004466ec
 * Signature and identifiers may be inferred. Body: 004466ec-00446743
 * Decompiler message: 
 */

void reviewed_launcher_004466ec(int *param_1,int param_2)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  bool bVar2;
  
  (**(code **)(*param_1 + -0x10))(param_1,param_2);
  if (*(char *)((int)param_1 + 0x217) == '\x01') {
    iVar1 = FUN_00432394(param_1);
    bVar2 = iVar1 == *(int *)(param_2 + 8);
    func_0x00445cc4(param_1,bVar2);
    if ((bVar2) && ((*(byte *)(*(int *)(DAT_0047d7d0 + 0x38) + 0x44) & 4) != 0)) {
      FUN_00403020(*(int **)(DAT_0047d7d0 + 0x38),CONCAT31((int3)((uint)extraout_EDX >> 8),1),
                   extraout_ECX);
    }
  }
  return;
}

