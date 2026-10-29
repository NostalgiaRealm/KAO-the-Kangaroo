/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000c810 FUN_1000c810
 * Signature and identifiers may be inferred. Body: 1000c810-1000c81e
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000c810(int *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)*param_1;
  *param_1 = (int)(puVar1 + 1);
  return *puVar1;
}

