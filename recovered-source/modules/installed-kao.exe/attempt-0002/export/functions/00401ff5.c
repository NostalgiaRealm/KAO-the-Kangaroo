/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401ff5 thunk_FUN_0040c620
 * Signature and identifiers may be inferred. Body: 00401ff5-00401ff9
 * Decompiler message: 
 */

void thunk_FUN_0040c620(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  undefined1 auStack_10 [16];
  
  thunk_FUN_004a3ca0(param_2,param_3);
  iVar1 = param_4;
  thunk_FUN_004a3ab0(param_1,param_4);
  if ((&DAT_00513d60)[iVar1 * 0xb8] != 0) {
    thunk_FUN_0043bf80(iVar1,param_1,&param_3,auStack_10);
  }
  return;
}

