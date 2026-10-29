/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402c3e thunk_FUN_0044df90
 * Signature and identifiers may be inferred. Body: 00402c3e-00402c42
 * Decompiler message: 
 */

void thunk_FUN_0044df90(void)

{
  if (DAT_0063551c == 0) {
    if (DAT_0055a7e4 != (int *)0x0) {
      (**(code **)(*DAT_0055a7e4 + 0x20))(DAT_0055a7e4);
    }
    if (DAT_0055a7dc != (int *)0x0) {
      (**(code **)(*DAT_0055a7dc + 0x20))(DAT_0055a7dc);
    }
    if (DAT_0055a7e0 != (int *)0x0) {
      (**(code **)(*DAT_0055a7e0 + 0x20))(DAT_0055a7e0);
    }
  }
  else {
    if (DAT_0055a7e4 != (int *)0x0) {
      (**(code **)(*DAT_0055a7e4 + 0x1c))(DAT_0055a7e4);
    }
    if (DAT_0055a7dc != (int *)0x0) {
      (**(code **)(*DAT_0055a7dc + 0x1c))(DAT_0055a7dc);
    }
    if (DAT_0055a7e0 != (int *)0x0) {
      (**(code **)(*DAT_0055a7e0 + 0x1c))(DAT_0055a7e0);
      return;
    }
  }
  return;
}

