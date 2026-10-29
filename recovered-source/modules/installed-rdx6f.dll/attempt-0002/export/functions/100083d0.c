/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100083d0 FUN_100083d0
 * Signature and identifiers may be inferred. Body: 100083d0-10008407
 * Decompiler message: 
 */

void __cdecl FUN_100083d0(char *param_1,int param_2,int *param_3,int *param_4)

{
  char cVar1;
  
  do {
    if (param_2 < 1) {
      return;
    }
    param_2 = param_2 + -1;
    cVar1 = *param_1;
    param_1 = param_1 + 1;
    FUN_1000836a((int)cVar1,param_3,param_4);
  } while (*param_4 != -1);
  return;
}

