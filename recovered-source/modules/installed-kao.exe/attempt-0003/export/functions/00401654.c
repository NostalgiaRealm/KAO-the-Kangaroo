/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401654 thunk_FUN_004a3ab0
 * Signature and identifiers may be inferred. Body: 00401654-00401658
 * Decompiler message: 
 */

void thunk_FUN_004a3ab0(undefined4 param_1,int param_2)

{
  thunk_FUN_004a33c0(param_1,&DAT_005f6410 +
                             ((DAT_0061a510 % *(uint *)(&DAT_0061a410 + param_2 * 4)) * 0x40 +
                             param_2) * 0x24,
                     &DAT_005f6410 +
                     (((DAT_0061a510 + 1) % *(uint *)(&DAT_0061a410 + param_2 * 4)) * 0x40 + param_2
                     ) * 0x24,DAT_0061a514);
  return;
}

