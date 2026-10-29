/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003572 FUN_10003572
 * Signature and identifiers may be inferred. Body: 10003572-10003615
 * Decompiler message: 
 */

int __cdecl FUN_10003572(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = 0;
  iVar5 = 0;
  FUN_10004a73(2);
  iVar4 = 0;
  if (0 < DAT_1000bc60) {
    do {
      iVar2 = *(int *)(DAT_1000ac54 + iVar4 * 4);
      if ((iVar2 != 0) && ((*(byte *)(iVar2 + 0xc) & 0x83) != 0)) {
        FUN_100037ec(iVar4,iVar2);
        piVar1 = *(int **)(DAT_1000ac54 + iVar4 * 4);
        if ((piVar1[3] & 0x83U) != 0) {
          if (param_1 == 1) {
            iVar2 = FUN_100034df(piVar1);
            if (iVar2 != -1) {
              iVar3 = iVar3 + 1;
            }
          }
          else if ((param_1 == 0) && ((piVar1[3] & 2U) != 0)) {
            iVar2 = FUN_100034df(piVar1);
            if (iVar2 == -1) {
              iVar5 = -1;
            }
          }
        }
        FUN_1000383e(iVar4,*(int *)(DAT_1000ac54 + iVar4 * 4));
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < DAT_1000bc60);
  }
  FUN_10004ad4(2);
  if (param_1 != 1) {
    iVar3 = iVar5;
  }
  return iVar3;
}

