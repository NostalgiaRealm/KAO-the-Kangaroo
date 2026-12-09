/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10004bc9 FUN_10004bc9
 * Signature and identifiers may be inferred. Body: 10004bc9-10004c6c
 * Decompiler message: 
 */

int __cdecl FUN_10004bc9(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = 0;
  iVar5 = 0;
  FUN_10002126(2);
  iVar4 = 0;
  if (0 < DAT_10009420) {
    do {
      iVar2 = *(int *)(DAT_10008408 + iVar4 * 4);
      if ((iVar2 != 0) && ((*(byte *)(iVar2 + 0xc) & 0x83) != 0)) {
        FUN_10003889(iVar4,iVar2);
        piVar1 = *(int **)(DAT_10008408 + iVar4 * 4);
        if ((piVar1[3] & 0x83U) != 0) {
          if (param_1 == 1) {
            iVar2 = FUN_10004b36(piVar1);
            if (iVar2 != -1) {
              iVar3 = iVar3 + 1;
            }
          }
          else if ((param_1 == 0) && ((piVar1[3] & 2U) != 0)) {
            iVar2 = FUN_10004b36(piVar1);
            if (iVar2 == -1) {
              iVar5 = -1;
            }
          }
        }
        FUN_100038db(iVar4,*(int *)(DAT_10008408 + iVar4 * 4));
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < DAT_10009420);
  }
  FUN_10002187(2);
  if (param_1 != 1) {
    iVar3 = iVar5;
  }
  return iVar3;
}

