/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402dd8 thunk_FUN_00437120
 * Signature and identifiers may be inferred. Body: 00402dd8-00402ddc
 * Decompiler message: 
 */

void thunk_FUN_00437120(undefined1 param_1)

{
  undefined2 uVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined2 *puVar6;
  ushort *puVar7;
  undefined4 *puVar8;
  uint uStack_b8;
  uint uStack_b4;
  undefined4 auStack_b0 [4];
  undefined4 uStack_a0;
  undefined4 auStack_98 [4];
  undefined4 uStack_88;
  undefined1 auStack_84 [4];
  undefined1 auStack_80 [64];
  undefined4 auStack_40 [16];
  
  switch(param_1) {
  case 0x80:
    thunk_FUN_004379e0(&uStack_b4,2);
    if (DAT_005261f0 < DAT_005261f4 + 0x54U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar5 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 0x54;
    puVar8 = auStack_98;
    for (iVar4 = 0x15; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar8 = *puVar5;
      puVar5 = puVar5 + 1;
      puVar8 = puVar8 + 1;
    }
    uVar1 = thunk_FUN_0049ff10(auStack_84);
    uVar2 = thunk_FUN_0049e620(uVar1,auStack_98,auStack_98[3],uStack_88,0,0);
    (&DAT_00525cf8)[uStack_b4 & 0xffff] = uVar2;
    return;
  case 0x81:
    thunk_FUN_004379e0(&uStack_b4,2);
    if (DAT_005261f0 < DAT_005261f4 + 0x40U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar5 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 0x40;
    puVar8 = auStack_40;
    for (iVar4 = 0x10; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar8 = *puVar5;
      puVar5 = puVar5 + 1;
      puVar8 = puVar8 + 1;
    }
    uVar1 = thunk_FUN_0049ff10(auStack_40);
    uVar2 = thunk_FUN_0049e620(uVar1,0,0,0,0,0);
    (&DAT_00525cf8)[uStack_b4 & 0xffff] = uVar2;
    return;
  case 0x82:
    thunk_FUN_004379e0(&uStack_b4,2);
    if (DAT_005261f0 < DAT_005261f4 + 0x58U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar5 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 0x58;
    puVar8 = auStack_98;
    for (iVar4 = 0x16; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar8 = *puVar5;
      puVar5 = puVar5 + 1;
      puVar8 = puVar8 + 1;
    }
    uVar1 = thunk_FUN_0049ff10(auStack_80);
    uVar2 = thunk_FUN_0049e790(uVar1,auStack_98,auStack_98 + 3,0,0);
    (&DAT_00525cf8)[uStack_b4 & 0xffff] = uVar2;
    return;
  case 0x83:
    thunk_FUN_004379e0(&uStack_b8,2);
    if (DAT_005261f0 < DAT_005261f4 + 1U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar3 = (undefined1 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 1;
    uStack_b4 = CONCAT31(uStack_b4._1_3_,*puVar3);
    thunk_FUN_0049eb70((&DAT_00525cf8)[uStack_b8 & 0xffff],*puVar3,0);
    return;
  case 0x84:
    iVar4 = DAT_005261f4;
    if (DAT_005261f0 < DAT_005261f4 + 2U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
      iVar4 = DAT_005261f4;
    }
    DAT_005261f4 = iVar4 + 2;
    uStack_b4 = CONCAT22(uStack_b4._2_2_,*(undefined2 *)(DAT_005261ec + iVar4));
    if (DAT_005261f0 < iVar4 + 3U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar3 = (undefined1 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 1;
    uStack_b8 = CONCAT31(uStack_b8._1_3_,*puVar3);
    thunk_FUN_0049ebf0((&DAT_00525cf8)[uStack_b4 & 0xffff],*puVar3,0);
    return;
  case 0x85:
    iVar4 = DAT_005261f4;
    if (DAT_005261f0 < DAT_005261f4 + 2U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
      iVar4 = DAT_005261f4;
    }
    DAT_005261f4 = iVar4 + 2;
    uStack_b8 = CONCAT22(uStack_b8._2_2_,*(undefined2 *)(DAT_005261ec + iVar4));
    if (DAT_005261f0 < iVar4 + 0x16U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar5 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 0x14;
    puVar8 = auStack_b0;
    for (iVar4 = 5; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar8 = *puVar5;
      puVar5 = puVar5 + 1;
      puVar8 = puVar8 + 1;
    }
    thunk_FUN_0049ea50((&DAT_00525cf8)[uStack_b8 & 0xffff],auStack_b0,auStack_b0[3],uStack_a0,0);
    return;
  case 0x86:
    if (DAT_005261f0 < DAT_005261f4 + 2U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar7 = (ushort *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 2;
    uStack_b8 = CONCAT22(uStack_b8._2_2_,*puVar7);
    thunk_FUN_0049eae0((&DAT_00525cf8)[*puVar7],auStack_b0,auStack_b0 + 3,0);
    return;
  case 0x87:
    iVar4 = DAT_005261f4;
    if (DAT_005261f0 < DAT_005261f4 + 2U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
      iVar4 = DAT_005261f4;
    }
    DAT_005261f4 = iVar4 + 2;
    uStack_b8 = CONCAT22(uStack_b8._2_2_,*(undefined2 *)(DAT_005261ec + iVar4));
    if (DAT_005261f0 < iVar4 + 6U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar5 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 4;
    thunk_FUN_0049f7f0((&DAT_00525cf8)[uStack_b8 & 0xffff],*puVar5,0);
    return;
  case 0x88:
    iVar4 = DAT_005261f4;
    if (DAT_005261f0 < DAT_005261f4 + 2U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
      iVar4 = DAT_005261f4;
    }
    DAT_005261f4 = iVar4 + 2;
    uStack_b8 = CONCAT22(uStack_b8._2_2_,*(undefined2 *)(DAT_005261ec + iVar4));
    if (DAT_005261f0 < iVar4 + 6U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar5 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 4;
    thunk_FUN_0049f750((&DAT_00525cf8)[uStack_b8 & 0xffff],*puVar5,0);
    return;
  case 0x89:
    iVar4 = DAT_005261f4;
    if (DAT_005261f0 < DAT_005261f4 + 2U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
      iVar4 = DAT_005261f4;
    }
    DAT_005261f4 = iVar4 + 2;
    uStack_b8 = CONCAT22(uStack_b8._2_2_,*(undefined2 *)(DAT_005261ec + iVar4));
    if (DAT_005261f0 < iVar4 + 6U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar5 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 4;
    thunk_FUN_0049f7a0((&DAT_00525cf8)[uStack_b8 & 0xffff],*puVar5,0);
    return;
  case 0x8a:
    if (DAT_005261f0 < DAT_005261f4 + 2U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar7 = (ushort *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 2;
    uStack_b8 = CONCAT22(uStack_b8._2_2_,*puVar7);
    thunk_FUN_0049e950((&DAT_00525cf8)[*puVar7],0);
    return;
  case 0x8b:
    break;
  default:
    thunk_FUN_0042ec60(s_Decode_sound_chunk__Unknow_comma_004d08bc);
    return;
  }
  iVar4 = DAT_005261f4;
  if (DAT_005261f0 < DAT_005261f4 + 2U) {
    thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    iVar4 = DAT_005261f4;
  }
  DAT_005261f4 = iVar4 + 2;
  uVar1 = *(undefined2 *)(DAT_005261ec + iVar4);
  if (DAT_005261f0 < iVar4 + 4U) {
    uStack_b8._0_2_ = uVar1;
    thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
  }
  puVar6 = (undefined2 *)(DAT_005261ec + DAT_005261f4);
  DAT_005261f4 = DAT_005261f4 + 2;
  uStack_b8 = CONCAT22(uStack_b8._2_2_,*puVar6);
  thunk_FUN_0049ff80(*puVar6,uVar1);
  return;
}

