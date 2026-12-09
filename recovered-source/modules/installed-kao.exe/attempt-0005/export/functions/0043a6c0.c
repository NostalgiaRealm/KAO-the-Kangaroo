/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0043a6c0 reviewed_ilt_target_0043a6c0
 * Signature and identifiers may be inferred. Body: 0043a6c0-0043a7f0
 * Decompiler message: 
 */

void reviewed_ilt_target_0043a6c0(float *param_1,int param_2)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  int iVar5;
  byte bVar6;
  float *pfVar7;
  
  if (DAT_0052863c == 0) {
    (*DAT_005ccda4)(param_1,param_2);
    return;
  }
  bVar6 = 0xff;
  iVar5 = 0;
  bVar2 = 0;
  pfVar7 = param_1;
  if (0 < param_2) {
    do {
      bVar3 = *pfVar7 < DAT_00528638;
      if (DAT_00528630 < *pfVar7) {
        bVar3 = bVar3 | 2;
      }
      if (pfVar7[1] < DAT_00528634) {
        bVar3 = bVar3 | 4;
      }
      if (DAT_005265e8 < pfVar7[1]) {
        bVar3 = bVar3 | 8;
      }
      bVar6 = bVar6 & bVar3;
      bVar2 = bVar2 | bVar3;
      (&DAT_005285f0)[iVar5] = bVar3;
      iVar5 = iVar5 + 1;
      pfVar7 = pfVar7 + 8;
    } while (iVar5 < param_2);
    if (bVar6 == 0) {
      if (bVar2 == 0) {
        (*DAT_005ccda4)(param_1,param_2);
        return;
      }
      iVar5 = 1;
      if (1 < param_2) {
        do {
          if (((&DAT_005285ef)[iVar5] == '\0') && ((&DAT_005285f0)[iVar5] == '\0')) {
            iVar4 = 2;
            iVar1 = iVar5 * 8;
            for (; (iVar5 < param_2 + -1 && ((&DAT_005285f1)[iVar5] == '\0')); iVar5 = iVar5 + 1) {
              iVar4 = iVar4 + 1;
            }
            (*DAT_005ccda4)(param_1 + iVar1 + -8,iVar4);
          }
          else {
            FUN_0043a850(param_1,&DAT_005285f0,iVar5 + -1,iVar5);
          }
          iVar5 = iVar5 + 1;
        } while (iVar5 < param_2);
      }
    }
  }
  return;
}

