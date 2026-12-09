/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040104b thunk_FUN_00466290
 * Signature and identifiers may be inferred. Body: 0040104b-0040104f
 * Decompiler message: 
 */

uint thunk_FUN_00466290(uint param_1,uint param_2)

{
  uint uVar1;
  
  param_1 = param_1 & 0xffff;
  param_2 = param_2 & 0xffff;
  if (param_1 < param_2) {
    uVar1 = param_2 - param_1;
    if (0x8000 < uVar1) {
      return (param_1 - param_2) + 0x10000;
    }
  }
  else {
    uVar1 = param_1 - param_2;
    if (0x8000 < uVar1) {
      uVar1 = (param_2 - param_1) + 0x10000;
    }
  }
  return uVar1;
}

