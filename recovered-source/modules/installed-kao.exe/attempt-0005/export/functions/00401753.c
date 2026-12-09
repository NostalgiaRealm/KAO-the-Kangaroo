/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401753 thunk_FUN_004287b0
 * Signature and identifiers may be inferred. Body: 00401753-00401757
 * Decompiler message: 
 */

void thunk_FUN_004287b0(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  uint uVar5;
  uint uStack_b2c;
  uint uStack_b28;
  undefined1 auStack_b24 [24];
  undefined1 auStack_b0c [1024];
  undefined1 auStack_70c [4];
  undefined1 auStack_708 [764];
  undefined1 auStack_40c [1024];
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c516b;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  FUN_004b364e(auStack_40c,s_world__s_CmaPaths_def_004cfb04,&DAT_0055a888);
  DAT_0052483c = 0;
  DAT_00524860 = 0;
  iVar2 = thunk_FUN_0049b240(auStack_40c);
  if (iVar2 != 0) {
    thunk_FUN_004a4870(auStack_40c,0,1);
    uStack_4 = 0;
    thunk_FUN_004a4b30(auStack_b0c,0x400);
    iVar2 = FUN_004b361a(auStack_b0c,s_Num___u_004cfaf8,&DAT_00524860);
    if (iVar2 != 1) {
      thunk_FUN_004a4a50(auStack_b24,s_Parse_error__004cfae8);
    }
    if (DAT_00524860 != 0) {
      DAT_0052483c = thunk_FUN_0049a380(DAT_00524860 * 0x84,0x385,
                                        s_C__Tate_Tatuator_denis_asrc_cma__004cfa64);
      uStack_b28 = 0;
      if (DAT_00524860 != 0) {
        iVar2 = 0;
        do {
          uVar5 = 0;
          iVar1 = DAT_0052483c + iVar2;
          thunk_FUN_004a4b30(auStack_b0c,0x400);
          iVar3 = FUN_004b361a(auStack_b0c,s_CmaName____s_004cfad8,iVar1);
          if (iVar3 != 1) {
            thunk_FUN_004a4a50(auStack_b24,s_Parse_error__004cfae8);
          }
          thunk_FUN_004a4b30(auStack_b0c,0x400);
          iVar3 = FUN_004b361a(auStack_b0c,s_NumKeys____u_004cfac8,&uStack_b2c);
          if (iVar3 != 1) {
            thunk_FUN_004a4a50(auStack_b24,s_Parse_error__004cfae8);
          }
          if (uStack_b2c < 2) {
            thunk_FUN_004a4a50(auStack_b24,s_Path__s__must_be_2_or_more_keys__004cfaa0,iVar1);
          }
          if (uStack_b2c != 0) {
            puVar4 = auStack_708;
            do {
              thunk_FUN_004a4b30(auStack_b0c,0x400);
              iVar3 = FUN_004b361a(auStack_b0c,s__f____f____f_004cfa90,puVar4 + -4,puVar4,puVar4 + 4
                                  );
              if (iVar3 != 3) {
                thunk_FUN_004a4a50(auStack_b24,s_Parse_error__004cfae8);
              }
              uVar5 = uVar5 + 1;
              puVar4 = puVar4 + 0xc;
            } while (uVar5 < uStack_b2c);
          }
          thunk_FUN_00450cc0(iVar1 + 0x40,auStack_70c,uStack_b2c,0,0,1);
          uStack_b28 = uStack_b28 + 1;
          iVar2 = iVar2 + 0x84;
        } while (uStack_b28 < DAT_00524860);
      }
    }
    uStack_4 = 0xffffffff;
    thunk_FUN_004a4a00();
  }
  ExceptionList = pvStack_c;
  return;
}

