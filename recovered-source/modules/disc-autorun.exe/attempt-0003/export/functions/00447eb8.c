/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00447eb8 reviewed_launcher_00447eb8
 * Signature and identifiers may be inferred. Body: 00447eb8-00447ef3
 * Decompiler message: 
 */

void reviewed_launcher_00447eb8(int *param_1)

{
  int iVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  int iVar3;
  
  FUN_004318cc(param_1);
  if ((*(byte *)(param_1 + 8) & 8) == 0) {
    iVar1 = FUN_00430c8c((int)param_1);
    if (-1 < iVar1 + -1) {
      iVar3 = 0;
      do {
        piVar2 = (int *)FUN_00430ca0((int)param_1,iVar3);
        FUN_0042c1d4(piVar2,CONCAT31((int3)((uint)extraout_EDX >> 8),
                                     *(undefined1 *)((int)param_1 + 0x47)),extraout_ECX);
        iVar3 = iVar3 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
  }
  return;
}

