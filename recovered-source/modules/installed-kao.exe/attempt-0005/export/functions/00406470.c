/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00406470 reviewed_ilt_target_00406470
 * Signature and identifiers may be inferred. Body: 00406470-004064dc
 * Decompiler message: 
 */

void reviewed_ilt_target_00406470(void)

{
  bool bVar1;
  
  if (((DAT_00578d50 == 0) || (DAT_00578d58 == 0)) || (DAT_00578d54 == 0)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  DAT_00578d50 = (uint)!bVar1;
  if (DAT_00578d50 != 0) {
    if (DAT_0056600c < 2) {
      DAT_0056600c = 1;
    }
    if (DAT_004daad8 < 2) {
      DAT_004daad8 = 1;
    }
    if (DAT_00566b74 < 2) {
      DAT_00566b74 = 1;
    }
  }
  DAT_00578d54 = DAT_00578d50;
  DAT_00578d58 = DAT_00578d50;
  return;
}

