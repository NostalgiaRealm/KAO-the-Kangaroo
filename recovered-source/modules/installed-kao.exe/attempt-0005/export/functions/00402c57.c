/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402c57 thunk_FUN_0042cbd0
 * Signature and identifiers may be inferred. Body: 00402c57-00402c5b
 * Decompiler message: 
 */

void thunk_FUN_0042cbd0(undefined4 *param_1,int param_2,int param_3)

{
  float *pfVar1;
  float *pfVar2;
  float *pfVar3;
  float *pfVar4;
  int iVar5;
  undefined4 *puVar6;
  
  pfVar3 = (float *)&DAT_004d0460;
  pfVar2 = (float *)(param_2 + 4);
  do {
    iVar5 = 4;
    pfVar1 = (float *)(param_3 + 0x10);
    pfVar4 = pfVar3;
    do {
      pfVar3 = pfVar4 + 1;
      iVar5 = iVar5 + -1;
      *pfVar4 = *pfVar1 * *pfVar2 + pfVar1[-4] * pfVar2[-1] + pfVar1[4] * pfVar2[1];
      pfVar1 = pfVar1 + 1;
      pfVar4 = pfVar3;
    } while (iVar5 != 0);
    pfVar2 = pfVar2 + 4;
  } while ((int)pfVar3 < 0x4d0490);
  iVar5 = 3;
  pfVar2 = (float *)(param_3 + 0x10);
  do {
    iVar5 = iVar5 + -1;
    *(float *)((0x4d047c - param_3) + (int)(pfVar2 + 1)) =
         *(float *)(param_2 + 0x34) * *pfVar2 +
         pfVar2[4] * *(float *)(param_2 + 0x38) + pfVar2[-4] * *(float *)(param_2 + 0x30) +
         pfVar2[8];
    pfVar2 = pfVar2 + 1;
  } while (iVar5 != 0);
  puVar6 = &DAT_004d0460;
  for (iVar5 = 0x10; iVar5 != 0; iVar5 = iVar5 + -1) {
    *param_1 = *puVar6;
    puVar6 = puVar6 + 1;
    param_1 = param_1 + 1;
  }
  return;
}

