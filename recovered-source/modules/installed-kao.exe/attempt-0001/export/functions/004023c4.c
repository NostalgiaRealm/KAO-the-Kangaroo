/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004023c4 thunk_FUN_004a5be0
 * Signature and identifiers may be inferred. Body: 004023c4-004023c8
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_004a5be0(float *param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  float *pfVar5;
  int iVar6;
  float *pfVar7;
  float fStack_5c;
  float fStack_58;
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
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  fStack_5c = _DAT_0057d74c * param_1[2] + _DAT_0057d73c * param_1[1] + _DAT_0057d72c * *param_1 +
              _DAT_0057d75c;
  fStack_58 = _DAT_0057d750 * param_1[2] + _DAT_0057d740 * param_1[1] + _DAT_0057d730 * *param_1 +
              _DAT_0057d760;
  fVar1 = param_1[5];
  fVar2 = param_1[1];
  fVar3 = *param_1;
  fStack_54 = _DAT_0057d748 * fVar1 + _DAT_0057d738 * fVar2 + _DAT_0057d728 * fVar3 + _DAT_0057d758;
  fStack_50 = _DAT_0057d74c * fVar1 + _DAT_0057d73c * fVar2 + _DAT_0057d72c * fVar3 + _DAT_0057d75c;
  fStack_4c = _DAT_0057d750 * fVar1 + _DAT_0057d740 * fVar2 + _DAT_0057d730 * fVar3 + _DAT_0057d760;
  fVar1 = param_1[2];
  fVar2 = param_1[4];
  fVar3 = *param_1;
  fStack_48 = _DAT_0057d748 * fVar1 + _DAT_0057d738 * fVar2 + _DAT_0057d728 * fVar3 + _DAT_0057d758;
  fStack_44 = _DAT_0057d74c * fVar1 + _DAT_0057d73c * fVar2 + _DAT_0057d72c * fVar3 + _DAT_0057d75c;
  fStack_40 = _DAT_0057d750 * fVar1 + _DAT_0057d740 * fVar2 + _DAT_0057d730 * fVar3 + _DAT_0057d760;
  fVar1 = param_1[5];
  fVar2 = param_1[4];
  fVar3 = *param_1;
  fStack_3c = _DAT_0057d748 * fVar1 + _DAT_0057d738 * fVar2 + _DAT_0057d728 * fVar3 + _DAT_0057d758;
  fStack_38 = _DAT_0057d74c * fVar1 + _DAT_0057d73c * fVar2 + _DAT_0057d72c * fVar3 + _DAT_0057d75c;
  fStack_34 = _DAT_0057d750 * fVar1 + _DAT_0057d740 * fVar2 + _DAT_0057d730 * fVar3 + _DAT_0057d760;
  fVar1 = param_1[2];
  fVar2 = param_1[1];
  fVar3 = param_1[3];
  fStack_30 = _DAT_0057d748 * fVar1 + _DAT_0057d738 * fVar2 + _DAT_0057d728 * fVar3 + _DAT_0057d758;
  fStack_2c = _DAT_0057d74c * fVar1 + _DAT_0057d73c * fVar2 + _DAT_0057d72c * fVar3 + _DAT_0057d75c;
  fStack_28 = _DAT_0057d750 * fVar1 + _DAT_0057d740 * fVar2 + _DAT_0057d730 * fVar3 + _DAT_0057d760;
  fVar1 = param_1[5];
  fVar2 = param_1[1];
  fVar3 = param_1[3];
  fStack_24 = _DAT_0057d748 * fVar1 + _DAT_0057d738 * fVar2 + _DAT_0057d728 * fVar3 + _DAT_0057d758;
  fStack_20 = _DAT_0057d74c * fVar1 + _DAT_0057d73c * fVar2 + _DAT_0057d72c * fVar3 + _DAT_0057d75c;
  fStack_1c = _DAT_0057d750 * fVar1 + _DAT_0057d740 * fVar2 + _DAT_0057d730 * fVar3 + _DAT_0057d760;
  fVar1 = param_1[2];
  fVar2 = param_1[4];
  fVar3 = param_1[3];
  fStack_18 = _DAT_0057d748 * fVar1 + _DAT_0057d738 * fVar2 + _DAT_0057d728 * fVar3 + _DAT_0057d758;
  fStack_14 = _DAT_0057d74c * fVar1 + _DAT_0057d73c * fVar2 + _DAT_0057d72c * fVar3 + _DAT_0057d75c;
  iVar4 = 0;
  pfVar7 = &fStack_58;
  fStack_10 = _DAT_0057d750 * fVar1 + _DAT_0057d740 * fVar2 + _DAT_0057d730 * fVar3 + _DAT_0057d760;
  fVar1 = param_1[5];
  fVar2 = param_1[4];
  fVar3 = param_1[3];
  fStack_c = _DAT_0057d748 * fVar1 + fVar2 * _DAT_0057d738 + fVar3 * _DAT_0057d728 + _DAT_0057d758;
  fStack_8 = _DAT_0057d74c * fVar1 + fVar3 * _DAT_0057d72c + fVar2 * _DAT_0057d73c + _DAT_0057d75c;
  fStack_4 = _DAT_0057d750 * fVar1 + fVar3 * _DAT_0057d730 + fVar2 * _DAT_0057d740 + _DAT_0057d760;
  do {
    if (16.0 < *pfVar7) break;
    iVar4 = iVar4 + 1;
    pfVar7 = pfVar7 + 3;
  } while (iVar4 < 8);
  if (iVar4 == 8) {
    return 0;
  }
  iVar4 = 0;
  pfVar7 = &fStack_58;
  do {
    if (*pfVar7 < DAT_004de7e8) break;
    iVar4 = iVar4 + 1;
    pfVar7 = pfVar7 + 3;
  } while (iVar4 < 8);
  if (iVar4 == 8) {
    return 0;
  }
  iVar4 = 0;
  pfVar7 = (float *)&DAT_0057d6ac;
  do {
    iVar6 = 0;
    pfVar5 = &fStack_5c;
    do {
      if (*pfVar7 * *pfVar5 + pfVar5[1] * pfVar7[1] + pfVar7[-1] * pfVar5[-1] + pfVar7[2] <= 0.0)
      break;
      iVar6 = iVar6 + 1;
      pfVar5 = pfVar5 + 3;
    } while (iVar6 < 8);
    if (iVar6 == 8) {
      return 0;
    }
    pfVar7 = pfVar7 + 4;
    iVar4 = iVar4 + 1;
    if (3 < iVar4) {
      return 1;
    }
  } while( true );
}

