// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0048abf0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048abf0(undefined4 param_1,float *param_2,float *param_3)

{
  float *pfVar1;
  int iVar2;
  float10 fVar3;
  float local_854;
  float local_850;
  float local_84c;
  float local_848;
  float local_844;
  float local_840;
  float local_83c;
  float local_838;
  float local_834;
  float local_830;
  float local_82c;
  float local_828;
  float local_824;
  float local_820;
  float local_81c;
  float local_818;
  float local_814;
  float local_810;
  float local_80c;
  float local_808;
  float local_804;
  float local_800;
  float local_7fc;
  float local_7f8;
  float local_7f4 [5];
  float local_7e0;
  float local_7dc;
  float local_7d8;
  float local_7d0;
  float local_7cc;
  float local_7c8;
  float local_7c0;
  float local_7bc;
  float local_7b8;
  float local_7b0;
  float local_7ac;
  float local_7a8;
  float local_7a0;
  float local_79c;
  float local_798;
  float local_790;
  float local_78c;
  float local_788;
  
  local_830 = *param_2;
  local_82c = param_2[1];
  local_80c = *param_3;
  local_828 = param_2[2];
  local_808 = param_3[1];
  local_804 = param_3[2];
  local_810 = (local_804 + local_828) * _DAT_004c714c;
  local_814 = (local_808 + local_82c) * _DAT_004c714c + _DAT_004c707c;
  local_854 = local_80c - local_830;
  local_850 = local_808 - local_82c;
  local_84c = local_804 - local_828;
  local_848 = (local_80c + local_830) * _DAT_004c714c - local_830;
  local_844 = local_814 - local_82c;
  local_840 = local_810 - local_828;
  local_83c = local_84c * local_844 - local_840 * local_850;
  local_838 = local_840 * local_854 - local_84c * local_848;
  local_834 = local_848 * local_850 - local_854 * local_844;
  fVar3 = (float10)thunk_FUN_0040b190(&local_83c);
  if (fVar3 <= (float10)_DAT_004c7084) {
    fVar3 = (float10)local_834;
  }
  else {
    local_83c = (float)((float10)local_83c * ((float10)_DAT_004c707c / fVar3));
    fVar3 = ((float10)_DAT_004c707c / fVar3) * (float10)local_834;
  }
  local_7fc = local_82c;
  local_7f4[2] = local_82c;
  local_800 = local_83c * _DAT_004c74f8 + local_830;
  local_7f8 = (float)(fVar3 * (float10)_DAT_004c74f8) + local_828;
  local_7f4[1] = local_830 - local_83c * _DAT_004c74f8;
  local_7f4[3] = local_828 - (float)(fVar3 * (float10)_DAT_004c74f8);
  local_818 = *param_3 - *param_2;
  local_814 = param_3[1] - param_2[1];
  local_810 = param_3[2] - param_2[2];
  local_7e0 = local_818 + local_800;
  local_820 = local_814 + local_82c;
  local_7d8 = local_810 + local_7f8;
  local_824 = local_818 + local_7f4[1];
  local_81c = local_810 + local_7f4[3];
  local_848 = local_800 - local_80c;
  local_850 = local_82c - local_808;
  local_840 = local_7f8 - local_804;
  local_854 = local_7f4[1] - local_80c;
  local_84c = local_7f4[3] - local_804;
  local_83c = local_84c * local_850 - local_840 * local_850;
  local_838 = local_840 * local_854 - local_84c * local_848;
  local_834 = local_848 * local_850 - local_854 * local_850;
  local_844 = local_850;
  local_7dc = local_820;
  local_7d0 = local_824;
  local_7cc = local_820;
  local_7c8 = local_81c;
  fVar3 = (float10)thunk_FUN_0040b190(&local_83c);
  if ((float10)_DAT_004c7084 < fVar3) {
    fVar3 = (float10)_DAT_004c707c / fVar3;
    local_83c = (float)((float10)local_83c * fVar3);
    local_838 = (float)((float10)local_838 * fVar3);
    local_834 = (float)((float10)local_834 * fVar3);
  }
  thunk_FUN_00478ef0(&local_83c,&local_83c,0x40800000);
  thunk_FUN_00478eb0(&local_848,&local_830,&local_83c);
  thunk_FUN_00428020(&local_854,&local_830,&local_83c);
  local_7c0 = local_848;
  local_7bc = local_844;
  local_7b8 = local_840;
  local_7b0 = local_854;
  local_7ac = local_850;
  local_7a8 = local_84c;
  thunk_FUN_00478eb0(&local_824,&local_848,&local_818);
  local_7a0 = local_824;
  local_79c = local_820;
  local_798 = local_81c;
  thunk_FUN_00478eb0(&local_824,&local_854,&local_818);
  local_78c = local_820;
  local_788 = local_81c;
  local_790 = local_824;
  pfVar1 = local_7f4;
  iVar2 = 8;
  do {
    *pfVar1 = -NAN;
    pfVar1 = pfVar1 + 4;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  thunk_FUN_00496940(param_1,&local_800);
  return;
}


