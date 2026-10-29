/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10007779 FUN_10007779
 * Signature and identifiers may be inferred. Body: 10007779-100077d9
 * Decompiler message: 
 */

undefined1 * __cdecl FUN_10007779(undefined8 *param_1,undefined1 *param_2,int param_3,int param_4)

{
  uint local_2c [6];
  int local_14 [4];
  
  FUN_1000b56c((int)*param_1,(int)((ulonglong)*param_1 >> 0x20),local_14,local_2c);
  FUN_1000b4f5(param_2 + (uint)(0 < param_3) + (uint)(local_14[0] == 0x2d),param_3 + 1,(int)local_14
              );
  FUN_100077da(param_2,param_3,param_4,local_14,'\0');
  return param_2;
}

