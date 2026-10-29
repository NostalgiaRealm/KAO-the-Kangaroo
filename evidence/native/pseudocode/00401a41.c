// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401a41

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0047d6f0(float *param_1,uint param_2,float *param_3,float *param_4)

{
  float fVar1;
  uint uVar2;
  float *pfVar3;
  float *pfVar4;
  float *pfVar5;
  float10 fVar6;
  float10 fVar7;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_8;
  float fStack_4;
  
  uVar2 = 0;
  param_1 = *(float **)((int)param_1 + 0x18);
  fStack_3c = *param_3;
  fStack_38 = param_3[1];
  fStack_34 = param_3[2];
  fStack_10 = (float)((float10)_DAT_004c7070 / (float10)param_2);
  fStack_18 = (*param_4 - *param_3) * fStack_10;
  fStack_14 = (param_4[1] - param_3[1]) * fStack_10;
  fStack_10 = (param_4[2] - param_3[2]) * fStack_10;
  fStack_30 = *param_3 + fStack_18;
  fStack_2c = param_3[1] + fStack_14;
  fStack_28 = param_3[2] + fStack_10;
  if (param_2 + 1 != 0) {
    pfVar4 = param_1 + (param_2 + 1) * 8;
    pfVar5 = (float *)&DAT_0057d7a8;
    pfVar3 = param_1 + param_2 * 8 + 0xc;
    do {
      fStack_4 = (fStack_34 + fStack_28) * _DAT_004c714c;
      fStack_8 = (fStack_2c + fStack_38) * _DAT_004c714c + _DAT_004c707c;
      fStack_48 = fStack_30 - fStack_3c;
      fStack_44 = fStack_2c - fStack_38;
      fStack_40 = fStack_28 - fStack_34;
      fVar1 = (fStack_3c + fStack_30) * _DAT_004c714c - fStack_3c;
      fStack_54 = fStack_40 * (fStack_8 - fStack_38) - (fStack_4 - fStack_34) * fStack_44;
      fStack_50 = (fStack_4 - fStack_34) * fStack_48 - fStack_40 * fVar1;
      fStack_4c = fVar1 * fStack_44 - fStack_48 * (fStack_8 - fStack_38);
      fVar6 = (float10)thunk_FUN_0040b190(&fStack_54);
      if ((float10)_DAT_004c7084 < fVar6) {
        fStack_54 = (float)((float10)fStack_54 * ((float10)_DAT_004c707c / fVar6));
        fStack_4c = (float)((float10)fStack_4c * ((float10)_DAT_004c707c / fVar6));
      }
      fStack_54 = fStack_54 * (pfVar5[0x40] + _DAT_004c7134);
      fStack_4c = fStack_4c * (pfVar5[0x40] + _DAT_004c7134);
      if ((pfVar5 == (float *)&DAT_0057d7a8) || (uVar2 == param_2)) {
        fStack_54 = fStack_54 * _DAT_004c79c4;
        fStack_4c = fStack_4c * _DAT_004c79c4;
      }
      fStack_24 = fStack_54 + fStack_3c;
      fStack_20 = fStack_38;
      fStack_1c = fStack_4c + fStack_34;
      fStack_40 = fStack_34 - fStack_4c;
      if ((pfVar5 != (float *)&DAT_0057d7a8) && (uVar2 < param_2)) {
        fStack_20 = fStack_38 + *pfVar5;
      }
      *param_1 = fStack_24;
      param_1[1] = fStack_20;
      param_1[2] = fStack_1c;
      param_1[4] = fStack_3c - fStack_54;
      param_1[5] = fStack_20;
      param_1[6] = fStack_40;
      fStack_48 = (fStack_3c - fStack_54) - fStack_30;
      fStack_44 = fStack_20 - fStack_2c;
      fStack_54 = (fStack_40 - fStack_28) * (fStack_20 - fStack_2c) -
                  (fStack_1c - fStack_28) * fStack_44;
      fStack_50 = (fStack_1c - fStack_28) * fStack_48 -
                  (fStack_40 - fStack_28) * (fStack_24 - fStack_30);
      fStack_4c = (fStack_24 - fStack_30) * fStack_44 - fStack_48 * (fStack_20 - fStack_2c);
      fVar6 = (float10)thunk_FUN_0040b190(&fStack_54);
      if (fVar6 <= (float10)_DAT_004c7084) {
        fVar6 = (float10)fStack_4c;
      }
      else {
        fVar6 = (float10)_DAT_004c707c / fVar6;
        fStack_54 = (float)(fVar6 * (float10)fStack_54);
        fStack_50 = (float)((float10)fStack_50 * fVar6);
        fVar6 = fVar6 * (float10)fStack_4c;
      }
      fVar7 = (float10)pfVar5[0x40] + (float10)_DAT_004c7134;
      fStack_54 = (float)((float10)fStack_54 * fVar7);
      fStack_50 = (float)((float10)fStack_50 * fVar7);
      fStack_4c = (float)(fVar6 * fVar7);
      if ((pfVar5 == (float *)&DAT_0057d7a8) || (uVar2 == param_2)) {
        fStack_54 = fStack_54 * _DAT_004c79c4;
        fStack_50 = fStack_50 * _DAT_004c79c4;
        fStack_4c = fStack_4c * _DAT_004c79c4;
      }
      fStack_24 = fStack_54 + fStack_3c;
      fStack_20 = fStack_50 + fStack_38;
      fStack_1c = fStack_4c + fStack_34;
      fStack_48 = fStack_3c - fStack_54;
      fStack_44 = fStack_38 - fStack_50;
      fStack_40 = fStack_34 - fStack_4c;
      if ((pfVar5 != (float *)&DAT_0057d7a8) && (uVar2 < param_2)) {
        fStack_20 = fStack_20 + *pfVar5;
        fStack_44 = fStack_44 + *pfVar5;
      }
      *pfVar4 = fStack_24;
      pfVar4[1] = fStack_20;
      pfVar4[2] = fStack_1c;
      *pfVar3 = fStack_48;
      pfVar3[1] = fStack_44;
      pfVar3[2] = fStack_40;
      fStack_3c = fStack_3c + fStack_18;
      fStack_38 = fStack_14 + fStack_38;
      fStack_34 = fStack_34 + fStack_10;
      thunk_FUN_00478eb0(&fStack_30,&fStack_30,&fStack_18);
      uVar2 = uVar2 + 1;
      param_1 = param_1 + 8;
      pfVar4 = pfVar4 + 8;
      pfVar3 = pfVar3 + 8;
      pfVar5 = pfVar5 + 1;
    } while (uVar2 < param_2 + 1);
  }
  return;
}


