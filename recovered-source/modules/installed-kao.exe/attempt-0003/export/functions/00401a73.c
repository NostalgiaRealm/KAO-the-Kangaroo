/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401a73 thunk_FUN_004353d0
 * Signature and identifiers may be inferred. Body: 00401a73-00401a77
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004353d0(undefined1 param_1)

{
  short sVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  float *pfVar6;
  undefined4 *puVar7;
  undefined1 *puVar8;
  byte *pbVar9;
  short sStack_a;
  
  switch(param_1) {
  case 0x10:
    if (DAT_005261f0 < DAT_005261f4 + 1U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar8 = (undefined1 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 1;
    DAT_00566058 = *puVar8;
    return;
  case 0x11:
    if (DAT_005261f0 < DAT_005261f4 + 8U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    uVar2 = *(uint *)(DAT_005261ec + DAT_005261f4);
    uVar3 = ((uint *)(DAT_005261ec + DAT_005261f4))[1];
    DAT_005261f4 = DAT_005261f4 + 8;
    DAT_00566044 = uVar2 & 0xff;
    DAT_00566048 = uVar3 & 0xffff;
    DAT_00566040 = uVar2 >> 0x10;
    DAT_0056604c = uVar2 >> 8 & 0xff;
    DAT_00566054 = uVar3 >> 0x18;
    DAT_00566050 = uVar3 >> 0x10 & 0xff;
    return;
  case 0x12:
    if (DAT_005261f0 < DAT_005261f4 + 0xcU) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    pfVar6 = (float *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 0xc;
    DAT_00578d24 = *pfVar6;
    DAT_00578d28 = pfVar6[1];
    DAT_00578d2c = pfVar6[2];
    if (DAT_00557d3c != 0) {
      _DAT_00525c80 = (DAT_00578d24 - DAT_0056602c) * 0.25;
      _DAT_00525c84 = (DAT_00578d28 - DAT_00566030) * 0.25;
      _DAT_00525c88 = (DAT_00578d2c - DAT_00566034) * 0.25;
      return;
    }
    break;
  case 0x13:
    if (DAT_005261f0 < DAT_005261f4 + 6U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    uVar4 = *(undefined4 *)(DAT_005261ec + DAT_005261f4);
    sStack_a = (short)((uint)uVar4 >> 0x10);
    sVar1 = *(short *)((undefined4 *)(DAT_005261ec + DAT_005261f4) + 1);
    DAT_005261f4 = DAT_005261f4 + 6;
    if (DAT_00557d3c == 0) {
      DAT_00566038 = uVar4;
      _DAT_00525cf0 = 0;
      DAT_0056603c = CONCAT22(DAT_0056603c._2_2_,sVar1);
      DAT_00525cf4 = 0;
      return;
    }
    iVar5 = (int)(short)((short)uVar4 - (short)DAT_00566038);
    _DAT_00525cf0 =
         CONCAT22((short)((int)((int)(short)(sStack_a - DAT_00566038._2_2_) +
                               ((int)(short)(sStack_a - DAT_00566038._2_2_) >> 0x1f & 3U)) >> 2),
                  (short)((int)(iVar5 + (iVar5 >> 0x1f & 3U)) >> 2));
    iVar5 = (int)(short)(sVar1 - (short)DAT_0056603c);
    DAT_00525cf4 = (short)((int)(iVar5 + (iVar5 >> 0x1f & 3U)) >> 2);
    return;
  case 0x14:
    DAT_0056605a = 1;
    if (DAT_005261f0 < DAT_005261f4 + 4U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar7 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 4;
    DAT_00566060 = *puVar7;
    return;
  case 0x15:
    DAT_0056605a = 0;
    return;
  case 0x16:
    DAT_00566059 = 1;
    if (DAT_005261f0 < DAT_005261f4 + 4U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar7 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 4;
    DAT_0056605c = *puVar7;
    return;
  case 0x17:
    DAT_00566059 = 0;
    return;
  case 0x18:
    DAT_0056605b = 1;
    if (DAT_005261f0 < DAT_005261f4 + 1U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    pbVar9 = (byte *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 1;
    _param_1 = (uint)*pbVar9;
    _DAT_00566064 = (float)_param_1;
    return;
  case 0x19:
    DAT_0056605b = 0;
    return;
  case 0x1a:
    if (DAT_005261f0 < DAT_005261f4 + 1U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    pbVar9 = (byte *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 1;
    _param_1 = (uint)*pbVar9;
    DAT_004daad0 = _param_1;
    return;
  case 0x1b:
    if (DAT_005261f0 < DAT_005261f4 + 0xcU) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    pfVar6 = (float *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 0xc;
    DAT_00578d24 = *pfVar6;
    DAT_00578d28 = pfVar6[1];
    DAT_00578d2c = pfVar6[2];
    break;
  case 0x1c:
    thunk_FUN_0046d4b0(1,0);
    return;
  case 0x1d:
    thunk_FUN_0046d4b0(0,0);
    return;
  case 0x1e:
    if (DAT_005261f0 < DAT_005261f4 + 2U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    _param_1 = (uint)*(ushort *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 2;
    DAT_00578de0 = _param_1 * 0x200 + DAT_00635794;
    return;
  case 0x1f:
    DAT_00578de0 = 0;
    return;
  default:
    thunk_FUN_0042ec60(s_Unknown_DW2_NIN_chunk__004d07f8);
    return;
  }
  DAT_00566034 = DAT_00578d2c;
  DAT_00566030 = DAT_00578d28;
  DAT_0056602c = DAT_00578d24;
  _DAT_00525c88 = 0.0;
  _DAT_00525c84 = 0.0;
  _DAT_00525c80 = 0.0;
  return;
}

