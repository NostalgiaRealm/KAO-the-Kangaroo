// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004010c8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00486f50(undefined4 param_1,float *param_2,float *param_3,float param_4)

{
  float fVar1;
  float fVar2;
  int iVar3;
  int iVar4;
  float fVar5;
  float *pfVar6;
  float10 fVar7;
  float fStack_854;
  float fStack_850;
  float fStack_84c;
  float fStack_848;
  float fStack_844;
  float fStack_840;
  float fStack_83c;
  float fStack_838;
  float fStack_834;
  float fStack_830;
  float fStack_82c;
  float fStack_828;
  float fStack_824;
  float fStack_820;
  float fStack_81c;
  int iStack_818;
  int iStack_814;
  float fStack_80c;
  float fStack_808;
  float fStack_804;
  float afStack_800 [512];
  
  fVar7 = (float10)thunk_FUN_004991f0();
  fStack_804 = (float)(fVar7 * (float10)_DAT_004c7898 + (float10)_DAT_004c78b8);
  fVar7 = (float10)thunk_FUN_004991f0();
  iStack_814 = 0;
  fVar1 = (float)((fVar7 * (float10)_DAT_004c7248 + (float10)_DAT_004c71f0) * (float10)param_4);
  if (DAT_004dc880 != -1 && -1 < DAT_004dc880 + 1) {
    iStack_818 = 0xff;
    pfVar6 = afStack_800 + 4;
    do {
      iVar3 = iStack_814;
      fVar5 = (float)iStack_814 * fVar1;
      fVar2 = ((float)iStack_814 + (float)_DAT_004c7070) * fVar1;
      fStack_83c = fVar5 * *param_3 + *param_2;
      fStack_838 = fVar5 * param_3[1] + param_2[1];
      fStack_834 = fVar5 * param_3[2] + param_2[2];
      fStack_830 = fVar2 * *param_3 + *param_2;
      fStack_82c = fVar2 * param_3[1] + param_2[1];
      fStack_828 = fVar2 * param_3[2] + param_2[2];
      fStack_808 = (fStack_828 + fStack_834) * _DAT_004c714c;
      fStack_80c = (fStack_82c + fStack_838) * _DAT_004c714c + _DAT_004c707c;
      fStack_848 = fStack_830 - fStack_83c;
      fStack_844 = fStack_82c - fStack_838;
      fStack_840 = fStack_828 - fStack_834;
      fVar5 = (fStack_830 + fStack_83c) * _DAT_004c714c - fStack_83c;
      fStack_854 = fStack_840 * (fStack_80c - fStack_838) - (fStack_808 - fStack_834) * fStack_844;
      fStack_850 = (fStack_808 - fStack_834) * fStack_848 - fStack_840 * fVar5;
      fStack_84c = fVar5 * fStack_844 - fStack_848 * (fStack_80c - fStack_838);
      fVar7 = (float10)thunk_FUN_0040b190(&fStack_854);
      if (fVar7 <= (float10)_DAT_004c7084) {
        fVar7 = (float10)fStack_84c;
      }
      else {
        fStack_854 = (float)((float10)fStack_854 * ((float10)_DAT_004c707c / fVar7));
        fVar7 = ((float10)_DAT_004c707c / fVar7) * (float10)fStack_84c;
      }
      fStack_824 = fStack_854 * _DAT_004c7118 + fStack_83c;
      fStack_81c = (float)(fVar7 * (float10)_DAT_004c7118) + fStack_834;
      pfVar6[-4] = fStack_824;
      fStack_848 = fStack_83c - fStack_854 * _DAT_004c7118;
      pfVar6[-3] = fStack_838;
      pfVar6[-2] = fStack_81c;
      fStack_840 = fStack_834 - (float)(fVar7 * (float10)_DAT_004c7118);
      *pfVar6 = fStack_848;
      pfVar6[1] = fStack_838;
      fStack_844 = fStack_838 - fStack_82c;
      pfVar6[2] = fStack_840;
      fStack_81c = fStack_81c - fStack_828;
      fStack_848 = fStack_848 - fStack_830;
      fStack_840 = fStack_840 - fStack_828;
      fStack_854 = fStack_840 * fStack_844 - fStack_81c * fStack_844;
      fStack_850 = fStack_81c * fStack_848 - fStack_840 * (fStack_824 - fStack_830);
      fStack_84c = (fStack_824 - fStack_830) * fStack_844 - fStack_848 * fStack_844;
      fStack_820 = fStack_844;
      fVar7 = (float10)thunk_FUN_0040b190(&fStack_854);
      if (fVar7 <= (float10)_DAT_004c7084) {
        fVar7 = (float10)fStack_84c;
      }
      else {
        fVar7 = (float10)_DAT_004c707c / fVar7;
        fStack_854 = (float)((float10)fStack_854 * fVar7);
        fStack_850 = (float)((float10)fStack_850 * fVar7);
        fVar7 = fVar7 * (float10)fStack_84c;
      }
      fStack_854 = fStack_854 * _DAT_004c7118;
      fStack_850 = fStack_850 * _DAT_004c7118;
      fStack_84c = (float)(fVar7 * (float10)_DAT_004c7118);
      fStack_824 = fStack_854 + fStack_83c;
      fStack_820 = fStack_850 + fStack_838;
      fStack_81c = fStack_84c + fStack_834;
      thunk_FUN_00428020(&fStack_848,&fStack_83c,&fStack_854);
      iVar4 = DAT_004dc880 + iVar3;
      afStack_800[iVar4 * 8 + 8] = fStack_824;
      afStack_800[iVar4 * 8 + 9] = fStack_820;
      afStack_800[iVar4 * 8 + 10] = fStack_81c;
      iVar4 = DAT_004dc880 + iVar3;
      afStack_800[iVar4 * 8 + 0xc] = fStack_848;
      afStack_800[iVar4 * 8 + 0xd] = fStack_844;
      afStack_800[iVar4 * 8 + 0xe] = fStack_840;
      iVar4 = __ftol();
      fVar5 = (float)(iVar4 << 0x18 | 0xffffff);
      pfVar6[-1] = fVar5;
      pfVar6[3] = fVar5;
      afStack_800[(DAT_004dc880 + iVar3) * 8 + 0xb] = fVar5;
      afStack_800[(DAT_004dc880 + iVar3) * 8 + 0xf] = fVar5;
      iStack_814 = iVar3 + 1;
      iStack_818 = iStack_818 + -0x14;
      pfVar6 = pfVar6 + 8;
    } while (iStack_814 < DAT_004dc880 + 1);
  }
  thunk_FUN_00496940(param_1,afStack_800);
  return;
}


