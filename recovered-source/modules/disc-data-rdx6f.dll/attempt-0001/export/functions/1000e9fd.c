/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000e9fd FUN_1000e9fd
 * Signature and identifiers may be inferred. Body: 1000e9fd-1000ea78
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000e9fd(uint param_1,HANDLE param_2)

{
  DWORD *pDVar1;
  int iVar2;
  DWORD nStdHandle;
  
  if (param_1 < DAT_100e065c) {
    iVar2 = (param_1 & 0x1f) * 0x24;
    if (*(int *)((&DAT_100e0520)[(int)param_1 >> 5] + iVar2) == -1) {
      if (DAT_100deb64 == 1) {
        if (param_1 == 0) {
          nStdHandle = 0xfffffff6;
        }
        else if (param_1 == 1) {
          nStdHandle = 0xfffffff5;
        }
        else {
          if (param_1 != 2) goto LAB_1000ea56;
          nStdHandle = 0xfffffff4;
        }
        SetStdHandle(nStdHandle,param_2);
      }
LAB_1000ea56:
      *(HANDLE *)((&DAT_100e0520)[(int)param_1 >> 5] + iVar2) = param_2;
      return 0;
    }
  }
  pDVar1 = FUN_1000e8c8();
  *pDVar1 = 9;
  pDVar1 = FUN_1000e8d1();
  *pDVar1 = 0;
  return 0xffffffff;
}

