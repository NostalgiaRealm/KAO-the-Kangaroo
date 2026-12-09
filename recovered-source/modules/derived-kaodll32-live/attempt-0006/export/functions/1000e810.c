/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000e810 gap_routine_1000e810
 * Signature and identifiers may be inferred. Body: 1000e810-1000e823
 * Decompiler message: 
 */

int gap_routine_1000e810(void)

{
  FILE *_File;
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = gap_routine_1000f8e0();
  if (DAT_10016ba0 != '\0') {
    iVar1 = 0;
    iVar4 = 3;
    if (3 < DAT_1001bf08) {
      iVar3 = 0xc;
      do {
        _File = *(FILE **)(DAT_1001bf0c + iVar3);
        if (_File != (FILE *)0x0) {
          if ((_File->_flag & 0x83U) != 0) {
            iVar2 = _fclose(_File);
            if (iVar2 != -1) {
              iVar1 = iVar1 + 1;
            }
          }
          if (0x4f < iVar3) {
            FUN_1000b9f0(*(LPVOID *)(DAT_1001bf0c + iVar3));
            *(undefined4 *)(DAT_1001bf0c + iVar3) = 0;
          }
        }
        iVar3 = iVar3 + 4;
        iVar4 = iVar4 + 1;
      } while (iVar4 < DAT_1001bf08);
    }
    return iVar1;
  }
  return iVar1;
}

