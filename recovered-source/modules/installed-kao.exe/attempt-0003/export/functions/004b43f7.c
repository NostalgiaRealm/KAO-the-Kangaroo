/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b43f7 FUN_004b43f7
 * Signature and identifiers may be inferred. Body: 004b43f7-004b4439
 * Decompiler message: 
 */

int FUN_004b43f7(char *param_1,undefined4 param_2)

{
  size_t sVar1;
  undefined4 uVar2;
  size_t sVar3;
  
  sVar1 = _strlen(param_1);
  uVar2 = FUN_004b9503(param_2);
  sVar3 = FUN_004b3eeb(param_1,1,sVar1,param_2);
  FUN_004b9590(uVar2,param_2);
  return (sVar3 == sVar1) - 1;
}

