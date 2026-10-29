// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401fc3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0048abf0(undefined4 param_1,float *param_2,float *param_3)

{
  float *pfVar1;
  int iVar2;
  float10 fVar3;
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
  float fStack_818;
  float fStack_814;
  float fStack_810;
  float fStack_80c;
  float fStack_808;
  float fStack_804;
  float fStack_800;
  float fStack_7fc;
  float fStack_7f8;
  float afStack_7f4 [5];
  float fStack_7e0;
  float fStack_7dc;
  float fStack_7d8;
  float fStack_7d0;
  float fStack_7cc;
  float fStack_7c8;
  float fStack_7c0;
  float fStack_7bc;
  float fStack_7b8;
  float fStack_7b0;
  float fStack_7ac;
  float fStack_7a8;
  float fStack_7a0;
  float fStack_79c;
  float fStack_798;
  float fStack_790;
  float fStack_78c;
  float fStack_788;
  
  fStack_830 = *param_2;
  fStack_82c = param_2[1];
  fStack_80c = *param_3;
  fStack_828 = param_2[2];
  fStack_808 = param_3[1];
  fStack_804 = param_3[2];
  fStack_810 = (fStack_804 + fStack_828) * _DAT_004c714c;
  fStack_814 = (fStack_808 + fStack_82c) * _DAT_004c714c + _DAT_004c707c;
  fStack_854 = fStack_80c - fStack_830;
  fStack_850 = fStack_808 - fStack_82c;
  fStack_84c = fStack_804 - fStack_828;
  fStack_848 = (fStack_80c + fStack_830) * _DAT_004c714c - fStack_830;
  fStack_844 = fStack_814 - fStack_82c;
  fStack_840 = fStack_810 - fStack_828;
  fStack_83c = fStack_84c * fStack_844 - fStack_840 * fStack_850;
  fStack_838 = fStack_840 * fStack_854 - fStack_84c * fStack_848;
  fStack_834 = fStack_848 * fStack_850 - fStack_854 * fStack_844;
  fVar3 = (float10)thunk_FUN_0040b190(&fStack_83c);
  if (fVar3 <= (float10)_DAT_004c7084) {
    fVar3 = (float10)fStack_834;
  }
  else {
    fStack_83c = (float)((float10)fStack_83c * ((float10)_DAT_004c707c / fVar3));
    fVar3 = ((float10)_DAT_004c707c / fVar3) * (float10)fStack_834;
  }
  fStack_7fc = fStack_82c;
  afStack_7f4[2] = fStack_82c;
  fStack_800 = fStack_83c * _DAT_004c74f8 + fStack_830;
  fStack_7f8 = (float)(fVar3 * (float10)_DAT_004c74f8) + fStack_828;
  afStack_7f4[1] = fStack_830 - fStack_83c * _DAT_004c74f8;
  afStack_7f4[3] = fStack_828 - (float)(fVar3 * (float10)_DAT_004c74f8);
  fStack_818 = *param_3 - *param_2;
  fStack_814 = param_3[1] - param_2[1];
  fStack_810 = param_3[2] - param_2[2];
  fStack_7e0 = fStack_818 + fStack_800;
  fStack_820 = fStack_814 + fStack_82c;
  fStack_7d8 = fStack_810 + fStack_7f8;
  fStack_824 = fStack_818 + afStack_7f4[1];
  fStack_81c = fStack_810 + afStack_7f4[3];
  fStack_848 = fStack_800 - fStack_80c;
  fStack_850 = fStack_82c - fStack_808;
  fStack_840 = fStack_7f8 - fStack_804;
  fStack_854 = afStack_7f4[1] - fStack_80c;
  fStack_84c = afStack_7f4[3] - fStack_804;
  fStack_83c = fStack_84c * fStack_850 - fStack_840 * fStack_850;
  fStack_838 = fStack_840 * fStack_854 - fStack_84c * fStack_848;
  fStack_834 = fStack_848 * fStack_850 - fStack_854 * fStack_850;
  fStack_844 = fStack_850;
  fStack_7dc = fStack_820;
  fStack_7d0 = fStack_824;
  fStack_7cc = fStack_820;
  fStack_7c8 = fStack_81c;
  fVar3 = (float10)thunk_FUN_0040b190(&fStack_83c);
  if ((float10)_DAT_004c7084 < fVar3) {
    fVar3 = (float10)_DAT_004c707c / fVar3;
    fStack_83c = (float)((float10)fStack_83c * fVar3);
    fStack_838 = (float)((float10)fStack_838 * fVar3);
    fStack_834 = (float)((float10)fStack_834 * fVar3);
  }
  thunk_FUN_00478ef0(&fStack_83c,&fStack_83c,0x40800000);
  thunk_FUN_00478eb0(&fStack_848,&fStack_830,&fStack_83c);
  thunk_FUN_00428020(&fStack_854,&fStack_830,&fStack_83c);
  fStack_7c0 = fStack_848;
  fStack_7bc = fStack_844;
  fStack_7b8 = fStack_840;
  fStack_7b0 = fStack_854;
  fStack_7ac = fStack_850;
  fStack_7a8 = fStack_84c;
  thunk_FUN_00478eb0(&fStack_824,&fStack_848,&fStack_818);
  fStack_7a0 = fStack_824;
  fStack_79c = fStack_820;
  fStack_798 = fStack_81c;
  thunk_FUN_00478eb0(&fStack_824,&fStack_854,&fStack_818);
  fStack_78c = fStack_820;
  fStack_788 = fStack_81c;
  fStack_790 = fStack_824;
  pfVar1 = afStack_7f4;
  iVar2 = 8;
  do {
    *pfVar1 = -NAN;
    pfVar1 = pfVar1 + 4;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  thunk_FUN_00496940(param_1,&fStack_800);
  return;
}


