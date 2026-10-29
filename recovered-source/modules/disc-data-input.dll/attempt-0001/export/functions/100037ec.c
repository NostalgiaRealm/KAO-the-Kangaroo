/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100037ec FUN_100037ec
 * Signature and identifiers may be inferred. Body: 100037ec-1000380e
 * Decompiler message: 
 */

void __cdecl FUN_100037ec(int param_1,int param_2)

{
  if (param_1 < 0x14) {
    FUN_10004a73(param_1 + 0x1c);
    return;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(param_2 + 0x20));
  return;
}

