/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000ec62 gap_routine_1000ec62
 * Signature and identifiers may be inferred. Body: 1000ec62-1000ece2
 * Decompiler message: 
 */

int gap_routine_1000ec62(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = 0;
  FUN_10009f7d(2);
  iVar5 = 3;
  if (3 < DAT_100e0500) {
    do {
      iVar4 = iVar5 * 4;
      piVar1 = *(int **)(iVar4 + DAT_100df1a8);
      if (piVar1 != (int *)0x0) {
        if (((*(byte *)(piVar1 + 3) & 0x83) != 0) && (iVar2 = FUN_1001081d(piVar1), iVar2 != -1)) {
          iVar3 = iVar3 + 1;
        }
        if (0x13 < iVar5) {
          DeleteCriticalSection((LPCRITICAL_SECTION)(*(int *)(iVar4 + DAT_100df1a8) + 0x20));
          FUN_10007370(*(undefined **)(iVar4 + DAT_100df1a8));
          *(undefined4 *)(iVar4 + DAT_100df1a8) = 0;
        }
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < DAT_100e0500);
  }
  FUN_10009fde(2);
  return iVar3;
}

