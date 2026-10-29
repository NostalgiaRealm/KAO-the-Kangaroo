/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000790c FUN_1000790c
 * Signature and identifiers may be inferred. Body: 1000790c-10007960
 * Decompiler message: 
 */

char * __cdecl FUN_1000790c(undefined8 *param_1,char *param_2,size_t param_3)

{
  uint local_2c [6];
  int local_14;
  int local_10;
  
  FUN_1000b5dc((int)*param_1,(int)((ulonglong)*param_1 >> 0x20),&local_14,local_2c);
  FUN_1000b565(param_2 + (local_14 == 0x2d),local_10 + param_3,(int)&local_14);
  FUN_10007961(param_2,param_3,&local_14,'\0');
  return param_2;
}

