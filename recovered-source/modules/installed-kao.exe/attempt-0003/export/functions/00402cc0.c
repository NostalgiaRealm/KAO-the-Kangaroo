/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402cc0 reviewed_ilt_target_00411560
 * Signature and identifiers may be inferred. Body: 00402cc0-00402cc4
 * Decompiler message: 
 */

void reviewed_ilt_target_00411560
               (int param_1,float param_2,float param_3,uint param_4,undefined4 param_5,uint param_6
               ,undefined4 param_7,int param_8)

{
  float fVar1;
  int iVar2;
  float *pfVar3;
  int *piVar4;
  int iVar5;
  float *pfVar6;
  float *pfVar7;
  float afStack_114 [4];
  undefined4 uStack_104;
  int aiStack_100 [64];
  
  afStack_114[0] = param_3;
  afStack_114[1] = (float)param_4;
  afStack_114[2] = (float)param_5;
  afStack_114[3] = (float)param_6;
  uStack_104 = param_7;
  pfVar3 = (float *)((int)param_2 * 0x60 + *(int *)(param_1 + 0x40) + 0x30);
  pfVar6 = afStack_114;
  pfVar7 = pfVar3;
  for (iVar2 = 5; iVar2 != 0; iVar2 = iVar2 + -1) {
    *pfVar7 = *pfVar6;
    pfVar6 = pfVar6 + 1;
    pfVar7 = pfVar7 + 1;
  }
  if (param_8 != 0) {
    iVar2 = *(int *)(param_1 + 0x3c);
    aiStack_100[(int)param_2] = 1;
    iVar5 = (int)param_2 + 1;
    if (iVar5 < iVar2) {
      piVar4 = aiStack_100 + iVar5;
      do {
        fVar1 = pfVar3[0x16];
        pfVar3 = pfVar3 + 0x18;
        if (((fVar1 == -NAN) || ((uint)fVar1 < (uint)param_2)) || (aiStack_100[(int)fVar1] == 0)) {
          *piVar4 = 0;
        }
        else {
          *piVar4 = 1;
          pfVar6 = afStack_114;
          pfVar7 = pfVar3;
          for (iVar2 = 5; iVar2 != 0; iVar2 = iVar2 + -1) {
            *pfVar7 = *pfVar6;
            pfVar6 = pfVar6 + 1;
            pfVar7 = pfVar7 + 1;
          }
        }
        iVar5 = iVar5 + 1;
        piVar4 = piVar4 + 1;
      } while (iVar5 < *(int *)(param_1 + 0x3c));
    }
  }
  return;
}

