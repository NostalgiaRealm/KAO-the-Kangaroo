/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10008360 FUN_10008360
 * Signature and identifiers may be inferred. Body: 10008360-10008397
 * Decompiler message: 
 */

void __cdecl FUN_10008360(char *param_1,int param_2,int *param_3,int *param_4)

{
  char cVar1;
  
  do {
    if (param_2 < 1) {
      return;
    }
    param_2 = param_2 + -1;
    cVar1 = *param_1;
    param_1 = param_1 + 1;
    FUN_100082fa((int)cVar1,param_3,param_4);
  } while (*param_4 != -1);
  return;
}

