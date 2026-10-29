/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401b59 thunk_FUN_00435ff0
 * Signature and identifiers may be inferred. Body: 00401b59-00401b5d
 * Decompiler message: 
 */

void thunk_FUN_00435ff0(undefined1 param_1)

{
  char cVar1;
  ushort uVar2;
  undefined4 uVar3;
  int iVar4;
  byte *pbVar5;
  ushort *puVar6;
  char *pcVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 auStack_124 [22];
  undefined4 uStack_cc;
  int iStack_c8;
  undefined4 *puStack_c4;
  uint uStack_c0;
  char *pcStack_bc;
  uint uStack_a8;
  undefined4 auStack_a4 [4];
  undefined4 uStack_94;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 auStack_68 [4];
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  
  switch(param_1) {
  case 0x40:
    if (DAT_005261f0 < DAT_005261f4 + 1U) {
      pcStack_bc = s_dw2__read_out_of_buffer__004d07d8;
      uStack_c0 = 0x436032;
      thunk_FUN_0042ec60();
    }
    cVar1 = *(char *)(DAT_005261ec + DAT_005261f4);
    iVar4 = DAT_005261f4 + 1;
    if (DAT_005261f0 < DAT_005261f4 + 3U) {
      pcStack_bc = s_dw2__read_out_of_buffer__004d07d8;
      uStack_c0 = 0x436064;
      DAT_005261f4 = DAT_005261f4 + 1;
      thunk_FUN_0042ec60();
      iVar4 = DAT_005261f4;
    }
    DAT_005261f4 = iVar4 + 2;
    uVar2 = *(ushort *)(DAT_005261ec + iVar4);
    if (DAT_005261f0 < iVar4 + 0x3eU) {
      pcStack_bc = s_dw2__read_out_of_buffer__004d07d8;
      uStack_c0 = 0x4360a5;
      thunk_FUN_0042ec60();
    }
    pcStack_bc = (char *)0x0;
    puVar8 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 0x3c;
    puVar9 = auStack_a4;
    for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar9 = *puVar8;
      puVar8 = puVar8 + 1;
      puVar9 = puVar9 + 1;
    }
    auStack_68[3] = auStack_a4[3];
    uStack_50 = uStack_8c;
    uStack_58 = uStack_94;
    uStack_54 = uStack_90;
    auStack_68[0] = auStack_a4[0];
    uStack_4c = uStack_88;
    uStack_48 = uStack_84;
    uStack_34 = uStack_80;
    auStack_68[1] = auStack_a4[1];
    auStack_68[2] = auStack_a4[2];
    uStack_28 = uStack_74;
    puStack_c4 = auStack_68;
    uStack_30 = uStack_7c;
    uStack_2c = uStack_78;
    uStack_c0 = 0;
    uStack_24 = uStack_70;
    uStack_20 = uStack_6c;
    uStack_cc = 0x436162;
    iStack_c8 = (int)cVar1;
    uVar3 = thunk_FUN_004764e0();
    (&DAT_00525064)[uVar2] = uVar3;
    return;
  case 0x41:
    iVar4 = DAT_005261f4;
    if (DAT_005261f0 < DAT_005261f4 + 2U) {
      pcStack_bc = s_dw2__read_out_of_buffer__004d07d8;
      uStack_c0 = 0x436193;
      thunk_FUN_0042ec60();
      iVar4 = DAT_005261f4;
    }
    DAT_005261f4 = iVar4 + 2;
    uVar2 = *(ushort *)(DAT_005261ec + iVar4);
    if (DAT_005261f0 < iVar4 + 0x3eU) {
      pcStack_bc = s_dw2__read_out_of_buffer__004d07d8;
      uStack_c0 = 0x4361d4;
      thunk_FUN_0042ec60();
    }
    pcStack_bc = (char *)0x0;
    puVar8 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 0x3c;
    puVar9 = auStack_a4;
    for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar9 = *puVar8;
      puVar8 = puVar8 + 1;
      puVar9 = puVar9 + 1;
    }
    auStack_68[3] = auStack_a4[3];
    uStack_58 = uStack_94;
    uStack_54 = uStack_90;
    uStack_50 = uStack_8c;
    uStack_4c = uStack_88;
    uStack_48 = uStack_84;
    auStack_68[0] = auStack_a4[0];
    auStack_68[1] = auStack_a4[1];
    auStack_68[2] = auStack_a4[2];
    uStack_34 = uStack_80;
    uStack_30 = uStack_7c;
    uStack_2c = uStack_78;
    uStack_28 = uStack_74;
    uVar3 = (&DAT_00525064)[uVar2];
    uStack_24 = uStack_70;
    uStack_20 = uStack_6c;
    puVar8 = auStack_68;
    puVar9 = auStack_124;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar9 = *puVar8;
      puVar8 = puVar8 + 1;
      puVar9 = puVar9 + 1;
    }
    thunk_FUN_00477190(uVar3);
    return;
  case 0x42:
    iVar4 = DAT_005261f4;
    if (DAT_005261f0 < DAT_005261f4 + 2U) {
      pcStack_bc = s_dw2__read_out_of_buffer__004d07d8;
      uStack_c0 = 0x4362ce;
      thunk_FUN_0042ec60();
      iVar4 = DAT_005261f4;
    }
    DAT_005261f4 = iVar4 + 2;
    uVar2 = *(ushort *)(DAT_005261ec + iVar4);
    if (DAT_005261f0 < iVar4 + 3U) {
      pcStack_bc = s_dw2__read_out_of_buffer__004d07d8;
      uStack_c0 = 0x43630f;
      thunk_FUN_0042ec60();
    }
    pcStack_bc = (char *)0x0;
    pbVar5 = (byte *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 1;
    puStack_c4 = (undefined4 *)(&DAT_00525064)[uVar2];
    uStack_c0 = (uint)*pbVar5;
    iStack_c8 = 0x436344;
    thunk_FUN_00479300();
    return;
  case 0x43:
    if (DAT_005261f0 < DAT_005261f4 + 2U) {
      pcStack_bc = s_dw2__read_out_of_buffer__004d07d8;
      uStack_c0 = 0x43636e;
      thunk_FUN_0042ec60();
    }
    puVar6 = (ushort *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 2;
    uStack_a8 = (uint)*puVar6;
    *(undefined4 *)(DAT_00526218 + uStack_a8 * 4) = 1;
    return;
  case 0x44:
    iVar4 = DAT_005261f4;
    if (DAT_005261f0 < DAT_005261f4 + 2U) {
      pcStack_bc = s_dw2__read_out_of_buffer__004d07d8;
      uStack_c0 = 0x4363cb;
      thunk_FUN_0042ec60();
      iVar4 = DAT_005261f4;
    }
    DAT_005261f4 = iVar4 + 2;
    uVar2 = *(ushort *)(DAT_005261ec + iVar4);
    if (DAT_005261f0 < iVar4 + 3U) {
      pcStack_bc = s_dw2__read_out_of_buffer__004d07d8;
      uStack_c0 = 0x43640d;
      thunk_FUN_0042ec60();
    }
    pcVar7 = (char *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 1;
    *(uint *)(DAT_00526218 + (uint)uVar2 * 4) = (-(uint)(*pcVar7 != '\0') & 0xfffffffe) + 2;
    return;
  default:
    pcStack_bc = s_Unknown_DW2_PRT_chunk__004d084c;
    uStack_c0 = 0x43644e;
    thunk_FUN_0042ec60();
    return;
  }
}

