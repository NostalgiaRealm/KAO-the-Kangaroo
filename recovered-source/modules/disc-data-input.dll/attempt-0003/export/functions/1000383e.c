/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000383e FUN_1000383e
 * Signature and identifiers may be inferred. Body: 1000383e-10003860
 * Decompiler message: 
 */

void __cdecl FUN_1000383e(int param_1,int param_2)

{
  if (param_1 < 0x14) {
    FUN_10004ad4(param_1 + 0x1c);
    return;
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_2 + 0x20));
  return;
}

