/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004012f8 thunk_FUN_0049c8a0
 * Signature and identifiers may be inferred. Body: 004012f8-004012fc
 * Decompiler message: 
 */

void thunk_FUN_0049c8a0(void)

{
  int iVar1;
  
  if (DAT_005e3564 == 0) {
    iVar1 = (**(code **)(*DAT_005ccf90 + 0x48))(DAT_005ccf90);
    if (iVar1 != 0) {
      thunk_FUN_0042ec60(s_Cant_stop_sbuffer___004df1d8);
    }
    if (DAT_005e3564 == 0) {
      iVar1 = (**(code **)(*DAT_005ccf90 + 8))(DAT_005ccf90);
      if (iVar1 != 0) {
        thunk_FUN_0042ec60(s_Cant_Release_sbuffer___004df1bc);
      }
    }
    iVar1 = (**(code **)(*DAT_005e3560 + 8))(DAT_005e3560);
    if (iVar1 != 0) {
      thunk_FUN_0042ec60(s_Couldnt_release_DirectSound_obje_004df190);
    }
    DAT_005e3560 = (int *)0x0;
  }
  return;
}

