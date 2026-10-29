/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004014ba thunk_FUN_00443340
 * Signature and identifiers may be inferred. Body: 004014ba-004014be
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00443340(void)

{
  undefined4 *puVar1;
  int iVar2;
  
  DAT_005581f0 = 0;
  if ((DAT_004d2d48 & 1) == 0) {
    if ((DAT_004d2d48 & 2) == 0) {
      if ((DAT_004d2d48 & 4) == 0) {
        iVar2 = (-(uint)((DAT_004d2d48 & 8) != 0) & 4) - 1;
      }
      else {
        iVar2 = 2;
      }
    }
    else {
      iVar2 = 1;
    }
  }
  else {
    iVar2 = 0;
  }
  if (DAT_0054c070 != 0) {
    FUN_004b4122(DAT_0054c070,s_EVENTSYS_____________________RES_004d2998);
    FUN_004b4122(DAT_0054c070,s_EVENTSYS__SKILL___i_004d297c,iVar2);
  }
  thunk_FUN_0042ebd0(s____________________RESET_________004d2944);
  thunk_FUN_00499190();
  if (0 < DAT_0054c060) {
    puVar1 = &DAT_005435b4;
    iVar2 = DAT_0054c060;
    do {
      *puVar1 = 0;
      puVar1 = puVar1 + 2;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  DAT_005495c8 = 0;
  _DAT_005431a8 = 0;
  DAT_005455b0 = 1;
  DAT_0054c064 = 0;
  DAT_005495c4 = 0;
  thunk_FUN_00448490();
  DAT_0055acf8 = DAT_0055ad08;
  DAT_0055ace4 = DAT_0055ae60;
  _DAT_0055b1cc = DAT_0055ad30;
  DAT_0055b1c8 = DAT_0055ad48;
  DAT_0055ad18 = DAT_0055b06c;
  DAT_0055ad1c = DAT_0055b070;
  DAT_004d0c7c = 1;
  thunk_FUN_00475b10();
  thunk_FUN_0049e9d0();
  thunk_FUN_004a85b0();
  thunk_FUN_00475bd0();
  thunk_FUN_0041be00();
  thunk_FUN_0043d1a0();
  thunk_FUN_0049ffa0(1);
  thunk_FUN_004a85d0();
  thunk_FUN_004a8710();
  thunk_FUN_004a8780();
  thunk_FUN_004a87c0();
  thunk_FUN_004a8810();
  thunk_FUN_0041b220();
  thunk_FUN_0040e5f0();
  DAT_004daad0 = 100;
  thunk_FUN_00460600();
  thunk_FUN_00428c20();
  thunk_FUN_004429a0(&DAT_005455b4,DAT_005495d4,&DAT_004d2940);
  thunk_FUN_00453f40(0);
  _DAT_005431ac = 0;
  return;
}

