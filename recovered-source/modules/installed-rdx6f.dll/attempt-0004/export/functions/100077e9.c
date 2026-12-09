/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100077e9 FUN_100077e9
 * Signature and identifiers may be inferred. Body: 100077e9-10007849
 * Decompiler message: 
 */

undefined1 * __cdecl FUN_100077e9(undefined8 *param_1,undefined1 *param_2,int param_3,int param_4)

{
  uint local_2c [6];
  int local_14 [4];
  
  FUN_1000b5dc((int)*param_1,(int)((ulonglong)*param_1 >> 0x20),local_14,local_2c);
  FUN_1000b565(param_2 + (uint)(0 < param_3) + (uint)(local_14[0] == 0x2d),param_3 + 1,(int)local_14
              );
  FUN_1000784a(param_2,param_3,param_4,local_14,'\0');
  return param_2;
}

