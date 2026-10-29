/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100066fa FUN_100066fa
 * Signature and identifiers may be inferred. Body: 100066fa-10006752
 * Decompiler message: 
 */

int __cdecl FUN_100066fa(LPSTR param_1,WCHAR param_2)

{
  int iVar1;
  bool bVar2;
  
  InterlockedIncrement((LONG *)&DAT_1000a8dc);
  bVar2 = DAT_1000a8d8 != 0;
  if (bVar2) {
    InterlockedDecrement((LONG *)&DAT_1000a8dc);
    FUN_10004a73(0x13);
  }
  iVar1 = FUN_10006753(param_1,param_2);
  if (bVar2) {
    FUN_10004ad4(0x13);
  }
  else {
    InterlockedDecrement((LONG *)&DAT_1000a8dc);
  }
  return iVar1;
}

