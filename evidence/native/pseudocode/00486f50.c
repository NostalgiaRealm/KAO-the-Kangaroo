// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00486f50

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00486f50(undefined4 param_1,float *param_2,float *param_3,float param_4)

{
  float fVar1;
  float fVar2;
  int iVar3;
  int iVar4;
  float fVar5;
  float *pfVar6;
  float10 fVar7;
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
  int local_818;
  int local_814;
  float local_80c;
  float local_808;
  float local_804;
  float local_800 [512];
  
  fVar7 = (float10)thunk_FUN_004991f0();
  local_804 = (float)(fVar7 * (float10)_DAT_004c7898 + (float10)_DAT_004c78b8);
  fVar7 = (float10)thunk_FUN_004991f0();
  local_814 = 0;
  fVar1 = (float)((fVar7 * (float10)_DAT_004c7248 + (float10)_DAT_004c71f0) * (float10)param_4);
  if (DAT_004dc880 != -1 && -1 < DAT_004dc880 + 1) {
    local_818 = 0xff;
    pfVar6 = local_800 + 4;
    do {
      iVar3 = local_814;
      fVar5 = (float)local_814 * fVar1;
      fVar2 = ((float)local_814 + (float)_DAT_004c7070) * fVar1;
      local_83c = fVar5 * *param_3 + *param_2;
      local_838 = fVar5 * param_3[1] + param_2[1];
      local_834 = fVar5 * param_3[2] + param_2[2];
      local_830 = fVar2 * *param_3 + *param_2;
      local_82c = fVar2 * param_3[1] + param_2[1];
      local_828 = fVar2 * param_3[2] + param_2[2];
      local_808 = (local_828 + local_834) * _DAT_004c714c;
      local_80c = (local_82c + local_838) * _DAT_004c714c + _DAT_004c707c;
      local_848 = local_830 - local_83c;
      local_844 = local_82c - local_838;
      local_840 = local_828 - local_834;
      fVar5 = (local_830 + local_83c) * _DAT_004c714c - local_83c;
      local_854 = local_840 * (local_80c - local_838) - (local_808 - local_834) * local_844;
      local_850 = (local_808 - local_834) * local_848 - local_840 * fVar5;
      local_84c = fVar5 * local_844 - local_848 * (local_80c - local_838);
      fVar7 = (float10)thunk_FUN_0040b190(&local_854);
      if (fVar7 <= (float10)_DAT_004c7084) {
        fVar7 = (float10)local_84c;
      }
      else {
        local_854 = (float)((float10)local_854 * ((float10)_DAT_004c707c / fVar7));
        fVar7 = ((float10)_DAT_004c707c / fVar7) * (float10)local_84c;
      }
      local_824 = local_854 * _DAT_004c7118 + local_83c;
      local_81c = (float)(fVar7 * (float10)_DAT_004c7118) + local_834;
      pfVar6[-4] = local_824;
      local_848 = local_83c - local_854 * _DAT_004c7118;
      pfVar6[-3] = local_838;
      pfVar6[-2] = local_81c;
      local_840 = local_834 - (float)(fVar7 * (float10)_DAT_004c7118);
      *pfVar6 = local_848;
      pfVar6[1] = local_838;
      local_844 = local_838 - local_82c;
      pfVar6[2] = local_840;
      local_81c = local_81c - local_828;
      local_848 = local_848 - local_830;
      local_840 = local_840 - local_828;
      local_854 = local_840 * local_844 - local_81c * local_844;
      local_850 = local_81c * local_848 - local_840 * (local_824 - local_830);
      local_84c = (local_824 - local_830) * local_844 - local_848 * local_844;
      local_820 = local_844;
      fVar7 = (float10)thunk_FUN_0040b190(&local_854);
      if (fVar7 <= (float10)_DAT_004c7084) {
        fVar7 = (float10)local_84c;
      }
      else {
        fVar7 = (float10)_DAT_004c707c / fVar7;
        local_854 = (float)((float10)local_854 * fVar7);
        local_850 = (float)((float10)local_850 * fVar7);
        fVar7 = fVar7 * (float10)local_84c;
      }
      local_854 = local_854 * _DAT_004c7118;
      local_850 = local_850 * _DAT_004c7118;
      local_84c = (float)(fVar7 * (float10)_DAT_004c7118);
      local_824 = local_854 + local_83c;
      local_820 = local_850 + local_838;
      local_81c = local_84c + local_834;
      thunk_FUN_00428020(&local_848,&local_83c,&local_854);
      iVar4 = DAT_004dc880 + iVar3;
      local_800[iVar4 * 8 + 8] = local_824;
      local_800[iVar4 * 8 + 9] = local_820;
      local_800[iVar4 * 8 + 10] = local_81c;
      iVar4 = DAT_004dc880 + iVar3;
      local_800[iVar4 * 8 + 0xc] = local_848;
      local_800[iVar4 * 8 + 0xd] = local_844;
      local_800[iVar4 * 8 + 0xe] = local_840;
      iVar4 = __ftol();
      fVar5 = (float)(iVar4 << 0x18 | 0xffffff);
      pfVar6[-1] = fVar5;
      pfVar6[3] = fVar5;
      local_800[(DAT_004dc880 + iVar3) * 8 + 0xb] = fVar5;
      local_800[(DAT_004dc880 + iVar3) * 8 + 0xf] = fVar5;
      local_814 = iVar3 + 1;
      local_818 = local_818 + -0x14;
      pfVar6 = pfVar6 + 8;
    } while (local_814 < DAT_004dc880 + 1);
  }
  thunk_FUN_00496940(param_1,local_800);
  return;
}


