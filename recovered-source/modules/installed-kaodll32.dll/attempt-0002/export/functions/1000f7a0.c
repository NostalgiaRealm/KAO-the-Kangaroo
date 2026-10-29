/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000f7a0 FUN_1000f7a0
 * Signature and identifiers may be inferred. Body: 1000f7a0-1000f812
 * Decompiler message: 
 */

int FUN_1000f7a0(void)

{
  FILE *_File;
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  iVar4 = 3;
  if (3 < DAT_1001bf08) {
    iVar2 = 0xc;
    do {
      _File = *(FILE **)(DAT_1001bf0c + iVar2);
      if (_File != (FILE *)0x0) {
        if ((_File->_flag & 0x83U) != 0) {
          iVar1 = _fclose(_File);
          if (iVar1 != -1) {
            iVar3 = iVar3 + 1;
          }
        }
        if (0x4f < iVar2) {
          FUN_1000b9f0(*(LPVOID *)(DAT_1001bf0c + iVar2));
          *(undefined4 *)(DAT_1001bf0c + iVar2) = 0;
        }
      }
      iVar2 = iVar2 + 4;
      iVar4 = iVar4 + 1;
    } while (iVar4 < DAT_1001bf08);
  }
  return iVar3;
}

