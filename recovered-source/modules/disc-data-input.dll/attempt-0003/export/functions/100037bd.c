/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100037bd FUN_100037bd
 * Signature and identifiers may be inferred. Body: 100037bd-100037eb
 * Decompiler message: 
 */

void __cdecl FUN_100037bd(uint param_1)

{
  if ((0x100095c7 < param_1) && (param_1 < 0x10009829)) {
    FUN_10004a73(((int)(param_1 + 0xefff6a38) >> 5) + 0x1c);
    return;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x20));
  return;
}

