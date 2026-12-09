/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00444b50 FUN_00444b50
 * Signature and identifiers may be inferred. Body: 00444b50-00444ce8
 * Decompiler message: 
 */

undefined4
FUN_00444b50(float param_1,float *param_2,float param_3,int param_4,int param_5,float param_6)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  float fVar5;
  float *pfVar6;
  float *pfVar7;
  float *pfVar8;
  float *pfVar9;
  
  if (param_5 == 0) {
    uVar1 = *(ushort *)((int)param_1 + 0x10);
    uVar2 = *(ushort *)((int)param_1 + 0x12);
    uVar3 = *(ushort *)((int)param_1 + 0x14);
    uVar4 = *(ushort *)((int)param_1 + 0x16);
  }
  else {
    uVar1 = *(ushort *)((int)param_1 + 0x16);
    uVar2 = *(ushort *)((int)param_1 + 0x14);
    uVar3 = *(ushort *)((int)param_1 + 0x12);
    uVar4 = *(ushort *)((int)param_1 + 0x10);
  }
  pfVar8 = (float *)((uint)uVar1 * 0x10 + param_4);
  pfVar7 = (float *)((uint)uVar3 * 0x10 + param_4);
  pfVar6 = (float *)((uint)uVar2 * 0x10 + param_4);
  pfVar9 = (float *)((uint)uVar4 * 0x10 + param_4);
  if (((((pfVar8[2] - pfVar6[2]) * (*DAT_0054dd68 - *pfVar8) <=
         (DAT_0054dd68[2] - pfVar8[2]) * (*pfVar8 - *pfVar6)) &&
       ((*DAT_0054dd68 - *pfVar6) * (pfVar6[2] - pfVar7[2]) <=
        (DAT_0054dd68[2] - pfVar6[2]) * (*pfVar6 - *pfVar7))) &&
      ((*DAT_0054dd68 - *pfVar7) * (pfVar7[2] - pfVar9[2]) <=
       (DAT_0054dd68[2] - pfVar7[2]) * (*pfVar7 - *pfVar9))) &&
     ((((pfVar9[2] - pfVar8[2]) * (*DAT_0054dd68 - *pfVar9) <=
        (*pfVar9 - *pfVar8) * (DAT_0054dd68[2] - pfVar9[2]) &&
       (fVar5 = -((*param_2 * *DAT_0054dd68 + param_2[2] * DAT_0054dd68[2] + param_2[3]) /
                 param_2[1]), DAT_0054dd6c < fVar5)) && (fVar5 < DAT_0054dd64)))) {
    DAT_0054dd6c = fVar5;
    DAT_0054dd70[4] = param_1;
    pfVar6 = DAT_0054dd70;
    *DAT_0054dd70 = *param_2;
    pfVar6[1] = param_2[1];
    pfVar6[2] = param_2[2];
    pfVar6[3] = param_2[3];
    DAT_0054dd70[5] = param_6;
    DAT_0054dd70[6] = param_3;
    return 1;
  }
  return 0;
}

