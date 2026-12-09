/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004287b0 FUN_004287b0
 * Signature and identifiers may be inferred. Body: 004287b0-00428a11
 * Decompiler message: 
 */

void FUN_004287b0(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  uint uVar5;
  uint local_b2c;
  uint local_b28;
  undefined1 local_b24 [24];
  undefined1 local_b0c [1024];
  undefined1 local_70c [4];
  undefined1 local_708 [764];
  undefined1 local_40c [1024];
  void *local_c;
  code *pcStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c516b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  FUN_004b364e(local_40c,s_world__s_CmaPaths_def_004cfb04,&DAT_0055a888);
  DAT_0052483c = 0;
  DAT_00524860 = 0;
  iVar2 = thunk_FUN_0049b240(local_40c);
  if (iVar2 != 0) {
    thunk_FUN_004a4870(local_40c,0,1);
    local_4 = 0;
    thunk_FUN_004a4b30(local_b0c,0x400);
    iVar2 = FUN_004b361a(local_b0c,s_Num___u_004cfaf8,&DAT_00524860);
    if (iVar2 != 1) {
      thunk_FUN_004a4a50(local_b24,s_Parse_error__004cfae8);
    }
    if (DAT_00524860 != 0) {
      DAT_0052483c = thunk_FUN_0049a380(DAT_00524860 * 0x84,0x385,
                                        s_C__Tate_Tatuator_denis_asrc_cma__004cfa64);
      local_b28 = 0;
      if (DAT_00524860 != 0) {
        iVar2 = 0;
        do {
          uVar5 = 0;
          iVar1 = DAT_0052483c + iVar2;
          thunk_FUN_004a4b30(local_b0c,0x400);
          iVar3 = FUN_004b361a(local_b0c,s_CmaName____s_004cfad8,iVar1);
          if (iVar3 != 1) {
            thunk_FUN_004a4a50(local_b24,s_Parse_error__004cfae8);
          }
          thunk_FUN_004a4b30(local_b0c,0x400);
          iVar3 = FUN_004b361a(local_b0c,s_NumKeys____u_004cfac8,&local_b2c);
          if (iVar3 != 1) {
            thunk_FUN_004a4a50(local_b24,s_Parse_error__004cfae8);
          }
          if (local_b2c < 2) {
            thunk_FUN_004a4a50(local_b24,s_Path__s__must_be_2_or_more_keys__004cfaa0,iVar1);
          }
          if (local_b2c != 0) {
            puVar4 = local_708;
            do {
              thunk_FUN_004a4b30(local_b0c,0x400);
              iVar3 = FUN_004b361a(local_b0c,s__f____f____f_004cfa90,puVar4 + -4,puVar4,puVar4 + 4);
              if (iVar3 != 3) {
                thunk_FUN_004a4a50(local_b24,s_Parse_error__004cfae8);
              }
              uVar5 = uVar5 + 1;
              puVar4 = puVar4 + 0xc;
            } while (uVar5 < local_b2c);
          }
          thunk_FUN_00450cc0(iVar1 + 0x40,local_70c,local_b2c,0,0,1);
          local_b28 = local_b28 + 1;
          iVar2 = iVar2 + 0x84;
        } while (local_b28 < DAT_00524860);
      }
    }
    local_4 = 0xffffffff;
    thunk_FUN_004a4a00();
  }
  ExceptionList = local_c;
  return;
}

