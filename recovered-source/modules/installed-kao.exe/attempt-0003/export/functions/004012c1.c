/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004012c1 thunk_FUN_00406d00
 * Signature and identifiers may be inferred. Body: 004012c1-004012c5
 * Decompiler message: 
 */

void thunk_FUN_00406d00(void)

{
  if (DAT_005ccf78 != 0) {
    DAT_004e4c98 = 0;
    (**(code **)(*DAT_0050bdc8 + 0x48))(DAT_0050bdc8);
    (**(code **)(*DAT_0050bdc8 + 0x34))(DAT_0050bdc8,0);
    if (DAT_005ccf7c == 2) {
      (**(code **)(*DAT_004e4c94 + 0x48))(DAT_004e4c94);
      (**(code **)(*DAT_004e4c94 + 0x34))(DAT_004e4c94,0);
    }
  }
  return;
}

