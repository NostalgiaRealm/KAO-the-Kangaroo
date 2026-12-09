/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10004ab5 gap_routine_10004ab5
 * Signature and identifiers may be inferred. Body: 10004ab5-10004b35
 * Decompiler message: 
 */

int gap_routine_10004ab5(void)

{
  FILE *pFVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = 0;
  FUN_10002126(2);
  iVar5 = 3;
  if (3 < DAT_10009420) {
    do {
      iVar4 = iVar5 * 4;
      pFVar1 = *(FILE **)(iVar4 + DAT_10008408);
      if (pFVar1 != (FILE *)0x0) {
        if (((pFVar1->_flag & 0x83) != 0) && (iVar2 = FUN_10005070(pFVar1), iVar2 != -1)) {
          iVar3 = iVar3 + 1;
        }
        if (0x13 < iVar5) {
          DeleteCriticalSection((LPCRITICAL_SECTION)(*(int *)(iVar4 + DAT_10008408) + 0x20));
          FUN_10003b25(*(LPVOID *)(iVar4 + DAT_10008408));
          *(undefined4 *)(iVar4 + DAT_10008408) = 0;
        }
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < DAT_10009420);
  }
  FUN_10002187(2);
  return iVar3;
}

