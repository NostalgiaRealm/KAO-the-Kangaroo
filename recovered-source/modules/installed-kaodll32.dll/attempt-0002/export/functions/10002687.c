/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 10002687 FUN_10002687
 * Signature and identifiers may be inferred. Body: 10002687-100026ed
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10002687(int param_1)

{
  undefined4 local_c;
  uint local_8;
  
  local_c = 1;
  for (local_8 = 0; local_8 < 4; local_8 = local_8 + 1) {
    if (*(char *)(local_8 + param_1) != (&DAT_10015c30)[local_8]) {
      local_c = 0;
    }
  }
  return local_c;
}

