/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040225c thunk_FUN_004a6900
 * Signature and identifiers may be inferred. Body: 0040225c-00402260
 * Decompiler message: 
 */

void thunk_FUN_004a6900(void)

{
  undefined4 uVar1;
  
  DAT_00635534 = 1;
  DAT_004dfb54 = 0;
  uVar1 = CallDLL(DAT_00635518);
  CallDLL(uVar1);
  uVar1 = CallDLL(DAT_00634d0c);
  CallDLL(uVar1);
  uVar1 = 0;
  CallDLL(DAT_00634ce8,0);
  CallDLL(DAT_00634ce8,uVar1,s_KAO_Error_004dfb8c,0x10);
  CallDLL(DAT_00634ce8);
  return;
}

