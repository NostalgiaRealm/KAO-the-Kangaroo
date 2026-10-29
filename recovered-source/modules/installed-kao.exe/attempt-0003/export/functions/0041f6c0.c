/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0041f6c0 FUN_0041f6c0
 * Signature and identifiers may be inferred. Body: 0041f6c0-0041feba
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0041f6c0(int param_1)

{
  float fVar1;
  double dVar2;
  float fVar3;
  float fVar4;
  int iVar5;
  undefined4 uVar6;
  float *pfVar7;
  float *pfVar8;
  float *pfVar9;
  float10 fVar10;
  float10 fVar11;
  float afStack_150 [20];
  undefined4 uStack_100;
  undefined4 uStack_fc;
  float *pfStack_f8;
  float *pfStack_f4;
  float *pfStack_f0;
  float *pfStack_ec;
  float *pfStack_e8;
  float local_d4;
  float local_d0;
  float local_cc;
  float local_c8;
  float local_c0;
  float local_bc;
  float local_b8;
  float local_b4;
  float local_b0;
  float local_ac;
  float fStack_a8;
  float fStack_a4;
  float fStack_a0;
  float local_9c [4];
  float fStack_8c;
  float fStack_88;
  float fStack_84;
  float fStack_80;
  float fStack_7c;
  float fStack_78;
  float fStack_74;
  float fStack_70;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  float local_34;
  float local_30;
  float local_2c;
  float fStack_28;
  undefined1 auStack_1c [28];
  
  pfVar8 = (float *)(param_1 + 8);
  iVar5 = *(int *)(param_1 + 0x250) + 1;
  *(int *)(param_1 + 0x250) = iVar5;
  dVar2 = (double)iVar5;
  local_34 = *pfVar8;
  local_30 = *(float *)(param_1 + 0xc);
  local_2c = *(float *)(param_1 + 0x10);
  if (dVar2 <= 300.0) {
    local_d0 = (float)iVar5 * 0.0033333334;
    if (0.5 <= local_d0) {
      local_c8 = local_d0 - 1.0;
    }
    else {
      local_c8 = -local_d0;
    }
  }
  else {
    local_d0 = 1.0;
    local_c8 = 0.0;
  }
  if ((((DAT_00566998 != 0) && (dVar2 < 500.0)) && (DAT_00523840 == -1)) && (300.0 < dVar2)) {
    *(undefined4 *)(param_1 + 0x250) = 500;
    DAT_0052383c = 1;
  }
  dVar2 = (double)*(int *)(param_1 + 0x250);
  if (800.0 < dVar2) {
    DAT_005238b4 = 0;
    *(undefined4 *)(param_1 + 0x24c) = 0;
    *(undefined1 *)(param_1 + 0x60) = 1;
    *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x84);
    *(undefined4 *)(param_1 + 0x228) = 0;
    if (DAT_00523840 != -1) {
      pfStack_e8 = local_9c;
      pfStack_ec = (float *)DAT_00523840;
      pfStack_f0 = (float *)0x41f802;
      iVar5 = thunk_FUN_00477220();
      if (iVar5 != 0) {
        pfStack_e8 = (float *)0x0;
        pfStack_ec = (float *)0x1;
        pfStack_f0 = (float *)DAT_00523840;
        pfStack_f4 = (float *)0x41f818;
        thunk_FUN_00479300();
      }
      DAT_00523840 = -1;
    }
    if (DAT_004cf1bc == -1) {
      return;
    }
    pfStack_e8 = local_9c;
    pfStack_ec = (float *)DAT_004cf1bc;
    pfStack_f0 = (float *)0x41f839;
    iVar5 = thunk_FUN_00477220();
    if (iVar5 != 0) {
      pfStack_e8 = (float *)0x0;
      pfStack_ec = (float *)0x1;
      pfStack_f0 = (float *)DAT_004cf1bc;
      pfStack_f4 = (float *)0x41f84f;
      thunk_FUN_00479300();
    }
    DAT_004cf1bc = 0xffffffff;
    return;
  }
  if (500.0 < dVar2) {
    local_d0 = 1.0 - ((float)*(int *)(param_1 + 0x250) - 500.0) * 0.0033333334;
    local_c8 = local_d0;
    if (0.5 < local_d0) {
      local_c8 = 1.0 - local_d0;
    }
    if (DAT_005238b4 == 0) {
      *(undefined4 *)(param_1 + 0x228) = 0;
      *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x84);
      *(undefined4 *)(param_1 + 0x34) = 0;
      DAT_005238b4 = 1;
    }
    DAT_0052383c = 1;
  }
  if (local_d0 < 0.0) {
    local_d0 = 0.0;
  }
  if (1.0 < local_d0) {
    local_d0 = 1.0;
  }
  if (DAT_0052383c == 0) {
    local_b4 = DAT_00578d24;
    local_b0 = DAT_00578d28;
    local_ac = DAT_00578d2c;
  }
  else {
    pfStack_ec = &local_b4;
    pfStack_e8 = (float *)0x0;
    pfStack_f0 = (float *)0x41f939;
    thunk_FUN_004a3ab0();
  }
  fVar1 = *(float *)(param_1 + 200);
  pfStack_e8 = *(float **)(param_1 + 0x24);
  pfStack_f0 = &local_c0;
  fVar4 = *(float *)(param_1 + 0xc) - local_b0;
  fVar3 = *(float *)(param_1 + 0x10) - local_ac;
  fVar3 = -SQRT((*pfVar8 - local_b4) * (*pfVar8 - local_b4) + fVar4 * fVar4 + fVar3 * fVar3);
  local_c0 = (_DAT_00513bd4 - local_b4) * *(float *)(param_1 + 0x218) * fVar3 + local_b4;
  local_b8 = local_ac + (_DAT_00513bdc - local_ac) * *(float *)(param_1 + 0x218) * fVar3;
  local_bc = local_b0 + fVar3 * 0.0 + 128.0;
  pfStack_f4 = (float *)0x41fa04;
  pfStack_ec = pfVar8;
  thunk_FUN_004078f0();
  pfStack_e8 = (float *)0x41fa18;
  fVar10 = (float10)FUN_004b314a();
  pfStack_e8 = (float *)0x41fa2c;
  fVar11 = (float10)FUN_004b314a();
  local_d4 = (float)fVar11;
  local_cc = fVar1;
  if (0.01 <= fVar1) {
    if (fVar1 * 0.5 < local_d4) {
      local_cc = (1.0 / local_d4) * fVar1 * 0.5;
      local_d4 = local_d4 * local_cc;
    }
  }
  else if (1.0 < local_d4) {
    local_d4 = 1.0;
  }
  if (local_cc < fVar1 * 0.5) {
    local_cc = fVar1 * 0.5;
  }
  pfStack_e8 = (float *)0x42000000;
  pfStack_ec = (float *)0x44000000;
  pfStack_f0 = &DAT_00578d24;
  pfStack_f8 = (float *)0x41fac7;
  pfStack_f4 = pfVar8;
  iVar5 = thunk_FUN_00407920();
  if (iVar5 != 0) {
    local_d4 = 0.0;
  }
  pfStack_ec = *(float **)(param_1 + 0x24);
  pfStack_f0 = (float *)0x41fae4;
  pfStack_e8 = (float *)(float)fVar10;
  fVar10 = (float10)thunk_FUN_00407250();
  *(float *)(param_1 + 0x24) =
       (float)(fVar10 * (float10)local_d4 + (float10)*(float *)(param_1 + 0x24));
  pfStack_f0 = (float *)0x41fb01;
  fVar10 = (float10)FUN_004b314a();
  fVar11 = (float10)fsin(fVar10 * (float10)0.017453292519943295);
  fVar10 = (float10)fcos(fVar10 * (float10)0.017453292519943295);
  fStack_a8 = (float)(fVar11 * (float10)local_cc) * 0.5;
  *pfVar8 = fStack_a8 + *pfVar8;
  *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(param_1 + 0xc);
  *(float *)(param_1 + 0x10) =
       (float)(fVar10 * (float10)local_cc * (float10)0.5 + (float10)*(float *)(param_1 + 0x10));
  fVar10 = (float10)fsin((float10)local_d0 * (float10)1.5700000000000003);
  *(float *)(param_1 + 0xc) =
       (float)((float10)*(float *)(param_1 + 0x274) - fVar10 * (float10)128.0);
  pfStack_f0 = (float *)0x41fb6e;
  fVar10 = (float10)FUN_004b314a();
  pfStack_f0 = (float *)(float)fVar10;
  *(float *)(param_1 + 0x24) = (float)fVar10;
  pfStack_f4 = (float *)0x41fb7f;
  uVar6 = thunk_FUN_004071e0();
  *(undefined4 *)(param_1 + 0x18) = uVar6;
  fsin((float10)local_c8 * (float10)1.5700000000000003);
  pfStack_e8 = (float *)0x41fb9c;
  uVar6 = __ftol();
  *(undefined4 *)(param_1 + 0x14) = uVar6;
  if ((*(int *)(param_1 + 0x250) % 0x30 < 0x20) && (DAT_0052383c == 0)) {
    if (DAT_00523840 == -1) {
      pfStack_e8 = (float *)0x43000000;
      local_9c[3] = *pfVar8;
      fStack_8c = *(float *)(param_1 + 0xc);
      fStack_84 = *pfVar8;
      fStack_88 = *(float *)(param_1 + 0x10);
      fStack_80 = *(float *)(param_1 + 0xc);
      fStack_7c = *(float *)(param_1 + 0x10);
      pfStack_ec = (float *)0x41fc05;
      fVar10 = (float10)thunk_FUN_00474d60();
      pfStack_ec = (float *)0x43000000;
      fStack_84 = (float)(((float10)64.0 - fVar10) + (float10)fStack_84);
      pfStack_f0 = (float *)0x41fc1d;
      fVar10 = (float10)thunk_FUN_00474d60();
      pfStack_f0 = (float *)0x0;
      pfStack_f8 = local_9c;
      pfStack_f4 = (float *)0x0;
      uStack_fc = 10;
      uStack_54 = 0;
      uStack_58 = 0xffa000;
      uStack_68 = 0x10;
      uStack_64 = 0;
      uStack_60 = 2;
      fStack_7c = (float)(((float10)64.0 - fVar10) + (float10)fStack_7c);
      uStack_5c = 400;
      uStack_100 = 0x41fc76;
      DAT_00523840 = thunk_FUN_004764e0();
    }
    pfStack_e8 = local_9c;
    pfStack_f0 = (float *)0x41fc89;
    pfStack_ec = (float *)DAT_00523840;
    iVar5 = thunk_FUN_00477220();
    if (iVar5 != 0) {
      fStack_a8 = DAT_00578d24;
      fStack_a0 = DAT_00578d2c;
      fStack_28 = DAT_00578d24 - *pfVar8;
      fStack_a4 = DAT_00578d28;
      local_9c[3] = *pfVar8;
      fStack_80 = *(float *)(param_1 + 0xc);
      fVar1 = *(float *)(param_1 + 0xc) - *(float *)(param_1 + 0xc);
      fVar3 = DAT_00578d2c - *(float *)(param_1 + 0x10);
      fStack_8c = fStack_80;
      fStack_88 = (float)*(undefined4 *)(param_1 + 0x10);
      if (SQRT(fStack_28 * fStack_28 + fVar1 * fVar1 + fVar3 * fVar3) <= 64.0) {
        fStack_84 = DAT_00578d24;
        fStack_80 = DAT_00578d28;
        fStack_7c = DAT_00578d2c;
      }
      else {
        pfStack_e8 = (float *)0x0;
        pfStack_f0 = (float *)auStack_1c;
        pfStack_ec = (float *)0x0;
        pfStack_f4 = &fStack_84;
        pfStack_f8 = (float *)0x41fd2a;
        thunk_FUN_00444d60();
      }
      pfStack_e8 = (float *)0x0;
      pfVar7 = local_9c;
      pfVar9 = afStack_150;
      for (iVar5 = 0x1a; iVar5 != 0; iVar5 = iVar5 + -1) {
        *pfVar9 = *pfVar7;
        pfVar7 = pfVar7 + 1;
        pfVar9 = pfVar9 + 1;
      }
      thunk_FUN_00477190(DAT_00523840);
      goto LAB_0041fd95;
    }
  }
  else {
    if (DAT_00523840 == -1) goto LAB_0041fd95;
    pfStack_e8 = local_9c;
    pfStack_ec = (float *)DAT_00523840;
    pfStack_f0 = (float *)0x41fd76;
    iVar5 = thunk_FUN_00477220();
    if (iVar5 != 0) {
      pfStack_e8 = (float *)0x0;
      pfStack_ec = (float *)0x1;
      pfStack_f0 = (float *)DAT_00523840;
      pfStack_f4 = (float *)0x41fd8c;
      thunk_FUN_00479300();
    }
  }
  DAT_00523840 = -1;
