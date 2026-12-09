/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003bc7 FUN_10003bc7
 * Signature and identifiers may be inferred. Body: 10003bc7-10003bf3
 * Decompiler message: 
 */

char * __cdecl FUN_10003bc7(uint param_1,char *param_2,uint param_3)

{
  int iVar1;
  
  if ((param_3 == 10) && ((int)param_1 < 0)) {
    iVar1 = 1;
    param_3 = 10;
  }
  else {
    iVar1 = 0;
  }
  FUN_10003bf4(param_1,param_2,param_3,iVar1);
  return param_2;
}

