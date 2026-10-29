// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402bda

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00477270(int param_1)

{
  float fVar1;
  code *pcVar2;
  bool bVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  int iVar7;
  uint uVar8;
  undefined4 *puVar9;
  float *pfVar10;
  float *pfVar11;
  float10 fVar12;
  
  if (100 < param_1) {
    param_1 = 100;
  }
  DAT_005a95b4 = DAT_005a95b4 + param_1;
  if (DAT_005a95b4 < 4) {
    return;
  }
  DAT_0057fde4 = 0;
  puVar9 = &DAT_0057f1c8;
  for (iVar7 = 0x300; iVar7 != 0; iVar7 = iVar7 + -1) {
    *puVar9 = 0;
    puVar9 = puVar9 + 1;
  }
  puVar9 = &DAT_0057e5c4;
  for (iVar7 = 0x300; iVar7 != 0; iVar7 = iVar7 + -1) {
    *puVar9 = 0;
    puVar9 = puVar9 + 1;
  }
  iVar7 = 0;
  if (-1 < DAT_005ab27c) {
    puVar9 = &DAT_0058d5b4;
    do {
      pcVar2 = (code *)*puVar9;
      if (((((pcVar2 == thunk_FUN_0047ef60) || (pcVar2 == (code *)&DAT_0040267b)) ||
           (pcVar2 == thunk_FUN_0047f660)) ||
          ((pcVar2 == (code *)&DAT_004021b7 || (pcVar2 == (code *)&DAT_00401375)))) ||
         (pcVar2 == (code *)&DAT_00403125)) {
        bVar3 = true;
      }
      else {
        bVar3 = false;
      }
      if ((((puVar9[0x30] != 0) && (puVar9[3] != 0)) && ((DAT_005581d8 == 0 || (bVar3)))) &&
         ((puVar9[0x2e] != 0 || ((&DAT_005b4c20)[puVar9[0x17] * 0x14] != 0)))) {
        (*(code *)puVar9[1])(puVar9 + -3);
      }
      iVar7 = iVar7 + 1;
      puVar9 = puVar9 + 0x38;
    } while (iVar7 <= DAT_005ab27c);
  }
  pfVar11 = (float *)&DAT_0057d7a8;
  do {
    fVar12 = (float10)thunk_FUN_004991f0();
    pfVar10 = pfVar11 + 1;
    *pfVar11 = (float)(fVar12 * (float10)_DAT_004c71d0 - (float10)_DAT_004c7874);
    pfVar11 = pfVar10;
  } while ((int)pfVar10 < 0x57d8a8);
  pfVar11 = (float *)&DAT_0057d8a8;
  do {
    fVar12 = (float10)thunk_FUN_004991f0();
    pfVar10 = pfVar11 + 1;
    *pfVar11 = (float)(fVar12 * (float10)_DAT_004c71f0 - (float10)_DAT_004c74f4);
    pfVar11 = pfVar10;
  } while ((int)pfVar10 < 0x57d9a8);
  uVar8 = 0;
  if (DAT_0057fde4 != 0) {
    fVar5 = 0.0;
    fVar6 = 0.0;
    fVar1 = 0.0;
    iVar7 = 0;
    fVar4 = _DAT_004c7084;
    do {
      if ((&DAT_0058d5c0)[(&DAT_0058d1a8)[uVar8] * 0x38] != 0) {
        fVar4 = fVar4 + (float)(&DAT_005a95bc)[uVar8];
        fVar6 = fVar6 + (*(float *)((int)&DAT_0057e5c4 + iVar7) +
                        *(float *)((int)&DAT_0057f1c8 + iVar7)) * _DAT_004c714c;
        fVar1 = fVar1 + (*(float *)((int)&DAT_0057f1cc + iVar7) +
                        *(float *)((int)&DAT_0057e5c8 + iVar7)) * _DAT_004c714c;
        fVar5 = fVar5 + (*(float *)((int)&DAT_0057f1d0 + iVar7) +
                        *(float *)((int)&DAT_0057e5cc + iVar7)) * _DAT_004c714c;
      }
      uVar8 = uVar8 + 1;
      iVar7 = iVar7 + 0xc;
    } while (uVar8 < DAT_0057fde4);
    if (0 < (int)uVar8) {
      _DAT_0057fde0 = (float)_DAT_004c7070 / (float)(int)uVar8;
      _DAT_0057fdd8 = fVar6 * _DAT_0057fde0;
      _DAT_0057fddc = fVar1 * _DAT_0057fde0;
      _DAT_0057fde0 = fVar5 * _DAT_0057fde0;
      DAT_0058cbf0 = fVar4 / (float)DAT_0057fde4;
      if ((DAT_0058cbf0 < _DAT_004c74f0) && (_DAT_004c74f4 < DAT_0058cbf0)) {
        DAT_0058cbf0 = 256.0;
      }
      goto LAB_004774f2;
    }
  }
  DAT_0058cbf0 = 0.0;
LAB_004774f2:
  thunk_FUN_0049ea50(DAT_004dc864,&DAT_0057fdd8,DAT_0058cbf0 * (float)_DAT_004c73b8,
                     DAT_0058cbf0 * (float)_DAT_004c7060,0);
  DAT_005a95b4 = DAT_005a95b4 & 3;
  return;
}


