/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00403111 thunk_FUN_00435d70
 * Signature and identifiers may be inferred. Body: 00403111-00403115
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00435d70(char param_1)

{
  int iVar1;
  short *psVar2;
  float *pfVar3;
  
  if (param_1 == '0') {
    if (DAT_005261f0 < DAT_005261f4 + 0xcU) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    pfVar3 = (float *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 0xc;
    if (DAT_00557d3c == 0) {
      DAT_0057d768 = *pfVar3;
      _DAT_00525048 = 0.0;
      DAT_0057d76c = pfVar3[1];
      _DAT_0052504c = 0.0;
      DAT_0057d770 = pfVar3[2];
      _DAT_00525050 = 0.0;
      return;
    }
    _DAT_00525048 = (*pfVar3 - DAT_0057d768) * 0.25;
    _DAT_0052504c = (pfVar3[1] - DAT_0057d76c) * 0.25;
    _DAT_00525050 = (pfVar3[2] - DAT_0057d770) * 0.25;
    return;
  }
  if (param_1 != '1') {
    if (param_1 != '2') {
      thunk_FUN_0042ec60(s_Unknown_DW2_OBS_chunk__004d0830);
      return;
    }
    if (DAT_005261f0 < DAT_005261f4 + 2U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    psVar2 = (short *)(DAT_005261ec + DAT_005261f4);
    DAT_005261f4 = DAT_005261f4 + 2;
    if (DAT_00557d3c == 0) {
      DAT_005261aa = 0;
      DAT_0057d774 = CONCAT22(*psVar2,(undefined2)DAT_0057d774);
      return;
    }
    iVar1 = (int)(short)(*psVar2 - DAT_0057d774._2_2_);
    DAT_005261aa = (short)((int)(iVar1 + (iVar1 >> 0x1f & 3U)) >> 2);
    return;
  }
  if (DAT_005261f0 < DAT_005261f4 + 2U) {
    thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
  }
  psVar2 = (short *)(DAT_005261ec + DAT_005261f4);
  DAT_005261f4 = DAT_005261f4 + 2;
  if (DAT_00557d3c == 0) {
    DAT_005261a8 = 0;
    DAT_0057d774 = CONCAT22(DAT_0057d774._2_2_,*psVar2);
    return;
  }
  iVar1 = (int)(short)(*psVar2 - (short)DAT_0057d774);
  DAT_005261a8 = (short)((int)(iVar1 + (iVar1 >> 0x1f & 3U)) >> 2);
  return;
}

