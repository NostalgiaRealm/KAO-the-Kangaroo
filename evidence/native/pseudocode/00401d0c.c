// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401d0c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004a2410(int param_1,int param_2,float param_3)

{
  undefined1 uVar1;
  float fVar2;
  float fVar3;
  uint uVar4;
  float *pfVar5;
  float *pfVar6;
  int *piVar7;
  int *piVar8;
  int iVar9;
  int *piVar10;
  uint uVar11;
  uint uVar12;
  int iVar13;
  uint uVar14;
  float10 fVar15;
  float10 fVar16;
  float10 fVar17;
  float10 fVar18;
  float10 fVar19;
  
  if (DAT_0055b1c4 == 1) {
    fVar15 = (float10)_DAT_0055ad24;
  }
  else {
    fVar15 = (float10)param_3 + (float10)_DAT_004c72f0;
  }
  uVar14 = 0;
  uVar11 = 0;
  pfVar5 = (float *)(param_2 + 8);
  do {
    fVar16 = (float10)uVar11;
    uVar12 = 0;
    fVar17 = (float10)fsin(fVar16 * (float10)_DAT_004c7e58);
    fVar2 = (float)uVar11 * _DAT_004c7e54 - _DAT_004c7b24;
    fVar3 = (float)_DAT_004c7108;
    pfVar6 = pfVar5;
    do {
      pfVar5 = pfVar6 + 8;
      pfVar6[-2] = ((float)uVar12 * _DAT_004c7e54 - _DAT_004c7b24) * (float)_DAT_004c7108;
      fVar18 = (float10)uVar12;
      fVar19 = (float10)fsin(fVar18 * (float10)_DAT_004c7e58);
      pfVar6[-1] = (float)((fVar15 * (fVar19 + fVar17) - fVar15) - (float10)_DAT_004c72a0);
      *pfVar6 = fVar2 * fVar3;
      uVar4 = (uint)DAT_0055ad28 >> 8;
      uVar1 = (undefined1)DAT_0055ad28;
      *(char *)(pfVar6 + 3) = (char)((uint)DAT_0055ad28 >> 0x10);
      *(char *)((int)pfVar6 + 0xd) = (char)uVar4;
      *(undefined1 *)((int)pfVar6 + 0xe) = uVar1;
      *(undefined1 *)((int)pfVar6 + 0xf) = 0xff;
      uVar12 = uVar12 + 1;
      pfVar6[4] = (float)((float10)_DAT_0055ad20 * fVar18 * (float10)_DAT_004c72f0 *
                         (float10)_DAT_004c7948);
      pfVar6[5] = (float)((float10)_DAT_0055ad20 * fVar16 * (float10)_DAT_004c72f0 *
                         (float10)_DAT_004c7948);
      pfVar6[4] = (float)((float10)_DAT_0055ad20 * fVar18 * (float10)_DAT_004c72f0 *
                         (float10)_DAT_004c7948);
      pfVar6[5] = (float)((float10)_DAT_0055ad20 * fVar16 * (float10)_DAT_004c72f0 *
                         (float10)_DAT_004c7948);
      pfVar6 = pfVar5;
    } while (uVar12 < 8);
    uVar11 = uVar11 + 1;
  } while (uVar11 < 8);
  piVar10 = (int *)(param_2 + 0x1c);
  piVar7 = (int *)(param_1 + 8);
  do {
    iVar9 = uVar14 + 9;
    iVar13 = 7;
    piVar8 = piVar10;
    do {
      piVar7[-2] = iVar9 + -9;
      piVar7[-1] = iVar9 + -8;
      *piVar7 = iVar9;
      piVar7[1] = iVar9 + -1;
      iVar9 = iVar9 + 8;
      piVar7[2] = piVar8[-1];
      piVar7[6] = *piVar8;
      piVar7[3] = piVar8[7];
      piVar7[7] = piVar8[8];
      piVar7[4] = piVar8[0x47];
      piVar7[8] = piVar8[0x48];
      piVar7[5] = piVar8[0x3f];
      piVar7[9] = piVar8[0x40];
      piVar7 = piVar7 + 0xc;
      iVar13 = iVar13 + -1;
      piVar8 = piVar8 + 0x40;
    } while (iVar13 != 0);
    uVar14 = uVar14 + 1;
    piVar10 = piVar10 + 8;
  } while (uVar14 < 7);
  return;
}


