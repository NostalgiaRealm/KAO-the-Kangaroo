/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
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