LAB_0041fd95:
  if (DAT_004cf1bc != -1) {
    pfStack_e8 = local_9c;
    pfStack_ec = (float *)DAT_004cf1bc;
    pfStack_f0 = (float *)0x41fdad;
    iVar5 = thunk_FUN_00477220();
    if (iVar5 != 0) {
      pfStack_e8 = (float *)0x0;
      pfStack_ec = (float *)0x0;
      fStack_8c = *(float *)(param_1 + 0xc);
      fStack_84 = *pfVar8 + 64.0;
      fStack_80 = *(float *)(param_1 + 0xc);
      pfStack_f0 = (float *)auStack_1c;
      pfStack_f4 = local_9c + 3;
      fStack_7c = *(float *)(param_1 + 0x10) + 64.0;
      local_9c[3] = *pfVar8 - 64.0;
      fStack_88 = *(float *)(param_1 + 0x10) - 64.0;
      fStack_78 = (*pfVar8 - local_34) * 4.0;
      fStack_74 = (*(float *)(param_1 + 0xc) - local_30) * 4.0;
      fStack_70 = (*(float *)(param_1 + 0x10) - local_2c) * 4.0;
      pfStack_f8 = (float *)0x41fe8e;
      thunk_FUN_00444d60();
      pfStack_e8 = (float *)0x0;
      pfVar8 = local_9c;
      pfVar7 = afStack_150;
      for (iVar5 = 0x1a; iVar5 != 0; iVar5 = iVar5 + -1) {
        *pfVar7 = *pfVar8;
        pfVar8 = pfVar8 + 1;
        pfVar7 = pfVar7 + 1;
      }
      thunk_FUN_00477190(DAT_004cf1bc);
    }
  }
  return;
}

