/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402d1a thunk_FUN_0043bac0
 * Signature and identifiers may be inferred. Body: 00402d1a-00402d1e
 * Decompiler message: 
 */

uint thunk_FUN_0043bac0(int param_1,undefined4 param_2,int param_3,int param_4,undefined4 *param_5,
                       undefined4 *param_6,undefined4 *param_7)

{
  char *pcVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined4 *puVar6;
  uint uStack_4;
  
  uVar5 = 0;
  uStack_4 = 0;
  if (DAT_0053eb78 != 0) {
    pcVar1 = &DAT_0052b2f8;
    do {
      if (*pcVar1 != '\0') break;
      uVar5 = uVar5 + 1;
      pcVar1 = pcVar1 + 400;
    } while (uVar5 < DAT_0053eb78);
    uStack_4 = uVar5;
    if (199 < (int)uVar5) {
      thunk_FUN_0042ec60(s_chr_Add____Too_many_positions__004d0c04);
    }
  }
  if (uStack_4 == DAT_0053eb78) {
    DAT_0053eb78 = DAT_0053eb78 + 1;
  }
  iVar4 = uStack_4 * 400;
  puVar6 = (undefined4 *)(&DAT_0052b2f8 + iVar4);
  for (iVar3 = 100; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  (&DAT_0052b304)[uStack_4 * 100] = param_1;
  (&DAT_0052b37c)[uStack_4 * 100] = 0xffffffff;
  *(undefined4 *)(&DAT_0052b380 + iVar4) = param_2;
  (&DAT_0052b300)[uStack_4 * 100] = &DAT_00528cd8 + param_1 * 0xf4;
  uVar2 = thunk_FUN_0049a380(*(int *)(&DAT_00528cd8 + param_1 * 0xf4) << 4,0x5d,
                             s_C__Tate_Tatuator_denis_asrc_enem_004d0b5c);
  (&DAT_0052b368)[uStack_4 * 100] = uVar2;
  uVar2 = thunk_FUN_0049a380(*(int *)(&DAT_0052b300)[uStack_4 * 100] << 5,0x5e,
                             s_C__Tate_Tatuator_denis_asrc_enem_004d0b5c);
  (&DAT_0052b36c)[uStack_4 * 100] = uVar2;
  uVar2 = thunk_FUN_0049a380(*(int *)(&DAT_0052b300)[uStack_4 * 100] << 5,0x5f,
                             s_C__Tate_Tatuator_denis_asrc_enem_004d0b5c);
  (&DAT_0052b370)[uStack_4 * 100] = uVar2;
  (&DAT_0052b2f9)[iVar4] = 1;
  (&DAT_0052b47c)[uStack_4 * 100] = 1;
  *(undefined4 *)(&DAT_0052b374 + iVar4) = 0xffffffff;
  (&DAT_0052b2fb)[iVar4] = 0;
  (&DAT_0052b2fc)[uStack_4 * 100] = 0;
  (&DAT_0052b384)[uStack_4 * 100] = param_4;
  if (param_4 != -1) {
    puVar6 = &DAT_0052b3ac + uStack_4 * 100;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar6 = *param_5;
      param_5 = param_5 + 1;
      puVar6 = puVar6 + 1;
    }
    (&DAT_0052b394)[uStack_4 * 100] = *param_7;
    (&DAT_0052b398)[uStack_4 * 100] = param_7[1];
    (&DAT_0052b39c)[uStack_4 * 100] = param_7[2];
    (&DAT_0052b3a0)[uStack_4 * 100] = *param_6;
    (&DAT_0052b3a4)[uStack_4 * 100] = param_6[1];
    (&DAT_0052b3a8)[uStack_4 * 100] = param_6[2];
  }
  (&DAT_0052b390)[uStack_4 * 100] = 0xffffffff;
  (&DAT_0052b388)[uStack_4 * 100] = 0;
  (&DAT_0052b38c)[uStack_4 * 100] = 0;
  (&DAT_0052b414)[uStack_4 * 100] = (uint)(param_3 != 0);
  (&DAT_0052b41c)[uStack_4 * 100] = 0xffffff;
  (&DAT_0052b418)[uStack_4 * 100] = 0;
  if (param_3 == 0) {
    uVar2 = 0xffffffff;
  }
  else {
    uVar2 = thunk_FUN_00499e10();
  }
  (&DAT_0052b420)[uStack_4 * 100] = uVar2;
  (&DAT_0052b484)[uStack_4 * 100] = 0;
  thunk_FUN_0045abb0(&DAT_0052b424 + iVar4,&DAT_00528d98 + param_1 * 0xf4);
  thunk_FUN_0045b020(&DAT_0052b424 + iVar4,0x43800000,0x44960000);
  return uStack_4;
}

