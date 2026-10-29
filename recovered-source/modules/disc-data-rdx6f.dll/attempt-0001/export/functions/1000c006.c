/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000c006 FUN_1000c006
 * Signature and identifiers may be inferred. Body: 1000c006-1000c028
 * Decompiler message: 
 */

void __cdecl FUN_1000c006(int param_1,int param_2)

{
  if (param_1 < 0x14) {
    FUN_10009fde(param_1 + 0x1c);
    return;
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_2 + 0x20));
  return;
}

