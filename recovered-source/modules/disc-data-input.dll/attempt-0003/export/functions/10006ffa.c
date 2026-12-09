/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006ffa FUN_10006ffa
 * Signature and identifiers may be inferred. Body: 10006ffa-10007058
 * Decompiler message: 
 */

void __cdecl FUN_10006ffa(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = (param_1 & 0x1f) * 0x24;
  iVar1 = (&DAT_1000ab20)[(int)param_1 >> 5] + iVar2;
  if (*(int *)(iVar1 + 8) == 0) {
    FUN_10004a73(0x11);
    if (*(int *)(iVar1 + 8) == 0) {
      InitializeCriticalSection((LPCRITICAL_SECTION)(iVar1 + 0xc));
      *(int *)(iVar1 + 8) = *(int *)(iVar1 + 8) + 1;
    }
    FUN_10004ad4(0x11);
  }
  EnterCriticalSection((LPCRITICAL_SECTION)((&DAT_1000ab20)[(int)param_1 >> 5] + 0xc + iVar2));
  return;
}

