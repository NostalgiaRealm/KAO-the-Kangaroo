/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bd3f1 FUN_004bd3f1
 * Signature and identifiers may be inferred. Body: 004bd3f1-004bd425
 * Decompiler message: 
 */

uint FUN_004bd3f1(uint param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = FUN_004bd466();
  uVar1 = uVar1 & ~param_2 | param_1 & param_2;
  FUN_004bd4f8(uVar1);
  return uVar1;
}

