/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402bda thunk_FUN_00477270
 * Signature and identifiers may be inferred. Body: 00402bda-00402bde
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00477270(int param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  code *pcVar4;
  float fVar5;
  bool bVar6;
  int iVar7;
  uint uVar8;
  int *piVar9;
  float *pfVar10;
  float *pfVar11;
  undefined4 *puVar12;
  float10 fVar13;
  
  if (100 < param_1) {
    param_1 = 100;
  }
  DAT_005a95b4 = DAT_005a95b4 + param_1;
  if (DAT_005a95b4 < 4) {
    return;
  }
  DAT_0057fde4 = 0;
  puVar12 = &DAT_0057f1c8;
  for (iVar7 = 0x300; iVar7 != 0; iVar7 = iVar7 + -1) {
    *puVar12 = 0;
    puVar12 = puVar12 + 1;
  }
  puVar12 = &DAT_0057e5c4;
  for (iVar7 = 0x300; iVar7 != 0; iVar7 = iVar7 + -1) {
    *puVar12 = 0;
    puVar12 = puVar12 + 1;
  }
  iVar7 = 0;
  if (-1 < DAT_005ab27c) {
    piVar9 = &DAT_0058d5b4;
    do {
      pcVar4 = (code *)*piVar9;
      if (((((pcVar4 == thunk_FUN_0047ef60) || (pcVar4 == thunk_FUN_0048bdc0)) ||
           (pcVar4 == thunk_FUN_0047f660)) ||
          ((pcVar4 == thunk_FUN_004821f0 || (pcVar4 == thunk_FUN_00482ad0)))) ||
         (pcVar4 == thunk_FUN_00480ba0)) {
        bVar6 = true;
      }
      else {
        bVar6 = false;
      }
      if ((((piVar9[0x30] != 0) && (piVar9[3] != 0)) && ((DAT_005581d8 == 0 || (bVar6)))) &&
         ((piVar9[0x2e] != 0 || ((&DAT_005b4c20)[piVar9[0x17] * 0x14] != 0)))) {
        (*(code *)piVar9[1])(piVar9 + -3);
      }
      iVar7 = iVar7 + 1;
      piVar9 = piVar9 + 0x38;
    } while (iVar7 <= DAT_005ab27c);
  }
  pfVar11 = (float *)&DAT_0057d7a8;
  do {
    fVar13 = (float10)thunk_FUN_004991f0();
    pfVar10 = pfVar11 + 1;
    *pfVar11 = (float)(fVar13 * (float10)45.0 - (float10)25.0);
    pfVar11 = pfVar10;
  } while ((int)pfVar10 < 0x57d8a8);
  pfVar11 = (float *)&DAT_0057d8a8;
  do {
    fVar13 = (float10)thunk_FUN_004991f0();
    pfVar10 = pfVar11 + 1;
    *pfVar11 = (float)(fVar13 * (float10)16.0 - (float10)8.0);
    pfVar11 = pfVar10;
  } while ((int)pfVar10 < 0x57d9a8);
  uVar8 = 0;
  if (DAT_0057fde4 != 0) {
    fVar1 = 0.0;
    fVar2 = 0.0;
    fVar5 = 0.0;
    fVar3 = 0.0;
    iVar7 = 0;
    do {
      if ((&DAT_0058d5c0)[(&DAT_0058d1a8)[uVar8] * 0x38] != 0) {
        fVar5 = fVar5 + (float)(&DAT_005a95bc)[uVar8];
        fVar2 = fVar2 + (*(float *)((int)&DAT_0057e5c4 + iVar7) +
                        *(float *)((int)&DAT_0057f1c8 + iVar7)) * 0.5;
        fVar3 = fVar3 + (*(float *)((int)&DAT_0057f1cc + iVar7) +
                        *(float *)((int)&DAT_0057e5c8 + iVar7)) * 0.5;
        fVar1 = fVar1 + (*(float *)((int)&DAT_0057f1d0 + iVar7) +
                        *(float *)((int)&DAT_0057e5cc + iVar7)) * 0.5;
      }
      uVar8 = uVar8 + 1;
      iVar7 = iVar7 + 0xc;
    } while (uVar8 < DAT_0057fde4);
    if (0 < (int)uVar8) {
      _DAT_0057fde0 = 1.0 / (float)(int)uVar8;
      _DAT_0057fdd8 = fVar2 * _DAT_0057fde0;
      _DAT_0057fddc = fVar3 * _DAT_0057fde0;
      _DAT_0057fde0 = fVar1 * _DAT_0057fde0;
      DAT_0058cbf0 = fVar5 / (float)DAT_0057fde4;
      if ((DAT_0058cbf0 < 256.0) && (8.0 < DAT_0058cbf0)) {
        DAT_0058cbf0 = 256.0;
      }
      goto LAB_004774f2;
    }
  }
  DAT_0058cbf0 = 0.0;
LAB_004774f2:
  thunk_FUN_0049ea50(DAT_004dc864,&DAT_0057fdd8,DAT_0058cbf0 * 0.4,DAT_0058cbf0 * 2.5,0);
  DAT_005a95b4 = DAT_005a95b4 & 3;
  return;
}

