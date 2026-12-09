/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000789c FUN_1000789c
 * Signature and identifiers may be inferred. Body: 1000789c-100078f0
 * Decompiler message: 
 */

char * __cdecl FUN_1000789c(undefined8 *param_1,char *param_2,size_t param_3)

{
  uint local_2c [6];
  int local_14;
  int local_10;
  
  FUN_1000b56c((int)*param_1,(int)((ulonglong)*param_1 >> 0x20),&local_14,local_2c);
  FUN_1000b4f5(param_2 + (local_14 == 0x2d),local_10 + param_3,(int)&local_14);
  FUN_100078f1(param_2,param_3,&local_14,'\0');
  return param_2;
}

