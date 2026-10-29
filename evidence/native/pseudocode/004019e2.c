// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004019e2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004a2670(int param_1,int param_2)

{
  float fVar1;
  float fVar2;
  float *pfVar3;
  uint uVar4;
  uint uVar5;
  float *pfVar6;
  uint *puVar7;
  uint uVar8;
  float10 fVar9;
  float10 fVar10;
  float10 fVar11;
  float10 fVar12;
  float fStack_28;
  float fStack_24;
  uint uStack_20;
  float afStack_10 [4];
  
  uVar4 = 0;
  do {
    uVar5 = 0;
    fVar11 = (float10)_DAT_004c7550;
    pfVar3 = (float *)(uVar4 * 0x400 + 8 + param_2);
    pfVar6 = (float *)(param_2 + 0x804);
    fVar12 = (float10)_DAT_004c7ec0;
    do {
      fVar9 = (float10)fcos((float10)uVar5 * (float10)_DAT_004c7ebc);
      fVar10 = (float10)fsin((float10)(float)((float10)uVar5 * (float10)_DAT_004c7ebc));
      pfVar3[-2] = (float)(fVar9 * (float10)_DAT_004c7eb0 - fVar10 * (float10)_DAT_004c7eb0);
      pfVar3[-1] = (float)(((float10)_DAT_0055ad24 + (float10)uVar4 * fVar11 * fVar12) -
                          (float10)_DAT_004c7ea0);
      if (uVar4 == 1) {
        pfVar6[-0x100] = _DAT_0055ad24 - (float)_DAT_004c7e90;
      }
      else if (uVar4 == 2) {
        *pfVar6 = _DAT_0055ad24 + (float)_DAT_004c7e90;
      }
      *pfVar3 = (float)((fVar10 + fVar9) * (float10)_DAT_004c7eb0);
      *(undefined1 *)((int)pfVar3 + 0xe) = 0xfa;
      *(undefined1 *)((int)pfVar3 + 0xd) = 0xfa;
      *(undefined1 *)(pfVar3 + 3) = 0xfa;
      if ((uVar4 == 1) || (uVar4 == 2)) {
        *(undefined1 *)((int)pfVar3 + 0xf) = 0xff;
      }
      else {
        *(undefined1 *)((int)pfVar3 + 0xf) = 0;
      }
      uVar5 = uVar5 + 0xb;
      pfVar6 = pfVar6 + 8;
      pfVar3 = pfVar3 + 8;
    } while (uVar5 < 0x160);
    uVar4 = uVar4 + 1;
  } while (uVar4 < 4);
  if (DAT_0055b1bc == 0x800100) {
    fVar1 = (float)_DAT_0055ad20 * (float)_DAT_004c74b0;
  }
  else if (DAT_0055b1bc == 0x8001f4) {
    fVar1 = (float)_DAT_0055ad20 * (float)_DAT_004c7e80;
  }
  else {
    fVar1 = (float)_DAT_0055ad20 * (float)_DAT_004c71f0;
  }
  afStack_10[3] = 2.0;
  afStack_10[2] = 12.6;
  afStack_10[1] = 113.4;
  afStack_10[0] = 126.0;
  uStack_20 = 0;
  do {
    uVar5 = 0;
    fStack_24 = 0.0;
    uVar8 = uStack_20 * 0x20;
    uVar4 = (uStack_20 + 1) * 0x20;
    puVar7 = (uint *)(uStack_20 * 0x600 + 4 + param_1);
    do {
      puVar7[-1] = uVar8 + uVar5;
      *puVar7 = uVar8 + 1 + uVar5;
      puVar7[1] = uVar8 + 0x21 + uVar5;
      puVar7[2] = uVar8 + 0x20 + uVar5;
      if (uVar4 <= *puVar7) {
        *puVar7 = uVar8;
      }
      if ((uStack_20 + 2) * 0x20 <= puVar7[1]) {
        puVar7[1] = uVar4;
      }
      if (DAT_0055b1bc == 0x800200) {
        fVar11 = (float10)fStack_24;
        fVar12 = (float10)fVar1 + (float10)fStack_24;
        fStack_28 = 252.0;
        fVar2 = _DAT_004c7278;
      }
      else if (DAT_0055b1bc == 0x8001f4) {
        fVar11 = (float10)FUN_004b314a();
        if ((float10)_DAT_004c7e70 <= fVar11) {
          fVar11 = (fVar11 - (float10)_DAT_004c7e68) + (float10)_DAT_004c7a84;
          fVar12 = fVar11 + (float10)fVar1;
          fStack_28 = afStack_10[uStack_20 + 1] + (float)_DAT_004c71b0;
          fVar2 = afStack_10[uStack_20] + (float)_DAT_004c71b0;
        }
        else {
          fVar11 = fVar11 + (float10)_DAT_004c7a84;
          fVar12 = fVar11 + (float10)fVar1;
          fStack_28 = afStack_10[uStack_20 + 1];
          fVar2 = afStack_10[uStack_20];
        }
      }
      else {
        fVar11 = (float10)FUN_004b314a();
        if ((float10)_DAT_004c72f0 <= fVar11) {
          fVar11 = fVar11 - (float10)_DAT_004c74f0;
          fStack_28 = 254.0;
          fVar12 = (fVar11 + (float10)fVar1) - (float10)_DAT_004c7180;
          fVar2 = _DAT_004c7e64;
        }
        else {
          fStack_28 = 126.0;
          fVar12 = (fVar11 + (float10)fVar1) - (float10)_DAT_004c7180;
          fVar2 = _DAT_004c7278;
        }
      }
      uVar5 = uVar5 + 1;
      puVar7[3] = (uint)(float)fVar11;
      puVar7[7] = (uint)fVar2;
      puVar7[4] = (uint)(float)fVar12;
      puVar7[8] = (uint)fVar2;
      puVar7[5] = (uint)(float)fVar12;
      puVar7[9] = (uint)fStack_28;
      puVar7[6] = (uint)(float)fVar11;
      fStack_24 = fVar1 + fStack_24;
      puVar7[10] = (uint)fStack_28;
      puVar7 = puVar7 + 0xc;
    } while (uVar5 < 0x20);
    uStack_20 = uStack_20 + 1;
  } while (uStack_20 < 3);
  return;
}


