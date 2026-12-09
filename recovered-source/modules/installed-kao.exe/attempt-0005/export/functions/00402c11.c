/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402c11 thunk_FUN_0049e480
 * Signature and identifiers may be inferred. Body: 00402c11-00402c15
 * Decompiler message: 
 */

void thunk_FUN_0049e480(undefined4 param_1,uint *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  
  if (DAT_005e355c < *param_2) {
    *param_2 = 0;
  }
  if (*(int *)(&DAT_005e3428 + *param_2 * 0x14) == 0) {
    *param_2 = 0;
  }
  DAT_005edfac = (uint)(*param_2 == 0);
  thunk_FUN_0049c6d0(param_1,&DAT_005ccf78);
  puVar2 = &DAT_005e7d38;
  for (iVar1 = 0x189c; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  DAT_005edfa8 = CallDLL();
  return;
}

