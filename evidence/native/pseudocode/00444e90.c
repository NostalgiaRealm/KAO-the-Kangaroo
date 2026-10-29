// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00444e90

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00444e90(float *param_1,uint *param_2,uint param_3,float param_4)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  float fVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  float *pfVar10;
  float *pfVar11;
  float *pfVar12;
  float *pfVar13;
  float *pfVar14;
  int local_10;
  
  uVar6 = DAT_0054dd60;
  if (-1 < (int)(param_3 + -1)) {
    local_10 = param_3;
    do {
      if (((((uVar6 & *param_2) == 0) && ((float)param_2[1] <= *param_1)) &&
          (*param_1 <= (float)param_2[4])) &&
         (((float)param_2[3] <= param_1[2] && (param_1[2] <= (float)param_2[6])))) {
        (*(code *)param_2[8])(param_2,1);
        pfVar13 = (float *)param_2[0x13];
        if (param_2[0x6f] == 0) {
          uVar7 = thunk_FUN_004a7c70(*param_1,param_2[1],param_2[4]);
          iVar8 = thunk_FUN_004a7a50(DAT_0054dd6c,DAT_0054dd64,param_2[2],param_2[5],0x3f800000);
          iVar9 = thunk_FUN_004a7c70(param_1[2],param_2[3],param_2[6]);
          param_3 = 0;
          pfVar12 = DAT_0054dd68;
          if (param_2[0x16] != 0) {
            do {
              fVar4 = pfVar13[7];
              if (((((uVar7 & (uint)fVar4) != 0) && ((iVar8 << 0xb & (uint)fVar4) != 0)) &&
                  ((iVar9 << 0x15 & (uint)fVar4) != 0)) &&
                 (((float)_DAT_004c7668 < pfVar13[1] ||
                  ((((uint)pfVar13[6] & 0x80) != 0 && (pfVar13[1] < (float)_DAT_004c76f0)))))) {
                uVar5 = param_2[0xe];
                if (((uint)pfVar13[6] & 0x4000) == 0) {
                  if (((uint)pfVar13[6] & 0x40) == 0) {
                    if (pfVar13[1] < (float)_DAT_004c7280) {
                      uVar1 = *(ushort *)(pfVar13 + 5);
                      uVar2 = *(ushort *)((int)pfVar13 + 0x12);
                      uVar3 = *(ushort *)(pfVar13 + 4);
                    }
                    else {
                      uVar1 = *(ushort *)(pfVar13 + 4);
                      uVar2 = *(ushort *)((int)pfVar13 + 0x12);
                      uVar3 = *(ushort *)(pfVar13 + 5);
                    }
                    pfVar11 = (float *)((uint)uVar1 * 0x10 + uVar5);
                    pfVar10 = (float *)((uint)uVar2 * 0x10 + uVar5);
                    pfVar14 = (float *)((uint)uVar3 * 0x10 + uVar5);
                    if ((((pfVar11[2] - pfVar10[2]) * (*pfVar12 - *pfVar11) <=
                          (*pfVar11 - *pfVar10) * (pfVar12[2] - pfVar11[2])) &&
                        ((pfVar10[2] - pfVar14[2]) * (*pfVar12 - *pfVar10) <=
                         (pfVar12[2] - pfVar10[2]) * (*pfVar10 - *pfVar14))) &&
                       (((*pfVar12 - *pfVar14) * (pfVar14[2] - pfVar11[2]) <=
                         (*pfVar14 - *pfVar11) * (pfVar12[2] - pfVar14[2]) &&
                        ((fVar4 = -((*pfVar13 * *pfVar12 + pfVar13[2] * pfVar12[2] + pfVar13[3]) /
                                   pfVar13[1]), DAT_0054dd6c < fVar4 && (fVar4 <= DAT_0054dd64))))))
                    {
                      DAT_0054dd6c = fVar4;
                      DAT_0054dd70[4] = (float)pfVar13;
                      pfVar12 = DAT_0054dd70;
                      *DAT_0054dd70 = *pfVar13;
                      pfVar12[1] = pfVar13[1];
                      pfVar12[2] = pfVar13[2];
                      pfVar12[3] = pfVar13[3];
                      DAT_0054dd70[5] = param_4;
                      DAT_0054dd70[6] = (float)param_2;
                      pfVar12 = DAT_0054dd68;
                    }
                  }
                  else {
                    FUN_00444b50(pfVar13,pfVar13,param_2,uVar5,pfVar13[1] < (float)_DAT_004c7280,
                                 param_4);
                    pfVar12 = DAT_0054dd68;
                  }
                }
              }
              pfVar13 = pfVar13 + 8;
              param_3 = param_3 + 1;
            } while (param_3 < param_2[0x16]);
          }
        }
        else {
          uVar7 = 0;
          if (param_2[0x16] != 0) {
            do {
              if (((float)_DAT_004c7668 < pfVar13[1]) ||
                 ((((uint)pfVar13[6] & 0x80) != 0 && (pfVar13[1] < (float)_DAT_004c76f0)))) {
                if (((uint)pfVar13[6] & 0x4000) == 0) {
                  if (((uint)pfVar13[6] & 0x40) == 0) {
                    FUN_00444990(pfVar13,pfVar13,param_2,param_2[0xe],
                                 pfVar13[1] < (float)_DAT_004c7280,param_4);
                  }
                  else {
                    FUN_00444b50();
                  }
                }
              }
              pfVar13 = pfVar13 + 8;
              uVar7 = uVar7 + 1;
            } while (uVar7 < param_2[0x16]);
          }
        }
      }
      param_2 = param_2 + 0x80;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  return;
}


