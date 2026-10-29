/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000eda5 FUN_1000eda5
 * Signature and identifiers may be inferred. Body: 1000eda5-1000ee48
 * Decompiler message: 
 */

int __cdecl FUN_1000eda5(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = 0;
  iVar5 = 0;
  FUN_10009f7d(2);
  iVar4 = 0;
  if (0 < DAT_100e0500) {
    do {
      iVar2 = *(int *)(DAT_100df1a8 + iVar4 * 4);
      if ((iVar2 != 0) && ((*(byte *)(iVar2 + 0xc) & 0x83) != 0)) {
        FUN_1000bfb4(iVar4,iVar2);
        piVar1 = *(int **)(DAT_100df1a8 + iVar4 * 4);
        if ((piVar1[3] & 0x83U) != 0) {
          if (param_1 == 1) {
            iVar2 = FUN_1000ed12(piVar1);
            if (iVar2 != -1) {
              iVar3 = iVar3 + 1;
            }
          }
          else if ((param_1 == 0) && ((piVar1[3] & 2U) != 0)) {
            iVar2 = FUN_1000ed12(piVar1);
            if (iVar2 == -1) {
              iVar5 = -1;
            }
          }
        }
        FUN_1000c006(iVar4,*(int *)(DAT_100df1a8 + iVar4 * 4));
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < DAT_100e0500);
  }
  FUN_10009fde(2);
  if (param_1 != 1) {
    iVar3 = iVar5;
  }
  return iVar3;
}

