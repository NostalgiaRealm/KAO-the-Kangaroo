/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ecd2 gap_routine_1000ecd2
 * Signature and identifiers may be inferred. Body: 1000ecd2-1000ed52
 * Decompiler message: 
 */

int gap_routine_1000ecd2(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = 0;
  FUN_10009fed(2);
  iVar5 = 3;
  if (3 < DAT_100e04e0) {
    do {
      iVar4 = iVar5 * 4;
      piVar1 = *(int **)(iVar4 + DAT_100df188);
      if (piVar1 != (int *)0x0) {
        if (((*(byte *)(piVar1 + 3) & 0x83) != 0) && (iVar2 = FUN_1001088d(piVar1), iVar2 != -1)) {
          iVar3 = iVar3 + 1;
        }
        if (0x13 < iVar5) {
          DeleteCriticalSection((LPCRITICAL_SECTION)(*(int *)(iVar4 + DAT_100df188) + 0x20));
          FUN_100073e0(*(undefined **)(iVar4 + DAT_100df188));
          *(undefined4 *)(iVar4 + DAT_100df188) = 0;
        }
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < DAT_100e04e0);
  }
  FUN_1000a04e(2);
  return iVar3;
}

