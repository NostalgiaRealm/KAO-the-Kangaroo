/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004312c0 FUN_004312c0
 * Signature and identifiers may be inferred. Body: 004312c0-00431315
 * Decompiler message: 
 */

void FUN_004312c0(int *param_1,int param_2)

{
  byte bVar1;
  int iVar2;
  undefined4 extraout_ECX;
  
  iVar2 = DAT_0047d748;
  if (*(char *)(DAT_0047d748 + 0x20) == '\0') {
    *(undefined1 *)(DAT_0047d748 + 0x20) = 1;
    iVar2 = FUN_0043659c(DAT_0047d748,0x68);
  }
  bVar1 = FUN_00441d78(CONCAT22((short)((uint)iVar2 >> 0x10),*(undefined2 *)(param_2 + 4)));
  *(byte *)(param_2 + 4) = bVar1;
  FUN_00403020(param_1,param_2,extraout_ECX);
  if (*(int *)(param_2 + 0xc) == 0) {
    (**(code **)(*param_1 + -0x10))(param_1,param_2);
  }
  return;
}

