/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b36e9 FUN_004b36e9
 * Signature and identifiers may be inferred. Body: 004b36e9-004b3737
 * Decompiler message: 
 */

void FUN_004b36e9(undefined4 param_1,int param_2)

{
  void *pvVar1;
  
  pvVar1 = ExceptionList;
  FUN_004c0df0(param_1,0x4b3711,param_2,0);
  *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) & 0xfffffffd;
  *(void **)pvVar1 = ExceptionList;
  ExceptionList = pvVar1;
  return;
}

