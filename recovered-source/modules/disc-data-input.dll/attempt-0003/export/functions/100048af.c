/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100048af FUN_100048af
 * Signature and identifiers may be inferred. Body: 100048af-100048e6
 * Decompiler message: 
 */

void __cdecl FUN_100048af(char *param_1,int param_2,int *param_3,int *param_4)

{
  char cVar1;
  
  do {
    if (param_2 < 1) {
      return;
    }
    param_2 = param_2 + -1;
    cVar1 = *param_1;
    param_1 = param_1 + 1;
    FUN_10004849((int)cVar1,param_3,param_4);
  } while (*param_4 != -1);
  return;
}

