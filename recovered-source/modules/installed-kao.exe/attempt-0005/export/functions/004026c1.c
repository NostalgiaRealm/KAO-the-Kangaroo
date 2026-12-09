/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004026c1 thunk_FUN_0044cf90
 * Signature and identifiers may be inferred. Body: 004026c1-004026c5
 * Decompiler message: 
 */

void thunk_FUN_0044cf90(void)

{
  undefined4 uVar1;
  char *pcVar2;
  char acStack_10 [16];
  
  (*DAT_005ccd8c)(100,100,s_Version__1_18_6__Build__Oct_9_20_004d3374);
  (*DAT_005ccd8c)(100,0x78,s_Level__Index___2i_Name____s__004d334c,DAT_0055819c,&DAT_0055a888);
  uVar1 = __ftol();
  uVar1 = __ftol(uVar1);
  uVar1 = __ftol(uVar1);
  uVar1 = __ftol(uVar1);
  (*DAT_005ccd8c)(100,0x8c,s_Denis__Pos____10i___10i___10i__Y_004d3318,uVar1);
  uVar1 = __ftol();
  uVar1 = __ftol(uVar1);
  uVar1 = __ftol(uVar1);
  uVar1 = __ftol(uVar1);
  (*DAT_005ccd8c)(100,0xa0,s_Camera__Pos____10i___10i___10i__Y_004d32e4,uVar1);
  if (DAT_004d2d48 == 1) {
    pcVar2 = &DAT_004d167c;
  }
  else if (DAT_004d2d48 == 2) {
    pcVar2 = s_normal_004d32dc;
  }
  else if (DAT_004d2d48 == 4) {
    pcVar2 = &DAT_004d166c;
  }
  else {
    FUN_004b364e(acStack_10,&DAT_004d32d8,DAT_004d2d48);
    pcVar2 = acStack_10;
  }
  (*DAT_005ccd8c)(100,0xb4,s_Skill___s_004d32c8,pcVar2);
  return;
}

