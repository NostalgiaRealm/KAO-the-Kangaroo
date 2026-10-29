/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402464 reviewed_ilt_target_0042d520
 * Signature and identifiers may be inferred. Body: 00402464-00402468
 * Decompiler message: 
 */

void reviewed_ilt_target_0042d520(undefined4 *param_1,ushort param_2,int param_3)

{
  float *pfVar1;
  int iVar2;
  float *pfVar3;
  float *pfVar4;
  float *pfVar5;
  int iVar6;
  undefined4 *puVar7;
  float afStack_40 [16];
  
  if (param_3 == 0) {
    if (param_2 != 0) {
      afStack_40[0] = 1.0;
      afStack_40[6] = (float)(&DAT_00628c7c)[param_2 >> 3];
      afStack_40[5] = (float)(&DAT_0062ac7c)[param_2 >> 3];
      afStack_40[1] = 0.0;
      afStack_40[9] = -afStack_40[6];
      afStack_40[2] = 0.0;
      afStack_40[3] = 0.0;
      afStack_40[4] = 0.0;
      afStack_40[7] = 0.0;
      afStack_40[8] = 0.0;
      afStack_40[0xb] = 0.0;
      afStack_40[0xc] = 0.0;
      afStack_40[0xd] = 0.0;
      afStack_40[0xe] = 0.0;
      afStack_40[0xf] = 1.0;
      afStack_40[10] = afStack_40[5];
      FUN_0042d880(param_1,param_1,afStack_40);
    }
  }
  else if (param_3 == 1) {
    if (param_2 != 0) {
      afStack_40[1] = 0.0;
      afStack_40[8] = (float)(&DAT_00628c7c)[param_2 >> 3];
      afStack_40[0] = (float)(&DAT_0062ac7c)[param_2 >> 3];
      afStack_40[3] = 0.0;
      afStack_40[4] = 0.0;
      afStack_40[5] = 1.0;
      afStack_40[2] = -afStack_40[8];
      afStack_40[6] = 0.0;
      afStack_40[7] = 0.0;
      afStack_40[9] = 0.0;
      afStack_40[0xb] = 0.0;
      afStack_40[0xc] = 0.0;
      afStack_40[0xd] = 0.0;
      afStack_40[0xe] = 0.0;
      afStack_40[0xf] = 1.0;
      afStack_40[10] = afStack_40[0];
      FUN_0042d880(param_1,param_1,afStack_40);
      return;
    }
  }
  else if ((param_3 == 2) && (param_2 != 0)) {
    afStack_40[2] = 0.0;
    afStack_40[3] = 0.0;
    afStack_40[0] = (float)(&DAT_0062ac7c)[param_2 >> 3];
    afStack_40[6] = 0.0;
    afStack_40[7] = 0.0;
    afStack_40[1] = (float)(&DAT_00628c7c)[param_2 >> 3];
    afStack_40[4] = -(float)(&DAT_00628c7c)[param_2 >> 3];
    afStack_40[8] = 0.0;
    afStack_40[9] = 0.0;
    afStack_40[5] = (float)(&DAT_0062ac7c)[param_2 >> 3];
    afStack_40[10] = 1.0;
    afStack_40[0xb] = 0.0;
    afStack_40[0xc] = 0.0;
    afStack_40[0xd] = 0.0;
    afStack_40[0xe] = 0.0;
    afStack_40[0xf] = 1.0;
    pfVar3 = (float *)&DAT_004d0460;
    pfVar5 = (float *)(param_1 + 1);
    do {
      iVar6 = 4;
      pfVar1 = afStack_40 + 4;
      pfVar4 = pfVar3;
      do {
        pfVar3 = pfVar4 + 1;
        iVar6 = iVar6 + -1;
        *pfVar4 = *pfVar5 * *pfVar1 + pfVar1[4] * pfVar5[1] + pfVar1[-4] * pfVar5[-1];
        pfVar1 = pfVar1 + 1;
        pfVar4 = pfVar3;
      } while (iVar6 != 0);
      pfVar5 = pfVar5 + 4;
    } while ((int)pfVar3 < 0x4d0490);
    iVar6 = 0;
    do {
      iVar2 = iVar6 + 4;
      *(float *)((int)&DAT_004d0490 + iVar6) =
           *(float *)((int)afStack_40 + iVar6 + 0x10) * (float)param_1[0xd] +
           *(float *)((int)afStack_40 + iVar6) * (float)param_1[0xc] +
           *(float *)((int)afStack_40 + iVar6 + 0x20) * (float)param_1[0xe] +
           *(float *)((int)afStack_40 + iVar6 + 0x30);
      iVar6 = iVar2;
    } while (iVar2 < 0xc);
    puVar7 = &DAT_004d0460;
    for (iVar6 = 0x10; iVar6 != 0; iVar6 = iVar6 + -1) {
      *param_1 = *puVar7;
      puVar7 = puVar7 + 1;
      param_1 = param_1 + 1;
    }
    return;
  }
  return;
}

