/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004025ea thunk_FUN_004a3b30
 * Signature and identifiers may be inferred. Body: 004025ea-004025ee
 * Decompiler message: 
 */

void thunk_FUN_004a3b30(float *param_1,float param_2)

{
  int iVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  int iVar5;
  int iVar6;
  float *pfVar7;
  
  iVar1 = (int)param_2 * 4;
  iVar5 = (int)param_2 * 0x24;
  iVar6 = 1;
  DAT_0061a510 = 0;
  param_2 = SQRT((*param_1 - *(float *)(&DAT_005f6410 + iVar5)) *
                 (*param_1 - *(float *)(&DAT_005f6410 + iVar5)) +
                 (param_1[1] - *(float *)(&DAT_005f6414 + iVar5)) *
                 (param_1[1] - *(float *)(&DAT_005f6414 + iVar5)) +
                 (param_1[2] - *(float *)(&DAT_005f6418 + iVar5)) *
                 (param_1[2] - *(float *)(&DAT_005f6418 + iVar5)));
  if (1 < *(int *)(&DAT_0061a410 + iVar1)) {
    pfVar7 = (float *)(&DAT_005f6d18 + iVar5);
    do {
      fVar2 = *param_1 - pfVar7[-2];
      fVar4 = param_1[1] - pfVar7[-1];
      fVar3 = param_1[2] - *pfVar7;
      if (SQRT(fVar2 * fVar2 + fVar4 * fVar4 + fVar3 * fVar3) < param_2) {
        param_2 = SQRT(fVar2 * fVar2 + fVar4 * fVar4 + fVar3 * fVar3);
        DAT_0061a510 = iVar6;
      }
      iVar6 = iVar6 + 1;
      pfVar7 = pfVar7 + 0x240;
    } while (iVar6 < *(int *)(&DAT_0061a410 + iVar1));
  }
  DAT_0061a514 = 0;
  return;
}

