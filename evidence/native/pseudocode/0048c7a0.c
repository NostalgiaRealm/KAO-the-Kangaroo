// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0048c7a0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048c7a0(void)

{
  byte *pbVar1;
  undefined4 *puVar2;
  int iVar3;
  uint uVar4;
  float fVar5;
  float *pfVar6;
  float in_EAX;
  int iVar7;
  undefined4 unaff_EBX;
  float unaff_EBP;
  int *unaff_ESI;
  int unaff_EDI;
  int iVar8;
  float10 fVar9;
  float10 in_ST0;
  int in_stack_00000010;
  float in_stack_00000020;
  float in_stack_00000024;
  float in_stack_00000028;
  float in_stack_0000002c;
  float in_stack_00000030;
  float in_stack_00000038;
  
  while( true ) {
    *(float *)((int)in_EAX + 0x1c) = (float)in_ST0;
    *(float *)((int)in_EAX + 0x20) = (float)in_ST0;
    puVar2 = *(undefined4 **)(unaff_EDI + 0x54 + unaff_ESI[5]);
    *puVar2 = unaff_EBX;
    puVar2[1] = unaff_EBX;
    puVar2[2] = unaff_EBX;
    iVar7 = *(int *)(unaff_EDI + 0x48 + unaff_ESI[5]) << 8;
    iVar3 = *(int *)(unaff_EDI + unaff_ESI[5] + 0x54);
    *(short *)(iVar3 + 0x3c) = (short)iVar7;
    *(float *)(iVar3 + 0xc) = unaff_EBP;
    *(short *)(iVar3 + 0x38) = (short)unaff_EBX;
    *(float *)(iVar3 + 0x10) = in_stack_00000020;
    *(float *)(iVar3 + 0x14) = in_stack_00000024;
    *(short *)(iVar3 + 0x3a) = (short)unaff_EBX;
    *(byte *)(iVar3 + 0x3f) = (iVar7 == -0x10000) << 4 | *(byte *)(iVar3 + 0x3f) & 0xef | 0xc;
    iVar3 = unaff_ESI[5];
    uVar4 = *(uint *)(unaff_EDI + 0x44 + iVar3);
    iVar7 = __ftol();
    iVar8 = unaff_EDI + 0x60;
    *(uint *)(*(int *)(unaff_EDI + iVar3 + 0x54) + 0x34) = uVar4 & 0xffffff | iVar7 << 0x18;
    in_stack_00000010 = in_stack_00000010 + 1;
    if (*unaff_ESI <= in_stack_00000010) break;
    unaff_EBX = 0;
    pfVar6 = (float *)(iVar8 + unaff_ESI[5]);
    *pfVar6 = pfVar6[3] + *pfVar6;
    pfVar6[1] = pfVar6[4] + pfVar6[1];
    pfVar6[2] = pfVar6[5] + pfVar6[2];
    pfVar6[3] = pfVar6[3] + pfVar6[6];
    pfVar6[4] = pfVar6[4] + pfVar6[7];
    pfVar6[5] = pfVar6[5] + pfVar6[8];
    pfVar6[0x12] = (float)((int)pfVar6[0x12] + 1);
    iVar3 = unaff_ESI[5];
    if (*(int *)(unaff_EDI + 0xac + iVar3) < *(int *)(unaff_EDI + 0xa8 + iVar3)) {
      thunk_FUN_0048c070(iVar8 + iVar3,unaff_ESI + 7);
    }
    pfVar6 = (float *)(iVar8 + unaff_ESI[5]);
    unaff_EBP = DAT_00578d24 + *pfVar6;
    in_stack_00000020 = pfVar6[1] + DAT_00578d28;
    in_stack_00000024 = pfVar6[2] + DAT_00578d2c;
    fVar9 = (float10)((int)pfVar6[0x12] * 3) + (float10)pfVar6[0xf];
    if (DAT_005ab2a0 != 0) {
      fVar9 = (float10)0.0;
    }
    if (pfVar6[0xf] == _DAT_004c7084) {
      fVar9 = (float10)_DAT_004c7084;
    }
    in_ST0 = fVar9 * (float10)_DAT_004c7cc8;
    in_EAX = pfVar6[0x15];
    unaff_EDI = iVar8;
  }
  if (DAT_004dc850 != -1) {
    if (DAT_005ab2a0 == 0) {
      in_stack_00000028 = DAT_00578d24;
      in_stack_0000002c = DAT_00578d28;
      in_stack_00000030 = DAT_00578d2c;
    }
    else {
      in_stack_00000028 = 0.0;
      in_stack_0000002c = 0.0;
      in_stack_00000030 = 0.0;
    }
    in_stack_0000002c = in_stack_0000002c + _DAT_004c7118;
    thunk_FUN_0049ea50(DAT_004dc850,&stack0x00000028,0x44800000,0x44800000,0);
    thunk_FUN_0049f750(DAT_004dc850,in_stack_00000038 * (float)_DAT_004c7400 + (float)_DAT_004c7440,
                       0);
  }
  thunk_FUN_00489c40(*(undefined4 *)(unaff_ESI[5] + 0x54),&DAT_00578d24,
                     (float)_DAT_004c7740 - in_stack_00000038,0,0x3f4ccccd,DAT_005ab2a0 == 0);
  fVar5 = (float)(unaff_ESI[0x22] * 4 + -0x5a);
  if (_DAT_004c7084 <= fVar5) {
    if (_DAT_004c73ac < fVar5) {
      pbVar1 = (byte *)(*(int *)(unaff_ESI[5] + 0x54) + 0x21);
      *pbVar1 = *pbVar1 | 1;
      return;
    }
    if (_DAT_004c7134 < fVar5) {
      pbVar1 = (byte *)(*(int *)(unaff_ESI[5] + 0x54) + 0x21);
      *pbVar1 = *pbVar1 | 1;
      return;
    }
  }
  return;
}


