// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004018f2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0042a550(int *param_1)

{
  float fVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  float *pfVar6;
  int iVar7;
  float *pfVar8;
  float afStack_128 [19];
  undefined4 uStack_dc;
  int iStack_d8;
  float *pfStack_d4;
  undefined2 *puStack_d0;
  int iStack_cc;
  float *pfStack_c8;
  int iStack_c4;
  int iStack_c0;
  uint uStack_ac;
  float fStack_a8;
  float fStack_a4;
  float fStack_a0;
  float fStack_9c;
  float fStack_98;
  float fStack_94;
  float fStack_90;
  float fStack_8c;
  float fStack_88;
  int iStack_84;
  undefined2 uStack_80;
  undefined2 uStack_7e;
  undefined2 uStack_7c;
  int iStack_78;
  float fStack_74;
  float fStack_70;
  float afStack_68 [4];
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  
  iVar4 = *param_1;
  uStack_ac = *(uint *)(param_1[0xba] + 0xc);
  if (8 < uStack_ac) {
    uStack_ac = 8;
  }
  iStack_84 = 0;
  if (0 < (int)uStack_ac) {
    piVar5 = param_1 + 0x127;
    iStack_78 = iVar4;
    do {
      iVar7 = iStack_84;
      if (((param_1[0x12f] == 0) || (-1 < *(int *)(iVar4 + 0x6c))) || (*(int *)(iVar4 + 0x60) == 0))
      {
        pfStack_c8 = (float *)*piVar5;
        if (pfStack_c8 != (float *)0xffffffff) {
          iStack_c0 = 1;
          iStack_c4 = 1;
          iStack_cc = 0x42a849;
          thunk_FUN_00479300();
          *piVar5 = -1;
        }
      }
      else {
        iStack_d8 = param_1[0xba];
        puVar2 = (undefined2 *)
                 ((*(int *)(iStack_d8 + 8) + iStack_84) * 0x10 + *(int *)(iStack_d8 + 0x1c));
        uStack_80 = *puVar2;
        uStack_7e = puVar2[2];
        uStack_7c = puVar2[4];
        iStack_c4 = param_1[0xbc];
        iStack_c0 = iVar4 + 0x144;
        pfStack_c8 = (float *)param_1[(param_1[0xbb] + 1) * 6];
        puStack_d0 = &uStack_80;
        iStack_cc = 3;
        pfStack_d4 = &fStack_a8;
        uStack_dc = 0x42a618;
        thunk_FUN_00416440();
        fStack_74 = fStack_90 - fStack_a8;
        fStack_70 = fStack_8c - fStack_a4;
        fStack_44 = fStack_70 * (fStack_94 - fStack_a0) -
                    (fStack_88 - fStack_a0) * (fStack_98 - fStack_a4);
        fStack_40 = (fStack_88 - fStack_a0) * (fStack_9c - fStack_a8) -
                    (fStack_94 - fStack_a0) * fStack_74;
        fStack_3c = (fStack_98 - fStack_a4) * fStack_74 - fStack_70 * (fStack_9c - fStack_a8);
        fVar1 = SQRT(fStack_44 * fStack_44 + fStack_40 * fStack_40 + fStack_3c * fStack_3c);
        if (_DAT_004c7084 < fVar1) {
          fVar1 = _DAT_004c707c / fVar1;
          fStack_44 = fStack_44 * fVar1;
          fStack_40 = fStack_40 * fVar1;
          fStack_3c = fStack_3c * fVar1;
        }
        iStack_2c = param_1[0x11e];
        iVar3 = *piVar5;
        iStack_34 = param_1[0x11c];
        iStack_30 = param_1[0x11d];
        iStack_28 = param_1[0x11f];
        iStack_24 = param_1[0x120];
        fStack_a8 = fStack_90 + fStack_9c + fStack_a8;
        iStack_c0 = 1;
        fStack_a4 = fStack_8c + fStack_98 + fStack_a4;
        fStack_a0 = fStack_88 + fStack_94 + fStack_a0;
        afStack_68[0] = fStack_a8 * _DAT_004c7138;
        afStack_68[1] = fStack_a4 * _DAT_004c7138;
        afStack_68[2] = fStack_a0 * _DAT_004c7138;
        afStack_68[3] = afStack_68[0] + (float)param_1[0x121];
        fStack_58 = afStack_68[1] + (float)param_1[0x122];
        fStack_54 = afStack_68[2] + (float)param_1[0x123];
        fStack_50 = afStack_68[0] + (float)param_1[0x124];
        fStack_4c = afStack_68[1] + (float)param_1[0x125];
        fStack_48 = afStack_68[2] + (float)param_1[0x126];
        if (iVar3 == -1) {
          iStack_cc = param_1[0x11b];
          pfStack_c8 = afStack_68;
          iStack_c4 = 0;
          puStack_d0 = (undefined2 *)0x42a803;
          iVar3 = thunk_FUN_004764e0();
          *piVar5 = iVar3;
        }
        else {
          pfVar6 = afStack_68;
          pfVar8 = afStack_128;
          for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
            *pfVar8 = *pfVar6;
            pfVar6 = pfVar6 + 1;
            pfVar8 = pfVar8 + 1;
          }
          thunk_FUN_00477190(iVar3);
          iVar7 = iStack_84;
          iVar4 = iStack_78;
        }
      }
      iStack_84 = iVar7 + 1;
      piVar5 = piVar5 + 1;
    } while (iStack_84 < (int)uStack_ac);
  }
  return;
}


