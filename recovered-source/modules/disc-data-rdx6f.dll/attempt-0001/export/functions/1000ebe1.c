/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000ebe1 FUN_1000ebe1
 * Signature and identifiers may be inferred. Body: 1000ebe1-1000ec3f
 * Decompiler message: 
 */

void __cdecl FUN_1000ebe1(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = (param_1 & 0x1f) * 0x24;
  iVar1 = (&DAT_100e0520)[(int)param_1 >> 5] + iVar2;
  if (*(int *)(iVar1 + 8) == 0) {
    FUN_10009f7d(0x11);
    if (*(int *)(iVar1 + 8) == 0) {
      InitializeCriticalSection((LPCRITICAL_SECTION)(iVar1 + 0xc));
      *(int *)(iVar1 + 8) = *(int *)(iVar1 + 8) + 1;
    }
    FUN_10009fde(0x11);
  }
  EnterCriticalSection((LPCRITICAL_SECTION)((&DAT_100e0520)[(int)param_1 >> 5] + 0xc + iVar2));
  return;
}

