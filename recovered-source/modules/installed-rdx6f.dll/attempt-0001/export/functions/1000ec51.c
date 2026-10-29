/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ec51 FUN_1000ec51
 * Signature and identifiers may be inferred. Body: 1000ec51-1000ecaf
 * Decompiler message: 
 */

void __cdecl FUN_1000ec51(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = (param_1 & 0x1f) * 0x24;
  iVar1 = (&DAT_100e0500)[(int)param_1 >> 5] + iVar2;
  if (*(int *)(iVar1 + 8) == 0) {
    FUN_10009fed(0x11);
    if (*(int *)(iVar1 + 8) == 0) {
      InitializeCriticalSection((LPCRITICAL_SECTION)(iVar1 + 0xc));
      *(int *)(iVar1 + 8) = *(int *)(iVar1 + 8) + 1;
    }
    FUN_1000a04e(0x11);
  }
  EnterCriticalSection((LPCRITICAL_SECTION)((&DAT_100e0500)[(int)param_1 >> 5] + 0xc + iVar2));
  return;
}

