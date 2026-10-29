// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040251d

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0044f3f0(int *param_1,int *param_2,int *param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  int iVar7;
  int iVar8;
  float10 fVar9;
  int *piVar10;
  undefined8 uVar11;
  float fStack_a8;
  float afStack_88 [4];
  float afStack_78 [4];
  undefined1 auStack_68 [16];
  undefined1 auStack_58 [16];
  float afStack_48 [4];
  undefined1 auStack_38 [16];
  float afStack_28 [4];
  undefined1 auStack_18 [20];
  
  if (param_1 != (int *)0x0) {
    if ((float)param_2[8] <= (float)_DAT_004c7720) {
      thunk_FUN_00498340(auStack_58,param_1 + 1);
      fVar9 = (float10)thunk_FUN_00499030(auStack_58,param_2 + 1);
      if (fVar9 < (float10)_DAT_004c7280) {
        thunk_FUN_00499070(auStack_58,auStack_58);
      }
      thunk_FUN_004990b0();
    }
    else {
      thunk_FUN_004986e0();
      thunk_FUN_00498f10();
    }
  }
  if (param_3 != (int *)0x0) {
    if ((float)param_3[8] <= (float)_DAT_004c7720) {
      thunk_FUN_00498340(auStack_68,param_3 + 1);
      fVar9 = (float10)thunk_FUN_00499030(auStack_68,param_2 + 1);
      if (fVar9 < (float10)_DAT_004c7280) {
        thunk_FUN_00499070(auStack_68,auStack_68);
      }
      thunk_FUN_004990b0();
    }
    else {
      thunk_FUN_004986e0();
      thunk_FUN_00498f10();
    }
  }
  if (param_1 == (int *)0x0) {
    thunk_FUN_00498340(afStack_78,afStack_88);
  }
  if (param_3 == (int *)0x0) {
    thunk_FUN_00498340(afStack_88,afStack_78);
  }
  thunk_FUN_0042ebd0(s_QM___12f___12f___12f___12f_004d4ae0,(double)afStack_78[0],
                     (double)afStack_78[1],(double)afStack_78[2],(double)afStack_78[3]);
  thunk_FUN_0042ebd0(s_QP___12f___12f___12f___12f_004d4abc,(double)afStack_88[0],
                     (double)afStack_88[1],(double)afStack_88[2],(double)afStack_88[3]);
  fStack_a8 = 1.0;
  fVar1 = _DAT_004c707c;
  if ((param_1 != (int *)0x0) && (param_3 != (int *)0x0)) {
    fVar3 = (float)(*param_3 - *param_1) * (float)_DAT_004c7108;
    fVar1 = (float)(*param_2 - *param_1) / fVar3;
    fVar3 = (float)(*param_3 - *param_2) / fVar3;
    fVar2 = ABS((float)param_2[0x12]);
    fVar1 = (fVar2 + fVar1) - fVar2 * fVar1;
    fStack_a8 = (fVar2 + fVar3) - fVar2 * fVar3;
  }
  fVar4 = ((float)_DAT_004c7070 - (float)param_2[0x11]) * (float)_DAT_004c7108;
  fVar6 = (float)_DAT_004c7070 - (float)param_2[0x13];
  fVar5 = fVar4 * ((float)_DAT_004c7070 - (float)param_2[0x12]);
  fVar4 = ((float)_DAT_004c7170 - ((float)_DAT_004c7070 - (float)param_2[0x12])) * fVar4;
  fVar3 = (float)_DAT_004c7070 - fVar5 * ((float)_DAT_004c7170 - fVar6) * fVar1;
  fVar2 = -(fVar4 * fVar6 * fVar1);
  fVar1 = fVar4 * ((float)_DAT_004c7170 - fVar6) * fStack_a8;
  fVar4 = fVar5 * fVar6 * fStack_a8 - (float)_DAT_004c7070;
  thunk_FUN_0042ebd0(s_kdm__12f__kdp__12f__ksm__12f__ks_004d4a8c,(double)fVar1,(double)fVar4,
                     (double)fVar3,(double)fVar2);
  iVar7 = 0;
  do {
    iVar8 = iVar7 + 4;
    *(float *)((int)afStack_28 + iVar7) =
         (fVar4 * *(float *)((int)afStack_88 + iVar7) + fVar1 * *(float *)((int)afStack_78 + iVar7))
         * (float)_DAT_004c7108;
    *(float *)((int)afStack_48 + iVar7) =
         (fVar3 * *(float *)((int)afStack_78 + iVar7) + fVar2 * *(float *)((int)afStack_88 + iVar7))
         * (float)_DAT_004c7108;
    iVar7 = iVar8;
  } while (iVar8 < 0x10);
  thunk_FUN_00498fa0(auStack_38,afStack_28);
  thunk_FUN_00498fa0(auStack_18,afStack_48);
  piVar10 = param_2 + 9;
  uVar11 = CONCAT44(auStack_38,param_2 + 1);
  thunk_FUN_00498a30();
  thunk_FUN_00498a30(param_2 + 0xd,param_2 + 1,auStack_18,piVar10,uVar11);
  return;
}


