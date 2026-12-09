/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000eae9 FUN_1000eae9
 * Signature and identifiers may be inferred. Body: 1000eae9-1000eb67
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000eae9(uint param_1)

{
  int *piVar1;
  DWORD *pDVar2;
  int iVar3;
  DWORD nStdHandle;
  
  if (param_1 < DAT_100e063c) {
    iVar3 = (param_1 & 0x1f) * 0x24;
    piVar1 = (int *)((&DAT_100e0500)[(int)param_1 >> 5] + iVar3);
    if (((*(byte *)(piVar1 + 1) & 1) != 0) && (*piVar1 != -1)) {
      if (DAT_100deb5c == 1) {
        if (param_1 == 0) {
          nStdHandle = 0xfffffff6;
        }
        else if (param_1 == 1) {
          nStdHandle = 0xfffffff5;
        }
        else {
          if (param_1 != 2) goto LAB_1000eb45;
          nStdHandle = 0xfffffff4;
        }
        SetStdHandle(nStdHandle,(HANDLE)0x0);
      }
LAB_1000eb45:
      *(undefined4 *)((&DAT_100e0500)[(int)param_1 >> 5] + iVar3) = 0xffffffff;
      return 0;
    }
  }
  pDVar2 = FUN_1000e938();
  *pDVar2 = 9;
  pDVar2 = FUN_1000e941();
  *pDVar2 = 0;
  return 0xffffffff;
}

