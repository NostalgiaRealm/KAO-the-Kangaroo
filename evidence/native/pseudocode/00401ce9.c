// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401ce9

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00487d20(undefined4 param_1,float *param_2,float *param_3,float param_4,int param_5,
                       float param_6)

{
  float fVar1;
  float fVar2;
  int iVar3;
  float fVar4;
  undefined1 uVar5;
  undefined4 uVar6;
  float *pfVar7;
  int iVar8;
  float fVar9;
  uint uVar10;
  float *pfVar11;
  float *pfVar12;
  uint uVar13;
  float *pfStack_888;
  int *piStack_884;
  float fStack_874;
  float fStack_870;
  float fStack_86c;
  float fStack_868;
  float fStack_864;
  float fStack_860;
  float fStack_85c;
  float fStack_858;
  int iStack_854;
  int iStack_850;
  float fStack_84c;
  float fStack_848;
  float fStack_844;
  float fStack_83c;
  float fStack_838;
  float fStack_834;
  float fStack_82c;
  float fStack_828;
  float fStack_824;
  float fStack_81c;
  float fStack_818;
  float fStack_814;
  float fStack_80c;
  float fStack_808;
  float fStack_804;
  float afStack_800 [512];
  
  (*DAT_005ccdd0)(&iStack_850,&iStack_854);
  fStack_85c = 0.0;
  uVar13 = DAT_004dc884;
  if (DAT_004dc884 != 0xffffffff && -1 < (int)(DAT_004dc884 + 1)) {
    piStack_884 = &DAT_005ab07c;
    pfVar12 = afStack_800;
    pfStack_888 = param_2;
    do {
      fVar4 = fStack_85c;
      fStack_874 = (*pfStack_888 - *param_3) * param_4 + *param_3;
      fStack_870 = ((pfStack_888[1] + _DAT_004c74f8) - param_3[1]) * param_4 + param_3[1];
      fStack_86c = (pfStack_888[2] - param_3[2]) * param_4 + param_3[2];
      fStack_868 = fStack_874 - ((pfStack_888[3] - *param_3) * param_4 + *param_3);
      fStack_864 = fStack_870 -
                   (((pfStack_888[4] + _DAT_004c74f8) - param_3[1]) * param_4 + param_3[1]);
      fStack_860 = fStack_86c - ((pfStack_888[5] - param_3[2]) * param_4 + param_3[2]);
      fVar9 = fStack_868 * fStack_868 + fStack_860 * fStack_860;
      if (SQRT(fStack_864 * fStack_864 + fVar9) <= (float)_DAT_004c7470) {
        *pfVar12 = *param_3;
        pfVar12[1] = param_3[1];
        pfVar12[2] = param_3[2];
        pfVar12[4] = *param_3;
        fVar9 = param_3[2];
        pfVar12[5] = param_3[1];
        pfVar12[6] = fVar9;
      }
      else {
        thunk_FUN_0042cad0(&fStack_84c);
        fStack_858 = (float)(DAT_004dc884 - (int)fVar4);
        thunk_FUN_0042ce10(&fStack_84c,
                           ((float)(int)fStack_858 * (float)_DAT_004c7550 + (float)_DAT_004c7350) *
                           param_6);
        fpatan((float10)fStack_864,SQRT((float10)fVar9));
        uVar6 = __ftol();
        thunk_FUN_0042d0c0(&fStack_84c,uVar6);
        fpatan((float10)fStack_868,(float10)fStack_860);
        uVar6 = __ftol();
        thunk_FUN_0042d230(&fStack_84c,uVar6);
        thunk_FUN_0042cef0(&fStack_84c,&fStack_874);
        uVar13 = DAT_004dc884;
        if (((*piStack_884 == 0) && (iStack_850 == 0x1002)) &&
           ((iStack_854 == 0x4742 ||
            (((iStack_854 == 0x4744 || (iStack_854 == 0x4749)) || (iStack_854 == 0x4750)))))) {
          *pfVar12 = fStack_84c * DAT_004dd620 +
                     fStack_83c * DAT_004dd624 + fStack_82c * DAT_004dd628 + fStack_81c;
          pfVar12[1] = fStack_848 * DAT_004dd620 +
                       fStack_838 * DAT_004dd624 + fStack_828 * DAT_004dd628 + fStack_818;
          pfVar12[2] = fStack_844 * DAT_004dd620 +
                       fStack_834 * DAT_004dd624 + fStack_824 * DAT_004dd628 + fStack_814;
          pfVar12[4] = *pfVar12;
          pfVar12[5] = pfVar12[1];
          pfVar12[6] = pfVar12[2];
        }
        else {
          pfVar7 = &DAT_004dd628;
          pfVar11 = pfVar12 + 2;
          do {
            fVar9 = pfVar7[-2];
            fVar1 = pfVar7[-1];
            fVar2 = *pfVar7;
            pfVar7 = pfVar7 + 3;
            pfVar11[-2] = fVar9 * fStack_84c + fStack_83c * fVar1 + fStack_82c * fVar2 + fStack_81c;
            pfVar11[-1] = fStack_848 * fVar9 + fStack_838 * fVar1 + fStack_828 * fVar2 + fStack_818;
            *pfVar11 = fStack_844 * fVar9 + fStack_834 * fVar1 + fStack_824 * fVar2 + fStack_814;
            pfVar11 = pfVar11 + 4;
          } while (pfVar7 < &DAT_004dd640);
        }
      }
      if ((int)(uVar13 - 0xb) < (int)fVar4) {
        fStack_858 = (float)(uVar13 - (int)fVar4);
        __ftol();
      }
      if ((int)piStack_884 < 0x5ab094) {
        __ftol();
      }
      iVar8 = __ftol();
      fVar9 = (float)(iVar8 << 0x18 | 0xffffff);
      fStack_85c = (float)((int)fVar4 + 1);
      pfVar12[3] = fVar9;
      pfVar12[7] = fVar9;
      piStack_884 = piStack_884 + 1;
      pfStack_888 = pfStack_888 + 3;
      pfVar12 = pfVar12 + 8;
    } while ((int)fStack_85c < (int)(uVar13 + 1));
  }
  if (1 < (int)(uVar13 + 1)) {
    pfVar12 = afStack_800;
    do {
      pfVar11 = pfVar12 + 8;
      fStack_868 = *pfVar12;
      fStack_864 = pfVar12[1];
      fStack_860 = pfVar12[2];
      fStack_80c = pfVar12[4];
      fStack_808 = pfVar12[5];
      fStack_804 = pfVar12[6];
      if ((fStack_804 - fStack_860) * (*pfVar11 - fStack_868) -
          (pfVar12[10] - fStack_860) * (fStack_80c - fStack_868) < _DAT_004c7084) {
        *pfVar12 = *pfVar11;
        pfVar12[1] = pfVar12[9];
        pfVar12[2] = pfVar12[10];
        pfVar12[4] = pfVar12[0xc];
        pfVar12[5] = pfVar12[0xd];
        pfVar12[6] = pfVar12[0xe];
      }
      uVar13 = uVar13 - 1;
      pfVar12 = pfVar11;
    } while (uVar13 != 0);
  }
  thunk_FUN_00496940(param_1,afStack_800);
  uVar13 = 0;
  if (DAT_004dc884 != 0) {
    fStack_85c = (float)param_5;
    iVar8 = 0;
    fStack_858 = fStack_85c + (float)_DAT_004c74a0 / (float)(int)DAT_004dc884;
    do {
      uVar5 = __ftol();
      iVar3 = uVar13 * 2;
      uVar10 = __ftol();
      piStack_884 = (int *)(uVar10 & 0xff);
      thunk_FUN_004968c0(param_1,iVar8,iVar3,uVar5,0xff,uVar13 * 2 + 2,uVar10,0xff,iVar3 + 1,uVar5,0
                         ,0);
      thunk_FUN_004968c0(param_1,iVar8 + 1,uVar13 * 2 + 2,piStack_884,0xff,iVar3 + 3,piStack_884,0,
                         iVar3 + 1,uVar5,0,0);
      uVar13 = uVar13 + 1;
      iVar8 = iVar8 + 2;
    } while (uVar13 < DAT_004dc884);
  }
  return;
}


