/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0044f3f0 FUN_0044f3f0
 * Signature and identifiers may be inferred. Body: 0044f3f0-0044f7d7
 * Decompiler message: 
 */

void FUN_0044f3f0(int *param_1,int *param_2,int *param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  int iVar6;
  int iVar7;
  float10 fVar8;
  int *piVar9;
  undefined8 uVar10;
  float local_a8;
  float local_88 [4];
  float local_78 [4];
  undefined1 local_68 [16];
  undefined1 local_58 [16];
  float local_48 [4];
  undefined1 local_38 [16];
  float local_28 [4];
  undefined1 local_18 [20];
  
  if (param_1 != (int *)0x0) {
    if ((float)param_2[8] <= 6.2831755) {
      thunk_FUN_00498340(local_58,param_1 + 1);
      fVar8 = (float10)thunk_FUN_00499030(local_58,param_2 + 1);
      if (fVar8 < (float10)0.0) {
        thunk_FUN_00499070(local_58,local_58);
      }
      thunk_FUN_004990b0();
    }
    else {
      thunk_FUN_004986e0();
      thunk_FUN_00498f10();
    }
  }
  if (param_3 != (int *)0x0) {
    if ((float)param_3[8] <= 6.2831755) {
      thunk_FUN_00498340(local_68,param_3 + 1);
      fVar8 = (float10)thunk_FUN_00499030(local_68,param_2 + 1);
      if (fVar8 < (float10)0.0) {
        thunk_FUN_00499070(local_68,local_68);
      }
      thunk_FUN_004990b0();
    }
    else {
      thunk_FUN_004986e0();
      thunk_FUN_00498f10();
    }
  }
  if (param_1 == (int *)0x0) {
    thunk_FUN_00498340(local_78,local_88);
  }
  if (param_3 == (int *)0x0) {
    thunk_FUN_00498340(local_88,local_78);
  }
  thunk_FUN_0042ebd0(s_QM___12f___12f___12f___12f_004d4ae0,(double)local_78[0],(double)local_78[1],
                     (double)local_78[2],(double)local_78[3]);
  thunk_FUN_0042ebd0(s_QP___12f___12f___12f___12f_004d4abc,(double)local_88[0],(double)local_88[1],
                     (double)local_88[2],(double)local_88[3]);
  local_a8 = 1.0;
  fVar1 = 1.0;
  if ((param_1 != (int *)0x0) && (param_3 != (int *)0x0)) {
    fVar3 = (float)(*param_3 - *param_1) * 0.5;
    fVar1 = (float)(*param_2 - *param_1) / fVar3;
    fVar3 = (float)(*param_3 - *param_2) / fVar3;
    fVar2 = ABS((float)param_2[0x12]);
    fVar1 = (fVar2 + fVar1) - fVar2 * fVar1;
    local_a8 = (fVar2 + fVar3) - fVar2 * fVar3;
  }
  fVar3 = (1.0 - (float)param_2[0x11]) * 0.5;
  fVar5 = 1.0 - (float)param_2[0x13];
  fVar4 = fVar3 * (1.0 - (float)param_2[0x12]);
  fVar3 = (2.0 - (1.0 - (float)param_2[0x12])) * fVar3;
  fVar2 = 1.0 - fVar4 * (2.0 - fVar5) * fVar1;
  fVar1 = -(fVar3 * fVar5 * fVar1);
  fVar3 = fVar3 * (2.0 - fVar5) * local_a8;
  fVar4 = fVar4 * fVar5 * local_a8 - 1.0;
  thunk_FUN_0042ebd0(s_kdm__12f__kdp__12f__ksm__12f__ks_004d4a8c,(double)fVar3,(double)fVar4,
                     (double)fVar2,(double)fVar1);
  iVar6 = 0;
  do {
    iVar7 = iVar6 + 4;
    *(float *)((int)local_28 + iVar6) =
         (fVar4 * *(float *)((int)local_88 + iVar6) + fVar3 * *(float *)((int)local_78 + iVar6)) *
         0.5;
    *(float *)((int)local_48 + iVar6) =
         (fVar2 * *(float *)((int)local_78 + iVar6) + fVar1 * *(float *)((int)local_88 + iVar6)) *
         0.5;
    iVar6 = iVar7;
  } while (iVar7 < 0x10);
  thunk_FUN_00498fa0(local_38,local_28);
  thunk_FUN_00498fa0(local_18,local_48);
  piVar9 = param_2 + 9;
  uVar10 = CONCAT44(local_38,param_2 + 1);
  thunk_FUN_00498a30();
  thunk_FUN_00498a30(param_2 + 0xd,param_2 + 1,local_18,piVar9,uVar10);
  return;
}

