/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100118a8 FUN_100118a8
 * Signature and identifiers may be inferred. Body: 100118a8-100118d4
 * Decompiler message: 
 */

char * __cdecl FUN_100118a8(uint param_1,char *param_2,uint param_3)

{
  int iVar1;
  
  if ((param_3 == 10) && ((int)param_1 < 0)) {
    iVar1 = 1;
    param_3 = 10;
  }
  else {
    iVar1 = 0;
  }
  FUN_100118d5(param_1,param_2,param_3,iVar1);
  return param_2;
}

