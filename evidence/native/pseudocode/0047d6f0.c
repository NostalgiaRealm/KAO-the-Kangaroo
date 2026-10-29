// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0047d6f0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047d6f0(float *param_1,uint param_2,float *param_3,float *param_4)

{
  float fVar1;
  uint uVar2;
  float *pfVar3;
  float *pfVar4;
  float *pfVar5;
  float10 fVar6;
  float10 fVar7;
  float local_54;
  float fStack_50;
  float local_4c;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  float local_38;
  float local_34;
  float local_30;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_8;
  float local_4;
  
  uVar2 = 0;
  param_1 = *(float **)((int)param_1 + 0x18);
  local_3c = *param_3;
  local_38 = param_3[1];
  local_34 = param_3[2];
  local_10 = (float)((float10)_DAT_004c7070 / (float10)param_2);
  local_18 = (*param_4 - *param_3) * local_10;
  local_14 = (param_4[1] - param_3[1]) * local_10;
  local_10 = (param_4[2] - param_3[2]) * local_10;
  local_30 = *param_3 + local_18;
  local_2c = param_3[1] + local_14;
  local_28 = param_3[2] + local_10;
  if (param_2 + 1 != 0) {
    pfVar4 = param_1 + (param_2 + 1) * 8;
    pfVar5 = (float *)&DAT_0057d7a8;
    pfVar3 = param_1 + param_2 * 8 + 0xc;
    do {
      local_4 = (local_34 + local_28) * _DAT_004c714c;
      local_8 = (local_2c + local_38) * _DAT_004c714c + _DAT_004c707c;
      local_48 = local_30 - local_3c;
      local_44 = local_2c - local_38;
      local_40 = local_28 - local_34;
      fVar1 = (local_3c + local_30) * _DAT_004c714c - local_3c;
      local_54 = local_40 * (local_8 - local_38) - (local_4 - local_34) * local_44;
      fStack_50 = (local_4 - local_34) * local_48 - local_40 * fVar1;
      local_4c = fVar1 * local_44 - local_48 * (local_8 - local_38);
      fVar6 = (float10)thunk_FUN_0040b190(&local_54);
      if ((float10)_DAT_004c7084 < fVar6) {
        local_54 = (float)((float10)local_54 * ((float10)_DAT_004c707c / fVar6));
        local_4c = (float)((float10)local_4c * ((float10)_DAT_004c707c / fVar6));
      }
      local_54 = local_54 * (pfVar5[0x40] + _DAT_004c7134);
      local_4c = local_4c * (pfVar5[0x40] + _DAT_004c7134);
      if ((pfVar5 == (float *)&DAT_0057d7a8) || (uVar2 == param_2)) {
        local_54 = local_54 * _DAT_004c79c4;
        local_4c = local_4c * _DAT_004c79c4;
      }
      local_24 = local_54 + local_3c;
      local_20 = local_38;
      local_1c = local_4c + local_34;
      local_40 = local_34 - local_4c;
      if ((pfVar5 != (float *)&DAT_0057d7a8) && (uVar2 < param_2)) {
        local_20 = local_38 + *pfVar5;
      }
      *param_1 = local_24;
      param_1[1] = local_20;
      param_1[2] = local_1c;
      param_1[4] = local_3c - local_54;
      param_1[5] = local_20;
      param_1[6] = local_40;
      local_48 = (local_3c - local_54) - local_30;
      local_44 = local_20 - local_2c;
      local_54 = (local_40 - local_28) * (local_20 - local_2c) - (local_1c - local_28) * local_44;
      fStack_50 = (local_1c - local_28) * local_48 - (local_40 - local_28) * (local_24 - local_30);
      local_4c = (local_24 - local_30) * local_44 - local_48 * (local_20 - local_2c);
      fVar6 = (float10)thunk_FUN_0040b190(&local_54);
      if (fVar6 <= (float10)_DAT_004c7084) {
        fVar6 = (float10)local_4c;
      }
      else {
        fVar6 = (float10)_DAT_004c707c / fVar6;
        local_54 = (float)(fVar6 * (float10)local_54);
        fStack_50 = (float)((float10)fStack_50 * fVar6);
        fVar6 = fVar6 * (float10)local_4c;
      }
      fVar7 = (float10)pfVar5[0x40] + (float10)_DAT_004c7134;
      local_54 = (float)((float10)local_54 * fVar7);
      fStack_50 = (float)((float10)fStack_50 * fVar7);
      local_4c = (float)(fVar6 * fVar7);
      if ((pfVar5 == (float *)&DAT_0057d7a8) || (uVar2 == param_2)) {
        local_54 = local_54 * _DAT_004c79c4;
        fStack_50 = fStack_50 * _DAT_004c79c4;
        local_4c = local_4c * _DAT_004c79c4;
      }
      local_24 = local_54 + local_3c;
      local_20 = fStack_50 + local_38;
      local_1c = local_4c + local_34;
      local_48 = local_3c - local_54;
      local_44 = local_38 - fStack_50;
      local_40 = local_34 - local_4c;
      if ((pfVar5 != (float *)&DAT_0057d7a8) && (uVar2 < param_2)) {
        local_20 = local_20 + *pfVar5;
        local_44 = local_44 + *pfVar5;
      }
      *pfVar4 = local_24;
      pfVar4[1] = local_20;
      pfVar4[2] = local_1c;
      *pfVar3 = local_48;
      pfVar3[1] = local_44;
      pfVar3[2] = local_40;
      local_3c = local_3c + local_18;
      local_38 = local_14 + local_38;
      local_34 = local_34 + local_10;
      thunk_FUN_00478eb0(&local_30,&local_30,&local_18);
      uVar2 = uVar2 + 1;
      param_1 = param_1 + 8;
      pfVar4 = pfVar4 + 8;
      pfVar3 = pfVar3 + 8;
      pfVar5 = pfVar5 + 1;
    } while (uVar2 < param_2 + 1);
  }
  return;
}


