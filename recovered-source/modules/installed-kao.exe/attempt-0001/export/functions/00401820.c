/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401820 thunk_FUN_00436760
 * Signature and identifiers may be inferred. Body: 00401820-00401824
 * Decompiler message: 
 */

void thunk_FUN_00436760(undefined1 param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint *puVar4;
  byte *pbVar5;
  undefined2 *puVar6;
  ushort *puVar7;
  uint *puVar8;
  
  iVar2 = DAT_005261f4;
  if (DAT_005261f0 < DAT_005261f4 + 2U) {
    thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    iVar2 = DAT_005261f4;
  }
  DAT_005261f4 = iVar2 + 2;
  puVar8 = (uint *)((uint)*(ushort *)(DAT_005261ec + iVar2) * 0x50 + DAT_00526210);
  puVar4 = (uint *)((uint)*(ushort *)(DAT_005261ec + iVar2) * 0x200 + DAT_00635794);
  switch(param_1) {
  case 0x60:
    if (DAT_005261f0 < iVar2 + 3U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    pbVar5 = (byte *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 1;
    _param_1 = (uint)*pbVar5;
    puVar8[5] = _param_1;
    return;
  case 0x61:
    if (DAT_005261f0 < iVar2 + 3U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    pbVar5 = (byte *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 1;
    _param_1 = (uint)*pbVar5;
    puVar8[3] = _param_1;
    return;
  case 0x62:
    if (DAT_005261f0 < iVar2 + 4U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar7 = (ushort *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 2;
    _param_1 = (uint)*puVar7;
    puVar8[2] = _param_1;
    return;
  case 99:
    if (DAT_005261f0 < iVar2 + 3U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    pbVar5 = (byte *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 1;
    _param_1 = (uint)*pbVar5;
    *puVar8 = _param_1;
    return;
  case 100:
    if (DAT_005261f0 < iVar2 + 0xeU) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar4 = (uint *)(DAT_005261ec + DAT_005261f4);
    puVar8 = puVar8 + 6;
    break;
  case 0x65:
    if (DAT_005261f0 < iVar2 + 10U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar4 = (uint *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 8;
    uVar3 = *puVar4;
    uVar1 = puVar4[1];
    puVar8[0xe] = uVar3 & 0xff;
    puVar8[0x11] = uVar1 & 0xffff;
    puVar8[0xf] = uVar3 >> 0x10;
    puVar8[0x10] = uVar3 >> 8 & 0xff;
    puVar8[0x13] = uVar1 >> 0x10 & 0xff;
    puVar8[0x12] = uVar1 >> 0x18;
    return;
  default:
    thunk_FUN_0042ec60(s_Unknown_DW2_OBJ_chunk__004d0884);
    return;
  case 0x67:
    if (DAT_005261f0 < iVar2 + 0xeU) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar4 = (uint *)(DAT_005261ec + DAT_005261f4);
    puVar8 = puVar8 + 9;
    break;
  case 0x68:
    if (DAT_005261f0 < iVar2 + 4U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar6 = (undefined2 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 2;
    *(undefined2 *)((int)puVar8 + 0x36) = *puVar6;
    if (DAT_005261f0 < DAT_005261f4 + 6U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar4 = (uint *)(DAT_005261ec + DAT_005261f4);
    puVar8[0xc] = *puVar4;
    *(short *)(puVar8 + 0xd) = (short)puVar4[1];
    DAT_005261f4 = DAT_005261f4 + 6;
    return;
  case 0x69:
    if (DAT_005261f0 < iVar2 + 4U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar7 = (ushort *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 2;
    puVar8[1] = (uint)*puVar7;
    if (DAT_005261f0 < DAT_005261f4 + 4U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar4[0x1c] = *(uint *)(DAT_005261ec + DAT_005261f4);
    iVar2 = DAT_005261f4 + 4;
    uVar3 = DAT_005261f4 + 8;
    DAT_005261f4 = iVar2;
    if (DAT_005261f0 < uVar3) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar4[0x1d] = *(uint *)(DAT_005261ec + DAT_005261f4);
    iVar2 = DAT_005261f4 + 4;
    uVar3 = DAT_005261f4 + 8;
    DAT_005261f4 = iVar2;
    if (DAT_005261f0 < uVar3) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar4[0x1e] = *(uint *)(DAT_005261ec + DAT_005261f4);
    iVar2 = DAT_005261f4 + 4;
    uVar3 = DAT_005261f4 + 8;
    DAT_005261f4 = iVar2;
    if (DAT_005261f0 < uVar3) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar4[0x1f] = *(uint *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 4;
    *puVar4 = *puVar4 | 1;
    thunk_FUN_004ab350(puVar4);
    return;
  case 0x6a:
    puVar8[1] = 0xffffffff;
    return;
  }
  *puVar8 = *puVar4;
  puVar8[1] = puVar4[1];
  puVar8[2] = puVar4[2];
  DAT_005261f4 = DAT_005261f4 + 0xc;
  return;
}

