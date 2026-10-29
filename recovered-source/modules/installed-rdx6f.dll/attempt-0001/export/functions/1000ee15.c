/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ee15 FUN_1000ee15
 * Signature and identifiers may be inferred. Body: 1000ee15-1000eeb8
 * Decompiler message: 
 */

int __cdecl FUN_1000ee15(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = 0;
  iVar5 = 0;
  FUN_10009fed(2);
  iVar4 = 0;
  if (0 < DAT_100e04e0) {
    do {
      iVar2 = *(int *)(DAT_100df188 + iVar4 * 4);
      if ((iVar2 != 0) && ((*(byte *)(iVar2 + 0xc) & 0x83) != 0)) {
        FUN_1000c024(iVar4,iVar2);
        piVar1 = *(int **)(DAT_100df188 + iVar4 * 4);
        if ((piVar1[3] & 0x83U) != 0) {
          if (param_1 == 1) {
            iVar2 = FUN_1000ed82(piVar1);
            if (iVar2 != -1) {
              iVar3 = iVar3 + 1;
            }
          }
          else if ((param_1 == 0) && ((piVar1[3] & 2U) != 0)) {
            iVar2 = FUN_1000ed82(piVar1);
            if (iVar2 == -1) {
              iVar5 = -1;
            }
          }
        }
        FUN_1000c076(iVar4,*(int *)(DAT_100df188 + iVar4 * 4));
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < DAT_100e04e0);
  }
  FUN_1000a04e(2);
  if (param_1 != 1) {
    iVar3 = iVar5;
  }
  return iVar3;
}

