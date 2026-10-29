/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401ee2 thunk_FUN_00429bf0
 * Signature and identifiers may be inferred. Body: 00401ee2-00401ee6
 * Decompiler message: 
 */

void thunk_FUN_00429bf0(int *param_1)

{
  int *piVar1;
  
  piVar1 = param_1;
  thunk_FUN_00418140(&DAT_0052486c,4);
  thunk_FUN_00418140(&DAT_005248fc,4);
  thunk_FUN_00418140(&DAT_00524834,4);
  thunk_FUN_00418140(&DAT_005248f8,4);
  thunk_FUN_00418140(0x5248de,2);
  thunk_FUN_00418140(&DAT_0052492c,2);
  thunk_FUN_00418140(&DAT_00524920,0xc);
  thunk_FUN_00418140(&DAT_0052491c,2);
  thunk_FUN_00418140(&DAT_00524910,0xc);
  thunk_FUN_00418140(&DAT_005248f4,2);
  thunk_FUN_00418140(&DAT_005248cc,4);
  thunk_FUN_00418140(&DAT_00524898,4);
  thunk_FUN_00418140(&DAT_0052489c,4);
  thunk_FUN_00418140(&DAT_00524864,4);
  thunk_FUN_00418140(&DAT_00524830,4);
  thunk_FUN_00418140(&DAT_005248e0,2);
  thunk_FUN_00418140(&DAT_00524938,4);
  thunk_FUN_00418140(&DAT_0052493c,4);
  if (*piVar1 == 1) {
    DAT_00524808 = 0;
    thunk_FUN_00418140(&param_1,4);
    if ((int)param_1 < 0) {
      DAT_00524838 = 0;
    }
    else {
      DAT_00524838 = DAT_0052483c + (int)param_1 * 0x84;
    }
  }
  else {
    if (DAT_00524838 == 0) {
      param_1 = (int *)0xffffffff;
    }
    else {
      param_1 = (int *)((DAT_00524838 - DAT_0052483c) / 0x84);
    }
    thunk_FUN_00418140(&param_1,4);
  }
  thunk_FUN_00418140(&DAT_00524850,0xc);
  thunk_FUN_00418140(&DAT_00524894,4);
  thunk_FUN_00418140(&DAT_005248a0,0xc);
  thunk_FUN_00418140(&DAT_0052490c,4);
  return;
}

