// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004016f4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004502d0(float *param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
                       int param_7)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  float *pfVar4;
  float *pfVar5;
  float10 fVar6;
  float10 fVar7;
  float10 fVar8;
  undefined8 uVar9;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  
  if (param_3 == 0) {
    thunk_FUN_00498370();
    return;
  }
  iVar3 = FUN_00450100(param_2,param_3,0x58,param_4);
  param_4 = param_4 - *(int *)(param_2 + iVar3 * 0x58);
  piVar1 = (int *)(param_2 + iVar3 * 0x58);
  if ((param_4 == 0) || (param_5 == 2)) {
    thunk_FUN_00498340(param_1,piVar1 + 1);
    return;
  }
  if (iVar3 == param_3 + -1) {
    if (param_7 == 0) {
      thunk_FUN_00498340(param_1,piVar1 + 1);
      return;
    }
    fStack_14 = 0.0;
    fStack_18 = (float)param_4 / (float)(param_6 - *piVar1);
  }
  else {
    iVar3 = iVar3 * 0xb + 0xb;
    piVar2 = (int *)(param_2 + iVar3 * 8);
    param_2 = param_2 + iVar3 * 8;
    fStack_18 = (float)param_4 / (float)(*piVar2 - *piVar1);
  }
  fVar6 = (float10)FUN_0044fe20();
  if (param_5 == 0) {
    pfVar4 = &fStack_18;
    uVar9 = CONCAT44((float)(fVar6 * (float10)*(float *)(param_2 + 0x20)),param_2 + 0x14);
    thunk_FUN_004988d0();
    thunk_FUN_00498a30(param_1,piVar1 + 1,&fStack_18,pfVar4,uVar9);
    thunk_FUN_004986e0();
    return;
  }
  fVar7 = fVar6 * fVar6;
  fVar8 = fVar7 * fVar6;
  iVar3 = 4;
  fStack_18 = (float)(((fVar8 + fVar8) - fVar7 * (float10)_DAT_004c7740) + (float10)_DAT_004c7070);
  fStack_14 = (float)(fVar7 * (float10)_DAT_004c7740 - (fVar8 + fVar8));
  fStack_10 = (float)(fVar6 + (fVar8 - (fVar7 + fVar7)));
  fStack_c = (float)(fVar8 - fVar7);
  pfVar4 = (float *)(piVar1 + 1);
  pfVar5 = param_1;
  do {
    iVar3 = iVar3 + -1;
    *pfVar5 = fStack_18 * *pfVar4 +
              fStack_14 * *(float *)((param_2 - (int)piVar1) + -4 + (int)(pfVar4 + 1)) +
              fStack_10 * pfVar4[0xc] +
              fStack_c * *(float *)((param_2 - (int)piVar1) + 0x20 + (int)pfVar4);
    pfVar4 = pfVar4 + 1;
    pfVar5 = pfVar5 + 1;
  } while (iVar3 != 0);
  thunk_FUN_0042ebd0();
  thunk_FUN_0042ebd0(s_h____6_2f___6_2f___6_2f___6_2f__004d4c3c,(double)fStack_18,(double)fStack_14,
                     (double)fStack_10,(double)fStack_c);
  thunk_FUN_0042ebd0(s_fmq____6_2f___6_2f___6_2f___6_2f_004d4c10,(double)(float)piVar1[1],
                     (double)(float)piVar1[2],(double)(float)piVar1[3],(double)(float)piVar1[4]);
  thunk_FUN_0042ebd0(s_toq____6_2f___6_2f___6_2f___6_2f_004d4be4,(double)*(float *)(param_2 + 4),
                     (double)*(float *)(param_2 + 8),(double)*(float *)(param_2 + 0xc),
                     (double)*(float *)(param_2 + 0x10));
  thunk_FUN_0042ebd0(s_b____6_2f___6_2f___6_2f___6_2f__004d4bb8,(double)(float)piVar1[0xd],
                     (double)(float)piVar1[0xe],(double)(float)piVar1[0xf],
                     (double)(float)piVar1[0x10]);
  thunk_FUN_0042ebd0(s_a____6_2f___6_2f___6_2f___6_2f__004d4b8c,(double)*(float *)(param_2 + 0x24),
                     (double)*(float *)(param_2 + 0x28),(double)*(float *)(param_2 + 0x2c),
                     (double)*(float *)(param_2 + 0x30));
  thunk_FUN_004986e0(param_1);
  return;
}


