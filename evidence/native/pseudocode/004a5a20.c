// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004a5a20

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_004a5a20(float *param_1,undefined4 param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  uint uVar4;
  float *pfVar5;
  int iVar6;
  float *pfVar7;
  float local_a0;
  float local_9c;
  float local_98;
  float local_90;
  float local_8c;
  float local_88;
  float local_80;
  float local_7c;
  float local_78;
  float local_70;
  float local_6c;
  float local_68;
  float local_5c;
  float local_58 [22];
  
  thunk_FUN_0042cbd0(&local_a0,param_2,&DAT_0057d728);
  uVar4 = 0;
  pfVar7 = local_58;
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
    pfVar7[-2] = local_a0 * fVar1 + local_90 * fVar2 + local_80 * fVar3 + local_70;
    pfVar7[-1] = local_9c * fVar1 + local_8c * fVar2 + local_7c * fVar3 + local_6c;
    *pfVar7 = local_98 * fVar1 + local_88 * fVar2 + local_78 * fVar3 + local_68;
    pfVar7 = pfVar7 + 3;
  } while ((int)uVar4 < 8);
  pfVar7 = (float *)&DAT_0057d6ac;
  do {
    iVar6 = 0;
    pfVar5 = &local_5c;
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
  pfVar7 = local_58;
  do {
    if (_DAT_004c7134 < *pfVar7) break;
    iVar6 = iVar6 + 1;
    pfVar7 = pfVar7 + 3;
  } while (iVar6 < 8);
  if (iVar6 == 8) {
    return false;
  }
  iVar6 = 0;
  pfVar7 = local_58;
  do {
    if (*pfVar7 < DAT_004de7e8) break;
    iVar6 = iVar6 + 1;
    pfVar7 = pfVar7 + 3;
  } while (iVar6 < 8);
  return iVar6 != 8;
}


