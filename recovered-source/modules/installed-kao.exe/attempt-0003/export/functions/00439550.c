/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00439550 FUN_00439550
 * Signature and identifiers may be inferred. Body: 00439550-00439749
 * Decompiler message: 
 */

void FUN_00439550(float *param_1,int param_2)

{
  float *pfVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  byte bVar5;
  float *pfVar6;
  float *pfVar7;
  float *pfVar8;
  byte local_9;
  int local_8;
  
  if (DAT_0052863c == 0) {
    (*DAT_005ccda0)(param_1,param_2);
    return;
  }
  bVar5 = 0xff;
  iVar4 = 0;
  local_9 = 0;
  pfVar6 = param_1;
  if (0 < param_2) {
    do {
      bVar2 = *pfVar6 < DAT_00528638;
      if (DAT_00528630 < *pfVar6) {
        bVar2 = bVar2 | 2;
      }
      if (pfVar6[1] < DAT_00528634) {
        bVar2 = bVar2 | 4;
      }
      if (DAT_005265e8 < pfVar6[1]) {
        bVar2 = bVar2 | 8;
      }
      bVar5 = bVar5 & bVar2;
      local_9 = local_9 | bVar2;
      (&DAT_005285f0)[iVar4] = bVar2;
      iVar4 = iVar4 + 1;
      pfVar6 = pfVar6 + 8;
    } while (iVar4 < param_2);
    if (bVar5 == 0) {
      if (local_9 == 0) {
        (*DAT_005ccda0)(param_1,param_2);
        return;
      }
      if (DAT_005285f0 == '\0') {
        iVar4 = 2;
        if (2 < param_2) {
          do {
            if (((&DAT_005285ef)[iVar4] == '\0') && ((&DAT_005285f0)[iVar4] == '\0')) {
              pfVar6 = param_1;
              pfVar1 = (float *)&DAT_00526df0;
              for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
                *pfVar1 = *pfVar6;
                pfVar6 = pfVar6 + 1;
                pfVar1 = pfVar1 + 1;
              }
              local_8 = 3;
              pfVar6 = param_1 + iVar4 * 8 + -8;
              pfVar1 = (float *)&DAT_00526e10;
              for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
                *pfVar1 = *pfVar6;
                pfVar6 = pfVar6 + 1;
                pfVar1 = pfVar1 + 1;
              }
              pfVar6 = param_1 + iVar4 * 8;
              pfVar1 = (float *)&DAT_00526e30;
              for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
                *pfVar1 = *pfVar6;
                pfVar6 = pfVar6 + 1;
                pfVar1 = pfVar1 + 1;
              }
              if (iVar4 < param_2 + -1) {
                pfVar1 = param_1 + (iVar4 + 1) * 8;
                pfVar6 = (float *)&DAT_00526e50;
                do {
                  if ((&DAT_005285f1)[iVar4] != '\0') break;
                  pfVar7 = pfVar1;
                  pfVar8 = pfVar6;
                  for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
                    *pfVar8 = *pfVar7;
                    pfVar7 = pfVar7 + 1;
                    pfVar8 = pfVar8 + 1;
                  }
                  pfVar1 = pfVar1 + 8;
                  local_8 = local_8 + 1;
                  iVar4 = iVar4 + 1;
                  pfVar6 = pfVar6 + 8;
                } while (iVar4 < param_2 + -1);
              }
              (*DAT_005ccda0)(&DAT_00526df0,local_8);
            }
            else {
              FUN_004397d0(param_1,&DAT_005285f0,0,iVar4 + -1,iVar4);
            }
            iVar4 = iVar4 + 1;
          } while (iVar4 < param_2);
        }
      }
      else {
        iVar4 = 2;
        if (2 < param_2) {
          do {
            FUN_004397d0(param_1,&DAT_005285f0,0,iVar4 + -1,iVar4);
            iVar4 = iVar4 + 1;
          } while (iVar4 < param_2);
          return;
        }
      }
    }
  }
  return;
}

