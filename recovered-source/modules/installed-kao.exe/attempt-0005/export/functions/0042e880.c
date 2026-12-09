/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0042e880 reviewed_ilt_target_0042e880
 * Signature and identifiers may be inferred. Body: 0042e880-0042e905
 * Decompiler message: 
 */

void reviewed_ilt_target_0042e880(float *param_1,int param_2,float *param_3,int param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float *pfVar15;
  float *pfVar16;
  
  if (0 < param_4) {
    pfVar15 = (float *)(param_2 + 4);
    pfVar16 = param_1;
    do {
      fVar1 = param_3[1];
      fVar2 = pfVar15[-1];
      fVar3 = *pfVar15;
      fVar4 = param_3[5];
      param_4 = param_4 + -1;
      fVar5 = pfVar15[1];
      fVar6 = param_3[9];
      fVar7 = param_3[0xd];
      fVar8 = pfVar15[1];
      fVar9 = param_3[8];
      fVar10 = *pfVar15;
      fVar11 = param_3[4];
      fVar12 = pfVar15[-1];
      fVar13 = *param_3;
      fVar14 = param_3[0xc];
      pfVar16[2] = param_3[6] * *pfVar15 + pfVar15[1] * param_3[10] + param_3[2] * pfVar15[-1] +
                   param_3[0xe];
      *pfVar16 = fVar12 * fVar13 + fVar10 * fVar11 + fVar8 * fVar9 + fVar14;
      *(float *)((int)param_1 + (-0xc - param_2) + (int)(pfVar15 + 3)) =
           fVar5 * fVar6 + fVar3 * fVar4 + fVar1 * fVar2 + fVar7;
      pfVar15 = pfVar15 + 3;
      pfVar16 = pfVar16 + 3;
    } while (param_4 != 0);
  }
  return;
}

