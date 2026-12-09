/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004432b0 reviewed_ilt_target_004432b0
 * Signature and identifiers may be inferred. Body: 004432b0-00443319
 * Decompiler message: 
 */

void reviewed_ilt_target_004432b0(void)

{
  int iVar1;
  
  if ((DAT_004d2d48 & 1) == 0) {
    if ((DAT_004d2d48 & 2) == 0) {
      if ((DAT_004d2d48 & 4) == 0) {
        iVar1 = (-(uint)((DAT_004d2d48 & 8) != 0) & 4) - 1;
      }
      else {
        iVar1 = 2;
      }
    }
    else {
      iVar1 = 1;
    }
  }
  else {
    iVar1 = 0;
  }
  if (DAT_0054c070 != 0) {
    FUN_004b4122(DAT_0054c070,s_EVENTSYS_____________________RES_004d2998);
    FUN_004b4122(DAT_0054c070,s_EVENTSYS__SKILL___i_004d297c,iVar1);
  }
  thunk_FUN_0042ebd0(s____________________RESET_________004d2944);
  return;
}

