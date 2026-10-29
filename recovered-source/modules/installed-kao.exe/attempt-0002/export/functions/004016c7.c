/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004016c7 thunk_FUN_004228f0
 * Signature and identifiers may be inferred. Body: 004016c7-004016cb
 * Decompiler message: 
 */

int thunk_FUN_004228f0(float *param_1,int param_2,int param_3,float param_4,float param_5)

{
  float fVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int *piVar6;
  float *pfVar7;
  ushort *puVar8;
  int iVar9;
  float *pfVar10;
  uint uVar11;
  uint uVar12;
  float *pfVar13;
  uint uVar14;
  uint uStack_18;
  int aiStack_10 [4];
  
  uVar11 = 0;
  uVar14 = 0;
  uVar3 = (uint)((*(byte *)(param_2 + 0x18) & 0x40) != 0);
  uVar4 = uVar3 + 3;
  if (uVar4 != 0) {
    piVar6 = aiStack_10;
    puVar8 = (ushort *)(param_2 + 0x10);
    uVar12 = uVar4;
    do {
      fVar1 = *(float *)((uint)*puVar8 * 0x10 + 4 + param_3);
      if (param_4 <= fVar1) {
        if (fVar1 <= param_5) {
          *piVar6 = 0;
        }
        else {
          *piVar6 = 1;
          uVar11 = uVar11 + 1;
        }
      }
      else {
        *piVar6 = -1;
        uVar14 = uVar14 + 1;
      }
      puVar8 = puVar8 + 1;
      piVar6 = piVar6 + 1;
      uVar12 = uVar12 - 1;
    } while (uVar12 != 0);
  }
  if ((uVar14 != uVar4) && (uVar11 != uVar4)) {
    iVar5 = 0;
    uStack_18 = 0;
    pfVar7 = (float *)((uint)*(ushort *)(param_2 + 0x10) * 0x10 + param_3);
    if (uVar4 != 0) {
      do {
        if (uStack_18 == uVar3 + 2) {
          iVar9 = 0;
        }
        else {
          iVar9 = uStack_18 + 1;
        }
        iVar2 = aiStack_10[iVar9];
        pfVar10 = (float *)((uint)*(ushort *)(param_2 + 0x10 + iVar9 * 2) * 0x10 + param_3);
        if (aiStack_10[0] == 0) {
          iVar5 = iVar5 + 1;
          *param_1 = *pfVar7;
          param_1[1] = pfVar7[1];
          param_1[2] = pfVar7[2];
          param_1 = param_1 + 3;
LAB_00422a52:
          if (iVar2 == 1) {
            iVar5 = iVar5 + 1;
            fVar1 = (param_5 - pfVar7[1]) / (pfVar10[1] - pfVar7[1]);
            *param_1 = (*pfVar10 - *pfVar7) * fVar1 + *pfVar7;
            param_1[1] = (pfVar10[1] - pfVar7[1]) * fVar1 + pfVar7[1];
            param_1[2] = (pfVar10[2] - pfVar7[2]) * fVar1 + pfVar7[2];
            param_1 = param_1 + 3;
          }
        }
        else {
          if (aiStack_10[0] == -1) {
            if (-1 < iVar2) {
              iVar5 = iVar5 + 1;
              fVar1 = (param_4 - pfVar7[1]) / (pfVar10[1] - pfVar7[1]);
              *param_1 = (*pfVar10 - *pfVar7) * fVar1 + *pfVar7;
              param_1[1] = (pfVar10[1] - pfVar7[1]) * fVar1 + pfVar7[1];
              param_1[2] = (pfVar10[2] - pfVar7[2]) * fVar1 + pfVar7[2];
              param_1 = param_1 + 3;
            }
            goto LAB_00422a52;
          }
          if (aiStack_10[0] < 1) goto LAB_00422a52;
        }
        pfVar13 = param_1;
        if (aiStack_10[0] == 1) {
          if (iVar2 < 1) {
            iVar5 = iVar5 + 1;
            fVar1 = (pfVar7[1] - param_5) / (pfVar7[1] - pfVar10[1]);
            *param_1 = (*pfVar10 - *pfVar7) * fVar1 + *pfVar7;
            param_1[1] = (pfVar10[1] - pfVar7[1]) * fVar1 + pfVar7[1];
            param_1[2] = (pfVar10[2] - pfVar7[2]) * fVar1 + pfVar7[2];
            pfVar13 = param_1 + 3;
          }
LAB_00422ae6:
          param_1 = pfVar13;
          if (iVar2 == -1) {
            iVar5 = iVar5 + 1;
            fVar1 = (pfVar7[1] - param_4) / (pfVar7[1] - pfVar10[1]);
            param_1 = pfVar13 + 3;
            *pfVar13 = (*pfVar10 - *pfVar7) * fVar1 + *pfVar7;
            pfVar13[1] = (pfVar10[1] - pfVar7[1]) * fVar1 + pfVar7[1];
            pfVar13[2] = (pfVar10[2] - pfVar7[2]) * fVar1 + pfVar7[2];
          }
        }
        else if (-1 < aiStack_10[0]) goto LAB_00422ae6;
        uStack_18 = uStack_18 + 1;
        pfVar7 = pfVar10;
        aiStack_10[0] = iVar2;
        if (uVar4 <= uStack_18) {
          return iVar5;
        }
      } while( true );
    }
  }
  return 0;
}

