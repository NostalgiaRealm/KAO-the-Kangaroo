/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004c08c8 FUN_004c08c8
 * Signature and identifiers may be inferred. Body: 004c08c8-004c08f2
 * Decompiler message: 
 */

undefined4 FUN_004c08c8(char *param_1)

{
  size_t sVar1;
  void *pvVar2;
  undefined4 uVar3;
  
  if (param_1 != (char *)0x0) {
    sVar1 = _strlen(param_1);
    pvVar2 = _malloc(sVar1 + 1);
    if (pvVar2 != (void *)0x0) {
      uVar3 = FUN_004b9910(pvVar2,param_1);
      return uVar3;
    }
  }
  return 0;
}

