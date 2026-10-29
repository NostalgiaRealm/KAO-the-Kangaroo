/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402ea5 thunk_FUN_00499540
 * Signature and identifiers may be inferred. Body: 00402ea5-00402ea9
 * Decompiler message: 
 */

void thunk_FUN_00499540(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined1 auStack_400 [1024];
  
  thunk_FUN_00499350(param_1,s__QueryInterface_4_004deb14,param_2);
  iVar1 = (*DAT_005ccd34)(param_3);
  if (iVar1 == 0) {
    thunk_FUN_00451800(auStack_400,s__DevError2__004deaf8,s_Graphics_004deb08);
    thunk_FUN_0042ec60(auStack_400);
  }
  return;
}

