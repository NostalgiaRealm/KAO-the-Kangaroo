/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bfda6 ___add_12
 * Signature and identifiers may be inferred. Body: 004bfda6-004bfe03
 * Decompiler message: 
 */

/* Library Function - Single Match
    ___add_12
   
   Library: Visual Studio 2003 Release */

void ___add_12(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  
  iVar1 = FUN_004bfd85(*param_1,*param_2,param_1);
  if (iVar1 != 0) {
    iVar1 = FUN_004bfd85(param_1[1],1,param_1 + 1);
    if (iVar1 != 0) {
      param_1[2] = param_1[2] + 1;
    }
  }
  iVar1 = FUN_004bfd85(param_1[1],param_2[1],param_1 + 1);
  if (iVar1 != 0) {
    param_1[2] = param_1[2] + 1;
  }
  FUN_004bfd85(param_1[2],param_2[2],param_1 + 2);
  return;
}

