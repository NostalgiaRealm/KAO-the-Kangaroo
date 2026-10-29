/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004031c5 thunk_FUN_0042d0c0
 * Signature and identifiers may be inferred. Body: 004031c5-004031c9
 * Decompiler message: 
 */

void thunk_FUN_0042d0c0(undefined4 *param_1,ushort param_2)

{
  float *pfVar1;
  int iVar2;
  float *pfVar3;
  float *pfVar4;
  float *pfVar5;
  int iVar6;
  undefined4 *puVar7;
  float afStack_40 [16];
  
  if (param_2 != 0) {
    afStack_40[0] = 1.0;
    afStack_40[1] = 0.0;
    afStack_40[5] = (float)(&DAT_0062ac7c)[param_2 >> 3];
    afStack_40[2] = 0.0;
    afStack_40[3] = 0.0;
    afStack_40[6] = (float)(&DAT_00628c7c)[param_2 >> 3];
    afStack_40[9] = -(float)(&DAT_00628c7c)[param_2 >> 3];
    afStack_40[4] = 0.0;
    afStack_40[7] = 0.0;
    afStack_40[10] = (float)(&DAT_0062ac7c)[param_2 >> 3];
    afStack_40[8] = 0.0;
    afStack_40[0xb] = 0.0;
    afStack_40[0xc] = 0.0;
    afStack_40[0xd] = 0.0;
    afStack_40[0xe] = 0.0;
    afStack_40[0xf] = 1.0;
    pfVar3 = (float *)&DAT_004d0460;
    pfVar5 = (float *)(param_1 + 1);
    do {
      iVar6 = 4;
      pfVar1 = afStack_40 + 4;
      pfVar4 = pfVar3;
      do {
        pfVar3 = pfVar4 + 1;
        iVar6 = iVar6 + -1;
        *pfVar4 = *pfVar5 * *pfVar1 + pfVar1[-4] * pfVar5[-1] + pfVar1[4] * pfVar5[1];
        pfVar1 = pfVar1 + 1;
        pfVar4 = pfVar3;
      } while (iVar6 != 0);
      pfVar5 = pfVar5 + 4;
    } while ((int)pfVar3 < 0x4d0490);
    iVar6 = 0;
    do {
      iVar2 = iVar6 + 4;
      *(float *)((int)&DAT_004d0490 + iVar6) =
           *(float *)((int)afStack_40 + iVar6 + 0x10) * (float)param_1[0xd] +
           *(float *)((int)afStack_40 + iVar6) * (float)param_1[0xc] +
           *(float *)((int)afStack_40 + iVar6 + 0x20) * (float)param_1[0xe] +
           *(float *)((int)afStack_40 + iVar6 + 0x30);
      iVar6 = iVar2;
    } while (iVar2 < 0xc);
    puVar7 = &DAT_004d0460;
    for (iVar6 = 0x10; iVar6 != 0; iVar6 = iVar6 + -1) {
      *param_1 = *puVar7;
      puVar7 = puVar7 + 1;
      param_1 = param_1 + 1;
    }
  }
  return;
}

