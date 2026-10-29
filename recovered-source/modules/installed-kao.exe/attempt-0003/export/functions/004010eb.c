/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004010eb reviewed_ilt_target_0044bb40
 * Signature and identifiers may be inferred. Body: 004010eb-004010ef
 * Decompiler message: 
 */

undefined4 reviewed_ilt_target_0044bb40(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = DAT_00557d3c;
  DAT_00557d3c = thunk_FUN_004a4cb0();
  if (iVar1 != DAT_00557d3c) {
    reviewed_ilt_target_004539d0(param_1);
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

