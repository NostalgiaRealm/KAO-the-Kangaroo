/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000dfa5 ___add_12
 * Signature and identifiers may be inferred. Body: 1000dfa5-1000e002
 * Decompiler message: 
 */

/* Library Function - Single Match
    ___add_12
   
   Library: Visual Studio 2003 Release */

void __cdecl ___add_12(uint *param_1,uint *param_2)

{
  int iVar1;
  
  iVar1 = FUN_1000df84(*param_1,*param_2,param_1);
  if (iVar1 != 0) {
    iVar1 = FUN_1000df84(param_1[1],1,param_1 + 1);
    if (iVar1 != 0) {
      param_1[2] = param_1[2] + 1;
    }
  }
  iVar1 = FUN_1000df84(param_1[1],param_2[1],param_1 + 1);
  if (iVar1 != 0) {
    param_1[2] = param_1[2] + 1;
  }
  FUN_1000df84(param_1[2],param_2[2],param_1 + 2);
  return;
}

