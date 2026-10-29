/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0043a3f0 FUN_0043a3f0
 * Signature and identifiers may be inferred. Body: 0043a3f0-0043a628
 * Decompiler message: 
 */

void FUN_0043a3f0(float *param_1,int param_2)

{
  float *pfVar1;
  byte bVar2;
  int iVar3;
  float *pfVar4;
  byte bVar5;
  uint uVar6;
  float *pfVar7;
  float *pfVar8;
  uint uVar9;
  uint uVar10;
  byte local_9;
  int local_8;
  
  if (DAT_0052863c == 0) {
    (*DAT_005ccda0)(param_1,-param_2);
    return;
  }
  bVar5 = 0xff;
  iVar3 = 0;
  local_9 = 0;
  pfVar4 = param_1;
  if (0 < param_2) {
    do {
      bVar2 = *pfVar4 < DAT_00528638;
      if (DAT_00528630 < *pfVar4) {
        bVar2 = bVar2 | 2;
      }
      if (pfVar4[1] < DAT_00528634) {
        bVar2 = bVar2 | 4;
      }
      if (DAT_005265e8 < pfVar4[1]) {
        bVar2 = bVar2 | 8;
      }
      bVar5 = bVar5 & bVar2;
      local_9 = local_9 | bVar2;
      (&DAT_005285f0)[iVar3] = bVar2;
      iVar3 = iVar3 + 1;
      pfVar4 = pfVar4 + 8;
    } while (iVar3 < param_2);
    if (bVar5 == 0) {
      if (local_9 == 0) {
        (*DAT_005ccda0)(param_1,-param_2);
        return;
      }
      uVar6 = 2;
      if (2 < param_2) {
        do {
          if ((((&DAT_005285ee)[uVar6] == '\0') && ((&DAT_005285ef)[uVar6] == '\0')) &&
             ((&DAT_005285f0)[uVar6] == '\0')) {
            local_8 = 3;
            if ((uVar6 & 1) == 0) {
              pfVar4 = param_1 + (uVar6 - 2) * 8;
              pfVar1 = (float *)&DAT_00526df0;
              for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
                *pfVar1 = *pfVar4;
                pfVar4 = pfVar4 + 1;
                pfVar1 = pfVar1 + 1;
              }
              pfVar4 = param_1 + uVar6 * 8 + -8;
              pfVar1 = (float *)&DAT_00526e10;
              for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
                *pfVar1 = *pfVar4;
                pfVar4 = pfVar4 + 1;
                pfVar1 = pfVar1 + 1;
              }
              pfVar4 = param_1 + uVar6 * 8;
              pfVar1 = (float *)&DAT_00526e30;
              for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
                *pfVar1 = *pfVar4;
                pfVar4 = pfVar4 + 1;
                pfVar1 = pfVar1 + 1;
              }
              if ((int)uVar6 < param_2 + -1) {
                pfVar1 = param_1 + (uVar6 + 1) * 8;
                pfVar4 = (float *)&DAT_00526e50;
                do {
                  if ((&DAT_005285f1)[uVar6] != '\0') break;
                  pfVar7 = pfVar1;
                  pfVar8 = pfVar4;
                  for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
                    *pfVar8 = *pfVar7;
                    pfVar7 = pfVar7 + 1;
                    pfVar8 = pfVar8 + 1;
                  }
                  pfVar1 = pfVar1 + 8;
                  local_8 = local_8 + 1;
                  uVar6 = uVar6 + 1;
                  pfVar4 = pfVar4 + 8;
                } while ((int)uVar6 < param_2 + -1);
              }
            }
            else {
              pfVar4 = param_1 + uVar6 * 8;
              pfVar1 = (float *)&DAT_00526df0;
              for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
                *pfVar1 = *pfVar4;
                pfVar4 = pfVar4 + 1;
                pfVar1 = pfVar1 + 1;
              }
              pfVar4 = param_1 + uVar6 * 8 + -8;
              pfVar1 = (float *)&DAT_00526e10;
              for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
                *pfVar1 = *pfVar4;
                pfVar4 = pfVar4 + 1;
                pfVar1 = pfVar1 + 1;
              }
              pfVar4 = param_1 + (uVar6 - 2) * 8;
              pfVar1 = (float *)&DAT_00526e30;
              for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
                *pfVar1 = *pfVar4;
                pfVar4 = pfVar4 + 1;
                pfVar1 = pfVar1 + 1;
              }
            }
            (*DAT_005ccda0)(&DAT_00526df0,-local_8);
          }
          else {
            if ((uVar6 & 1) == 0) {
              uVar9 = uVar6 - 2;
              uVar10 = uVar6;
            }
            else {
              uVar9 = uVar6;
              uVar10 = uVar6 - 2;
            }
            FUN_004397d0(param_1,&DAT_005285f0,uVar9,uVar6 - 1,uVar10);
          }
          uVar6 = uVar6 + 1;
        } while ((int)uVar6 < param_2);
      }
    }
  }
  return;
}

