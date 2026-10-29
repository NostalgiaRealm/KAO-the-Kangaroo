/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401f3c thunk_FUN_00443540
 * Signature and identifiers may be inferred. Body: 00401f3c-00401f40
 * Decompiler message: 
 */

void thunk_FUN_00443540(undefined4 param_1,int param_2)

{
  undefined4 *puVar1;
  
  puVar1 = &DAT_005495dc;
  do {
    if (puVar1 != (undefined4 *)0x0) {
      (*DAT_005ccd8c)(param_1,param_2,&DAT_004d29e4,puVar1);
    }
    puVar1 = puVar1 + 0x40;
    param_2 = param_2 + 0x10;
  } while (puVar1 < &DAT_00549edc);
  return;
}

