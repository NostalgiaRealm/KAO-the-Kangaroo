/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0044bbb0 reviewed_ilt_target_0044bbb0
 * Signature and identifiers may be inferred. Body: 0044bbb0-0044bc13
 * Decompiler message: 
 */

undefined4 reviewed_ilt_target_0044bbb0(void)

{
  int iVar1;
  
  iVar1 = DAT_00557d3c;
  DAT_00557d3c = thunk_FUN_004a4cb0();
  if (iVar1 != DAT_00557d3c) {
    thunk_FUN_004471e0(DAT_00522d70,0,DAT_00632c88,DAT_00628c74,0,0,DAT_00632c88,1);
    (*DAT_005ccd90)();
    thunk_FUN_00453dd0();
    (*DAT_005ccd94)();
    (*DAT_005ccd50)();
    if (DAT_0055a924 == '\0') {
      return 1;
    }
  }
  return 0;
}

