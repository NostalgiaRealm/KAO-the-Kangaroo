/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000dfd0 FUN_1000dfd0
 * Signature and identifiers may be inferred. Body: 1000dfd0-1000dff0
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000dfd0(undefined4 param_1)

{
  int iVar1;
  
  if (DAT_1001988c != (code *)0x0) {
    iVar1 = (*DAT_1001988c)(param_1);
    if (iVar1 != 0) {
      return 1;
    }
  }
  return 0;
}

