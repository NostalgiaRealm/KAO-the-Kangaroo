/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00444ad4 FUN_00444ad4
 * Signature and identifiers may be inferred. Body: 00444ad4-00444b22
 * Decompiler message: 
 */

int FUN_00444ad4(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (((*(char *)(param_1 + 0x217) == '\x02') && (*(int *)(param_1 + 0x23c) != 0)) &&
     (iVar1 = FUN_00448208(DAT_0047d7d4), -1 < iVar1 + -1)) {
    iVar3 = 0;
    do {
      iVar2 = FUN_004481f4(DAT_0047d7d4,iVar3);
      if ((*(char *)(iVar2 + 0x217) == '\x01') && (param_2 = param_2 + -1, param_2 < 0)) {
        return iVar2;
      }
      iVar3 = iVar3 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return 0;
}

