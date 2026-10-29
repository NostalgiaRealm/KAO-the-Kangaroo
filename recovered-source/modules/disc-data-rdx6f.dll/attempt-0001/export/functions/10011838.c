/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10011838 FUN_10011838
 * Signature and identifiers may be inferred. Body: 10011838-10011864
 * Decompiler message: 
 */

char * __cdecl FUN_10011838(uint param_1,char *param_2,uint param_3)

{
  int iVar1;
  
  if ((param_3 == 10) && ((int)param_1 < 0)) {
    iVar1 = 1;
    param_3 = 10;
  }
  else {
    iVar1 = 0;
  }
  FUN_10011865(param_1,param_2,param_3,iVar1);
  return param_2;
}

