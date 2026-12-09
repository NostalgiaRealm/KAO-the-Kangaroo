/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004016cc thunk_FUN_00436ea0
 * Signature and identifiers may be inferred. Body: 004016cc-004016d0
 * Decompiler message: 
 */

void __thiscall thunk_FUN_00436ea0(undefined4 param_1,undefined1 param_2)

{
  int iVar1;
  ushort *puVar2;
  byte *pbVar3;
  uint *puVar4;
  
  iVar1 = DAT_005261f4;
  if (DAT_005261f0 < DAT_005261f4 + 2U) {
    thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8,param_1);
    iVar1 = DAT_005261f4;
  }
  DAT_005261f4 = iVar1 + 2;
  puVar4 = (uint *)((uint)*(ushort *)(DAT_005261ec + iVar1) * 0x10 + DAT_00526214);
  switch(param_2) {
  case 0x70:
    if (DAT_005261f0 < iVar1 + 3U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    pbVar3 = (byte *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 1;
    _param_2 = (uint)*pbVar3;
    puVar4[3] = _param_2;
    return;
  case 0x71:
    if (DAT_005261f0 < iVar1 + 3U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    break;
  case 0x72:
    if (DAT_005261f0 < iVar1 + 4U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar2 = (ushort *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 2;
    _param_2 = (uint)*puVar2;
    puVar4[1] = _param_2;
    return;
  case 0x73:
    if (DAT_005261f0 < iVar1 + 3U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    pbVar3 = (byte *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 1;
    _param_2 = (uint)*pbVar3;
    *puVar4 = _param_2;
    return;
  default:
    thunk_FUN_0042ec60(s_Unknown_DW2_LGT_chunk__004d08a0);
    return;
  }
  pbVar3 = (byte *)(DAT_005261ec + DAT_005261f4);
  DAT_005261f4 = DAT_005261f4 + 1;
  _param_2 = (uint)*pbVar3;
  puVar4[2] = _param_2;
  return;
}

