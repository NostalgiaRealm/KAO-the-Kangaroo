// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0047dcc0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047dcc0(int param_1)

{
  float *pfVar1;
  float *pfVar2;
  byte *pbVar3;
  uint uVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  int iVar9;
  float10 fVar10;
  float10 fVar11;
  float fStack_98;
  float fStack_94;
  float fStack_90;
  float fStack_8c;
  float fStack_88;
  float fStack_84;
  float fStack_80;
  float fStack_7c;
  float fStack_78;
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  undefined1 auStack_68 [52];
  undefined4 uStack_34;
  undefined4 uStack_20;
  
  if (DAT_004daad0 < 1) {
    if (*(char *)(param_1 + 100) == '\x01') {
      thunk_FUN_004790a0(param_1,1);
      DAT_00578d20 = 0;
      DAT_00578d1c._0_2_ = 0;
      return;
    }
  }
  else if (*(char *)(param_1 + 100) == '\x01') {
    thunk_FUN_004991f0();
    DAT_00578d1c._0_2_ = __ftol();
    thunk_FUN_004991f0();
    DAT_00578d20 = __ftol();
  }
  *(int *)(param_1 + 0x88) = *(int *)(param_1 + 0x88) + 1;
  if ((*(char *)(param_1 + 100) == '\x01') && (0 < DAT_004daad0)) {
    thunk_FUN_00463570(1);
  }
  pfVar1 = (float *)(param_1 + 0x34);
  if (*(char *)(param_1 + 100) == '\0') {
    fStack_98 = (*(float *)(param_1 + 0x28) + *pfVar1) * (float)_DAT_004c7108;
    fStack_94 = (*(float *)(param_1 + 0x38) + *(float *)(param_1 + 0x2c)) * (float)_DAT_004c7108;
    fStack_90 = (*(float *)(param_1 + 0x3c) + *(float *)(param_1 + 0x30)) * (float)_DAT_004c7108;
    if (*(int *)(param_1 + 0x98) != -1) {
      uVar4 = *(uint *)(param_1 + 0x5c);
      fVar10 = (float10)_DAT_004c7108;
      fVar11 = (float10)thunk_FUN_004991f0();
      fVar10 = (float10)*(uint *)(param_1 + 0x5c) +
               fVar11 * (float10)(float)((float10)uVar4 * fVar10);
      goto LAB_0047de32;
    }
  }
  else {
    fStack_98 = *pfVar1;
    fStack_94 = *(float *)(param_1 + 0x38);
    fStack_90 = *(float *)(param_1 + 0x3c);
    if (*(int *)(param_1 + 0x98) != -1) {
      uVar4 = *(uint *)(param_1 + 0x5c);
      fVar10 = (float10)thunk_FUN_004991f0();
      fVar10 = fVar10 * (float10)uVar4;
LAB_0047de32:
      thunk_FUN_00499f60(*(undefined4 *)(param_1 + 0x98),(float)fVar10);
    }
  }
  if (*(int *)(param_1 + 0x98) != -1) {
    thunk_FUN_00499f90(*(int *)(param_1 + 0x98),&fStack_98);
    uVar4 = *(uint *)(param_1 + 0x60);
    thunk_FUN_00499f20(*(undefined4 *)(param_1 + 0x98),(float)(uVar4 >> 0x10 & 0xff),
                       (float)(uVar4 >> 8 & 0xff),(float)(uVar4 & 0xff));
  }
  fStack_88 = DAT_00578d28 + _DAT_004c7114;
  fStack_8c = DAT_00578d24;
  fStack_84 = DAT_00578d2c;
  pfVar2 = (float *)(param_1 + 0x28);
  thunk_FUN_0047d6f0(*(undefined4 *)(*(int *)(param_1 + 0x14) + 0x54),
                     *(undefined4 *)(param_1 + 0x50),pfVar2,pfVar1,
                     *(undefined4 *)(*(int *)(param_1 + 0x14) + 0x44));
  pbVar3 = (byte *)(*(int *)(*(int *)(param_1 + 0x14) + 0x54) + 0x21);
  *pbVar3 = *pbVar3 | 1;
  thunk_FUN_00474830(pfVar2,pfVar1,0x42400000);
  iVar9 = thunk_FUN_004920f0(pfVar2,pfVar1,&fStack_8c,0x42000000);
  if (iVar9 == 0) {
LAB_0047df72:
    if (*(char *)(param_1 + 100) != '\x01') goto LAB_0047df9d;
  }
  else if (*(char *)(param_1 + 100) != '\x01') {
    if (DAT_00566998 == 0) {
      thunk_FUN_00463690(DAT_00578d1c._2_2_,0x14,0);
      uStack_34 = 0x10;
      uStack_20 = 1;
      FUN_00477a10(0x18,auStack_68,0);
      DAT_00566998 = 0x104;
    }
    goto LAB_0047df72;
  }
  *pfVar1 = DAT_00578d24;
  *(float *)(param_1 + 0x38) = DAT_00578d28;
  *(float *)(param_1 + 0x3c) = DAT_00578d2c;
  *(float *)(param_1 + 0x38) = *(float *)(param_1 + 0x38) + _DAT_004c7118;
LAB_0047df9d:
  iVar9 = DAT_0057fde4;
  fVar6 = *(float *)(param_1 + 0x2c) - *(float *)(param_1 + 0x38);
  fVar5 = *(float *)(param_1 + 0x30) - *(float *)(param_1 + 0x3c);
  fVar5 = SQRT((*pfVar2 - *pfVar1) * (*pfVar2 - *pfVar1) + fVar6 * fVar6 + fVar5 * fVar5);
  fVar8 = DAT_00578d24 - (*pfVar2 + *pfVar1) * _DAT_004c714c;
  fVar7 = DAT_00578d28 - (*(float *)(param_1 + 0x2c) + *(float *)(param_1 + 0x38)) * _DAT_004c714c;
  fVar6 = DAT_00578d2c - (*(float *)(param_1 + 0x30) + *(float *)(param_1 + 0x3c)) * _DAT_004c714c;
  if (SQRT(fVar8 * fVar8 + fVar7 * fVar7 + fVar6 * fVar6) < fVar5 + fVar5) {
    (&DAT_005a95bc)[DAT_0057fde4] = fVar5;
    (&DAT_0057f1c8)[iVar9 * 3] = *pfVar2;
    (&DAT_0057f1cc)[iVar9 * 3] = *(undefined4 *)(param_1 + 0x2c);
    (&DAT_0057f1d0)[iVar9 * 3] = *(undefined4 *)(param_1 + 0x30);
    iVar9 = DAT_0057fde4;
    (&DAT_0057e5c4)[DAT_0057fde4 * 3] = *pfVar1;
    (&DAT_0057e5c8)[iVar9 * 3] = *(undefined4 *)(param_1 + 0x38);
    (&DAT_0057e5cc)[iVar9 * 3] = *(undefined4 *)(param_1 + 0x3c);
    (&DAT_0058d1a8)[DAT_0057fde4] = *(undefined4 *)(param_1 + 0x8c);
    DAT_0057fde4 = DAT_0057fde4 + 1;
  }
  fVar5 = *(float *)(param_1 + 0x2c) - *(float *)(param_1 + 0x38);
  fVar6 = *(float *)(param_1 + 0x30) - *(float *)(param_1 + 0x3c);
  fVar10 = (float10)*(uint *)(param_1 + 0x5c) * (float10)_DAT_004c7300;
  if (fVar10 <= SQRT((float10)(*pfVar2 - *pfVar1) * (float10)(*pfVar2 - *pfVar1) +
                     (float10)fVar5 * (float10)fVar5 + (float10)fVar6 * (float10)fVar6) *
                (float10)_DAT_004c7108) {
    thunk_FUN_00496c30(*(undefined4 *)(param_1 + 0x68),pfVar2,pfVar1);
    return;
  }
  fVar11 = ((float10)*pfVar2 + (float10)*pfVar1) * (float10)_DAT_004c714c;
  fVar5 = (*(float *)(param_1 + 0x2c) + *(float *)(param_1 + 0x38)) * _DAT_004c714c;
  fVar6 = (*(float *)(param_1 + 0x30) + *(float *)(param_1 + 0x3c)) * _DAT_004c714c;
  fStack_80 = (float)(fVar11 - fVar10);
  fStack_7c = (float)((float10)fVar5 - fVar10);
  fStack_78 = (float)((float10)fVar6 - fVar10);
  fStack_74 = (float)(fVar11 + fVar10);
  fStack_70 = (float)((float10)fVar5 + fVar10);
  fStack_6c = (float)((float10)fVar6 + fVar10);
  thunk_FUN_00496c30(*(undefined4 *)(param_1 + 0x68),&fStack_80,&fStack_74);
  return;
}


