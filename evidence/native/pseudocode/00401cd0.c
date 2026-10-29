// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401cd0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool thunk_FUN_004a5a20(float *param_1,undefined4 param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  uint uVar4;
  float *pfVar5;
  int iVar6;
  float *pfVar7;
  float fStack_a0;
  float fStack_9c;
  float fStack_98;
  float fStack_90;
  float fStack_8c;
  float fStack_88;
  float fStack_80;
  float fStack_7c;
  float fStack_78;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_5c;
  float afStack_58 [22];
  
  thunk_FUN_0042cbd0(&fStack_a0,param_2,&DAT_0057d728);
  uVar4 = 0;
  pfVar7 = afStack_58;
  do {
    if ((uVar4 & 1) == 0) {
      fVar1 = param_1[3];
    }
    else {
      fVar1 = *param_1;
    }
    if ((uVar4 & 2) == 0) {
      fVar2 = param_1[4];
    }
    else {
      fVar2 = param_1[1];
    }
    if ((uVar4 & 4) == 0) {
      fVar3 = param_1[5];
    }
    else {
      fVar3 = param_1[2];
    }
    uVar4 = uVar4 + 1;
    pfVar7[-2] = fStack_a0 * fVar1 + fStack_90 * fVar2 + fStack_80 * fVar3 + fStack_70;
    pfVar7[-1] = fStack_9c * fVar1 + fStack_8c * fVar2 + fStack_7c * fVar3 + fStack_6c;
    *pfVar7 = fStack_98 * fVar1 + fStack_88 * fVar2 + fStack_78 * fVar3 + fStack_68;
    pfVar7 = pfVar7 + 3;
  } while ((int)uVar4 < 8);
  pfVar7 = (float *)&DAT_0057d6ac;
  do {
    iVar6 = 0;
    pfVar5 = &fStack_5c;
    do {
      if (*pfVar7 * *pfVar5 + pfVar5[-1] * pfVar7[-1] + pfVar5[1] * pfVar7[1] + pfVar7[2] <=
          _DAT_004c7084) break;
      iVar6 = iVar6 + 1;
      pfVar5 = pfVar5 + 3;
    } while (iVar6 < 8);
    if (iVar6 == 8) {
      return false;
    }
    pfVar7 = pfVar7 + 4;
  } while ((int)pfVar7 < 0x57d6ec);
  iVar6 = 0;
  pfVar7 = afStack_58;
  do {
    if (_DAT_004c7134 < *pfVar7) break;
    iVar6 = iVar6 + 1;
    pfVar7 = pfVar7 + 3;
  } while (iVar6 < 8);
  if (iVar6 == 8) {
    return false;
  }
  iVar6 = 0;
  pfVar7 = afStack_58;
  do {
    if (*pfVar7 < DAT_004de7e8) break;
    iVar6 = iVar6 + 1;
    pfVar7 = pfVar7 + 3;
  } while (iVar6 < 8);
  return iVar6 != 8;
}


