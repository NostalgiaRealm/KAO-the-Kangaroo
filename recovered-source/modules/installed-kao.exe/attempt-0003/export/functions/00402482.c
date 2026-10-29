/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402482 thunk_FUN_00435a50
 * Signature and identifiers may be inferred. Body: 00402482-00402486
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00435a50(undefined1 param_1)

{
  short sVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 *puVar4;
  float *pfVar5;
  ushort *puVar6;
  short sStack_a;
  
  switch(param_1) {
  case 0x20:
    if (DAT_005261f0 < DAT_005261f4 + 2U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar6 = (ushort *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 2;
    _param_1 = (uint)*puVar6;
    DAT_00566068 = _param_1;
    return;
  case 0x21:
    break;
  case 0x22:
    if (DAT_005261f0 < DAT_005261f4 + 6U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    uVar2 = *(undefined4 *)(DAT_005261ec + DAT_005261f4);
    sVar1 = *(short *)((undefined4 *)(DAT_005261ec + DAT_005261f4) + 1);
    DAT_005261f4 = DAT_005261f4 + 6;
    if (DAT_00557d3c != 0) {
      iVar3 = (int)(short)((short)uVar2 - (short)DAT_00566078);
      sStack_a = (short)((uint)uVar2 >> 0x10);
      _DAT_00525ce8 =
           CONCAT22((short)((int)((int)(short)(sStack_a - DAT_00566078._2_2_) +
                                 ((int)(short)(sStack_a - DAT_00566078._2_2_) >> 0x1f & 3U)) >> 2),
                    (short)((int)(iVar3 + (iVar3 >> 0x1f & 3U)) >> 2));
      iVar3 = (int)(short)(sVar1 - (short)DAT_0056607c);
      DAT_00525cec = (short)((int)(iVar3 + (iVar3 >> 0x1f & 3U)) >> 2);
      return;
    }
    DAT_00566078 = uVar2;
    _DAT_00525ce8 = 0;
    DAT_0056607c = CONCAT22(DAT_0056607c._2_2_,sVar1);
    DAT_00525cec = 0;
    return;
  case 0x23:
    if (DAT_005261f0 < DAT_005261f4 + 1U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    puVar4 = (undefined1 *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 1;
    DAT_0056607c._0_3_ = CONCAT12(*puVar4,(undefined2)DAT_0056607c);
    return;
  default:
    thunk_FUN_0042ec60(s_Unknown_DW2_ANG_chunk__004d0814);
    return;
  }
  if (DAT_005261f0 < DAT_005261f4 + 0xcU) {
    thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
  }
  pfVar5 = (float *)(DAT_005261ec + DAT_005261f4);
  DAT_005261f4 = DAT_005261f4 + 0xc;
  if (DAT_00557d3c != 0) {
    _DAT_00525c74 = (*pfVar5 - DAT_0056606c) * 0.25;
    _DAT_00525c78 = (pfVar5[1] - DAT_00566070) * 0.25;
    _DAT_00525c7c = (pfVar5[2] - DAT_00566074) * 0.25;
    return;
  }
  DAT_0056606c = *pfVar5;
  _DAT_00525c74 = 0.0;
  DAT_00566070 = pfVar5[1];
  _DAT_00525c78 = 0.0;
  DAT_00566074 = pfVar5[2];
  _DAT_00525c7c = 0.0;
  return;
}

