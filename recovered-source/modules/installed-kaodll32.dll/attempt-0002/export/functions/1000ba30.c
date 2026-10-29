/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000ba30 FUN_1000ba30
 * Signature and identifiers may be inferred. Body: 1000ba30-1000ba6f
 * Decompiler message: 
 */

int __cdecl FUN_1000ba30(SIZE_T param_1,int param_2)

{
  int iVar1;
  
  if (0xffffffe0 < param_1) {
    return 0;
  }
  if (param_1 == 0) {
    param_1 = 1;
  }
  while( true ) {
    iVar1 = FUN_1000ba70(param_1);
    if (iVar1 != 0) {
      return iVar1;
    }
    if (param_2 == 0) break;
    iVar1 = FUN_1000dfd0(param_1);
    if (iVar1 == 0) {
      return 0;
    }
  }
  return 0;
}

