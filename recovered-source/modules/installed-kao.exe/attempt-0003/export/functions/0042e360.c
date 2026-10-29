/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0042e360 FUN_0042e360
 * Signature and identifiers may be inferred. Body: 0042e360-0042e6f0
 * Decompiler message: 
 */

void FUN_0042e360(float *param_1)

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
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  
  fVar1 = *param_1;
  fVar2 = param_1[1];
  fVar3 = param_1[2];
  fVar4 = param_1[3];
  fVar5 = param_1[4];
  fVar6 = param_1[5];
  fVar7 = param_1[6];
  fVar8 = param_1[7];
  fVar9 = param_1[8];
  fVar10 = param_1[9];
  fVar11 = param_1[10];
  fVar12 = param_1[0xb];
  fVar13 = param_1[0xc];
  fVar14 = param_1[0xd];
  fVar15 = param_1[0xe];
  fVar16 = param_1[0xf];
  fVar22 = fVar16 * fVar11 - fVar15 * fVar12;
  fVar18 = fVar16 * fVar10 - fVar14 * fVar12;
  fVar21 = fVar15 * fVar10 - fVar14 * fVar11;
  *param_1 = fVar21 * fVar8 + (fVar22 * fVar6 - fVar18 * fVar7);
  fVar17 = fVar16 * fVar9 - fVar13 * fVar12;
  fVar20 = fVar15 * fVar9 - fVar13 * fVar11;
  param_1[4] = -(fVar20 * fVar8 + (fVar22 * fVar5 - fVar17 * fVar7));
  fVar19 = fVar14 * fVar9 - fVar13 * fVar10;
  param_1[8] = fVar19 * fVar8 + (fVar18 * fVar5 - fVar17 * fVar6);
  param_1[0xc] = -(fVar19 * fVar7 + (fVar21 * fVar5 - fVar20 * fVar6));
  param_1[1] = -(fVar21 * fVar4 + (fVar22 * fVar2 - fVar18 * fVar3));
  param_1[5] = fVar20 * fVar4 + (fVar22 * fVar1 - fVar17 * fVar3);
  param_1[9] = -(fVar19 * fVar4 + (fVar18 * fVar1 - fVar17 * fVar2));
  param_1[0xd] = fVar19 * fVar3 + (fVar21 * fVar1 - fVar20 * fVar2);
  fVar17 = fVar16 * fVar7 - fVar15 * fVar8;
  fVar19 = fVar16 * fVar6 - fVar14 * fVar8;
  fVar18 = fVar15 * fVar6 - fVar14 * fVar7;
  param_1[2] = fVar18 * fVar4 + (fVar17 * fVar2 - fVar19 * fVar3);
  fVar16 = fVar16 * fVar5 - fVar13 * fVar8;
  fVar15 = fVar15 * fVar5 - fVar13 * fVar7;
  param_1[6] = -(fVar15 * fVar4 + (fVar17 * fVar1 - fVar16 * fVar3));
  fVar13 = fVar14 * fVar5 - fVar13 * fVar6;
  param_1[10] = fVar13 * fVar4 + (fVar19 * fVar1 - fVar16 * fVar2);
  param_1[0xe] = -(fVar13 * fVar3 + (fVar18 * fVar1 - fVar15 * fVar2));
  fVar13 = fVar12 * fVar7 - fVar11 * fVar8;
  fVar15 = fVar12 * fVar6 - fVar10 * fVar8;
  fVar14 = fVar11 * fVar6 - fVar10 * fVar7;
  param_1[3] = -(fVar14 * fVar4 + (fVar13 * fVar2 - fVar15 * fVar3));
  fVar8 = fVar12 * fVar5 - fVar9 * fVar8;
  fVar7 = fVar11 * fVar5 - fVar9 * fVar7;
  param_1[7] = fVar7 * fVar4 + (fVar13 * fVar1 - fVar8 * fVar3);
  fVar5 = fVar10 * fVar5 - fVar9 * fVar6;
  param_1[0xb] = -(fVar5 * fVar4 + (fVar15 * fVar1 - fVar8 * fVar2));
  param_1[0xf] = fVar5 * fVar3 + (fVar14 * fVar1 - fVar7 * fVar2);
  return;
}

