/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401d0c thunk_FUN_004a2410
 * Signature and identifiers may be inferred. Body: 00401d0c-00401d10
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004a2410(int param_1,int param_2,float param_3)

{
  undefined1 uVar1;
  uint uVar2;
  float *pfVar3;
  float *pfVar4;
  int *piVar5;
  int *piVar6;
  int iVar7;
  int *piVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  float10 fVar13;
  float10 fVar14;
  float10 fVar15;
  float10 fVar16;
  float10 fVar17;
  
  if (DAT_0055b1c4 == 1) {
    fVar13 = (float10)_DAT_0055ad24;
  }
  else {
    fVar13 = (float10)param_3 + (float10)256.0;
  }
  uVar12 = 0;
  uVar9 = 0;
  pfVar3 = (float *)(param_2 + 8);
  do {
    fVar14 = (float10)uVar9;
    uVar10 = 0;
    fVar15 = (float10)fsin(fVar14 * (float10)0.4363323129985824);
    pfVar4 = pfVar3;
    do {
      pfVar3 = pfVar4 + 8;
      pfVar4[-2] = ((float)uVar10 * 146.28572 - 512.0) * 0.5;
      fVar16 = (float10)uVar10;
      fVar17 = (float10)fsin(fVar16 * (float10)0.4363323129985824);
      pfVar4[-1] = (float)((fVar13 * (fVar17 + fVar15) - fVar13) - (float10)64.0);
      *pfVar4 = ((float)uVar9 * 146.28572 - 512.0) * 0.5;
      uVar2 = (uint)DAT_0055ad28 >> 8;
      uVar1 = (undefined1)DAT_0055ad28;
      *(char *)(pfVar4 + 3) = (char)((uint)DAT_0055ad28 >> 0x10);
      *(char *)((int)pfVar4 + 0xd) = (char)uVar2;
      *(undefined1 *)((int)pfVar4 + 0xe) = uVar1;
      *(undefined1 *)((int)pfVar4 + 0xf) = 0xff;
      uVar10 = uVar10 + 1;
      pfVar4[4] = (float)((float10)_DAT_0055ad20 * fVar16 * (float10)256.0 *
                         (float10)0.14285714285714285);
      pfVar4[5] = (float)((float10)_DAT_0055ad20 * fVar14 * (float10)256.0 *
                         (float10)0.14285714285714285);
      pfVar4[4] = (float)((float10)_DAT_0055ad20 * fVar16 * (float10)256.0 *
                         (float10)0.14285714285714285);
      pfVar4[5] = (float)((float10)_DAT_0055ad20 * fVar14 * (float10)256.0 *
                         (float10)0.14285714285714285);
      pfVar4 = pfVar3;
    } while (uVar10 < 8);
    uVar9 = uVar9 + 1;
  } while (uVar9 < 8);
  piVar8 = (int *)(param_2 + 0x1c);
  piVar5 = (int *)(param_1 + 8);
  do {
    iVar7 = uVar12 + 9;
    iVar11 = 7;
    piVar6 = piVar8;
    do {
      piVar5[-2] = iVar7 + -9;
      piVar5[-1] = iVar7 + -8;
      *piVar5 = iVar7;
      piVar5[1] = iVar7 + -1;
      iVar7 = iVar7 + 8;
      piVar5[2] = piVar6[-1];
      piVar5[6] = *piVar6;
      piVar5[3] = piVar6[7];
      piVar5[7] = piVar6[8];
      piVar5[4] = piVar6[0x47];
      piVar5[8] = piVar6[0x48];
      piVar5[5] = piVar6[0x3f];
      piVar5[9] = piVar6[0x40];
      piVar5 = piVar5 + 0xc;
      iVar11 = iVar11 + -1;
      piVar6 = piVar6 + 0x40;
    } while (iVar11 != 0);
    uVar12 = uVar12 + 1;
    piVar8 = piVar8 + 8;
  } while (uVar12 < 7);
  return;
}

