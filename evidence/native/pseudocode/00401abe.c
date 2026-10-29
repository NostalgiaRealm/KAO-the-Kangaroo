// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401abe

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00434c90(undefined1 param_1)

{
  undefined1 *puVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined1 *puVar5;
  uint *puVar6;
  ushort *puVar7;
  undefined2 *puVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  int iVar11;
  float fVar12;
  undefined4 uVar13;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  iVar3 = DAT_005261f4;
  if (DAT_005261f0 < DAT_005261f4 + 1U) {
    thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    iVar3 = DAT_005261f4;
  }
  DAT_005261f4 = iVar3 + 1;
  puVar1 = (undefined1 *)(DAT_0052620c + (uint)*(byte *)(DAT_005261ec + iVar3) * 0x7c);
  iVar11 = (uint)*(byte *)(DAT_005261ec + iVar3) * 400;
  switch(param_1) {
  case 0:
    if (DAT_005261f0 < iVar3 + 5U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar9 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 4;
    *(undefined4 *)(puVar1 + 100) = *puVar9;
    return;
  case 1:
    if (DAT_005261f0 < iVar3 + 2U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar5 = (undefined1 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 1;
    puVar1[0x67] = *puVar5;
    return;
  case 2:
    if (DAT_005261f0 < iVar3 + 9U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar6 = (uint *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 8;
    uVar4 = *puVar6;
    uVar2 = puVar6[1];
    *(uint *)(puVar1 + 0x54) = uVar4 & 0xff;
    *(uint *)(puVar1 + 0x50) = uVar2 & 0xffff;
    *(uint *)(puVar1 + 0x4c) = uVar4 >> 0x10;
    *(uint *)(puVar1 + 0x58) = uVar4 >> 8 & 0xff;
    *(uint *)(puVar1 + 0x5c) = uVar2 >> 0x10 & 0xff;
    *(uint *)(puVar1 + 0x60) = uVar2 >> 0x18;
    return;
  case 3:
    if (DAT_005261f0 < iVar3 + 2U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar5 = (undefined1 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 1;
    puVar1[1] = *puVar5;
    return;
  case 4:
    if (DAT_005261f0 < iVar3 + 2U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar5 = (undefined1 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 1;
    *puVar1 = *puVar5;
    return;
  case 5:
    if (DAT_005261f0 < iVar3 + 0x11U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar9 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    *(undefined4 *)(puVar1 + 0x38) = *puVar9;
    *(undefined4 *)(puVar1 + 0x3c) = puVar9[1];
    *(undefined4 *)(puVar1 + 0x40) = puVar9[2];
    *(undefined4 *)(puVar1 + 0x44) = puVar9[3];
    DAT_005261f4 = DAT_005261f4 + 0x10;
    return;
  case 6:
    if (DAT_005261f0 < iVar3 + 7U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar9 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    *(undefined4 *)(puVar1 + 8) = *puVar9;
    *(undefined2 *)(puVar1 + 0xc) = *(undefined2 *)(puVar9 + 1);
    DAT_005261f4 = DAT_005261f4 + 6;
    return;
  case 7:
    if (DAT_005261f0 < iVar3 + 3U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar8 = (undefined2 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 2;
    *(undefined2 *)(puVar1 + 10) = *puVar8;
    return;
  case 8:
    if (DAT_005261f0 < iVar3 + 5U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar9 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    puVar10 = (undefined4 *)(puVar1 + 0x48);
    break;
  case 9:
    if (DAT_005261f0 < iVar3 + 5U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar6 = (uint *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 4;
    uVar4 = *puVar6;
    *(uint *)(puVar1 + 0x68) = uVar4;
    uVar13 = *(undefined4 *)(&DAT_0052b380 + iVar11);
    fVar12 = (float)(uVar4 & 0xffff) * (float)_DAT_004c74c0;
    goto LAB_00435010;
  case 10:
    if (DAT_005261f0 < iVar3 + 3U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar7 = (ushort *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 2;
    _param_1 = (uint)*puVar7;
    uVar4 = *(uint *)(puVar1 + 0x68) & 0xffff0000 | _param_1;
    *(uint *)(puVar1 + 0x68) = uVar4;
    uVar13 = *(undefined4 *)(&DAT_0052b380 + iVar11);
    fVar12 = (float)_param_1 * (float)_DAT_004c74c0;
LAB_00435010:
    thunk_FUN_0040c620(&uStack_c,(int)uVar4 >> 0x10,fVar12,uVar13);
    *(undefined4 *)(puVar1 + 0x38) = uStack_c;
    *(undefined4 *)(puVar1 + 0x3c) = uStack_8;
    *(undefined4 *)(puVar1 + 0x40) = uStack_4;
    return;
  case 0xb:
    *(undefined4 *)(puVar1 + 0x6c) = 0;
    return;
  case 0xc:
    *(undefined4 *)(puVar1 + 0x6c) = 1;
    return;
  case 0xd:
    if (DAT_005261f0 < iVar3 + 4U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar8 = (undefined2 *)(DAT_005261ec + DAT_005261f4);
    *(undefined2 *)(puVar1 + 0x70) = *puVar8;
    puVar1[0x72] = *(undefined1 *)(puVar8 + 1);
    DAT_005261f4 = DAT_005261f4 + 3;
    return;
  case 0xe:
    if (DAT_005261f0 < iVar3 + 5U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar9 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    puVar10 = (undefined4 *)(puVar1 + 0x74);
    break;
  case 0xf:
    if (DAT_005261f0 < iVar3 + 2U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar1[0x78] = *(undefined1 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 1;
    return;
  default:
    thunk_FUN_0042ec60(s_Unknown_DW2_ENM_chunk__004d07bc);
    return;
  }
  *puVar10 = *puVar9;
  DAT_005261f4 = DAT_005261f4 + 4;
  return;
}


