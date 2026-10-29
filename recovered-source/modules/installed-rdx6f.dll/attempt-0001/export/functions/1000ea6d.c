/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ea6d FUN_1000ea6d
 * Signature and identifiers may be inferred. Body: 1000ea6d-1000eae8
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000ea6d(uint param_1,HANDLE param_2)

{
  DWORD *pDVar1;
  int iVar2;
  DWORD nStdHandle;
  
  if (param_1 < DAT_100e063c) {
    iVar2 = (param_1 & 0x1f) * 0x24;
    if (*(int *)((&DAT_100e0500)[(int)param_1 >> 5] + iVar2) == -1) {
      if (DAT_100deb5c == 1) {
        if (param_1 == 0) {
          nStdHandle = 0xfffffff6;
        }
        else if (param_1 == 1) {
          nStdHandle = 0xfffffff5;
        }
        else {
          if (param_1 != 2) goto LAB_1000eac6;
          nStdHandle = 0xfffffff4;
        }
        SetStdHandle(nStdHandle,param_2);
      }
LAB_1000eac6:
      *(HANDLE *)((&DAT_100e0500)[(int)param_1 >> 5] + iVar2) = param_2;
      return 0;
    }
  }
  pDVar1 = FUN_1000e938();
  *pDVar1 = 9;
  pDVar1 = FUN_1000e941();
  *pDVar1 = 0;
  return 0xffffffff;
}

