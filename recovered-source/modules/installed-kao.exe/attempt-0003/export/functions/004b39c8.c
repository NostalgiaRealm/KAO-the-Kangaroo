/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b39c8 seh_registered_handler_004b39c8
 * Signature and identifiers may be inferred. Body: 004b39c8-004b39e9
 * Decompiler message: 
 */

undefined4
seh_registered_handler_004b39c8
          (int param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined4 uVar1;
  
  uVar1 = 1;
  if ((*(uint *)(param_1 + 4) & 6) != 0) {
    *param_4 = param_2;
    uVar1 = 3;
  }
  return uVar1;
}

