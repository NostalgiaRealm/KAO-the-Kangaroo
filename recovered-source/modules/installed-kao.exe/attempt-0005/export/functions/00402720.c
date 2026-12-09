/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402720 thunk_FUN_0042dc00
 * Signature and identifiers may be inferred. Body: 00402720-00402724
 * Decompiler message: 
 */

void thunk_FUN_0042dc00(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  
  *param_1 = 0xfffe;
  param_1[0xd] = param_2[0xc];
  param_1[0xe] = param_2[0xd];
  param_1[0xf] = param_2[0xe];
  puVar2 = param_1;
  for (iVar1 = 0xc; puVar2 = puVar2 + 1, iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = *param_2;
    param_2 = param_2 + 1;
  }
  param_1[0x11] = 0x3f800000;
  return;
}

