/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402469 thunk_FUN_004111f0
 * Signature and identifiers may be inferred. Body: 00402469-0040246d
 * Decompiler message: 
 */

void thunk_FUN_004111f0(int param_1,float param_2,uint param_3,undefined4 param_4,uint param_5,
                       undefined4 param_6)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  float *pfVar5;
  float *pfVar6;
  float afStack_14 [4];
  undefined4 uStack_4;
  
  iVar4 = 0;
  afStack_14[1] = (float)param_3;
  afStack_14[0] = param_2;
  afStack_14[3] = (float)param_5;
  afStack_14[2] = (float)param_4;
  uStack_4 = param_6;
  iVar3 = *(int *)(param_1 + 0x40);
  pfVar5 = afStack_14;
  pfVar6 = (float *)(param_1 + 0x8c);
  for (iVar2 = 5; iVar2 != 0; iVar2 = iVar2 + -1) {
    *pfVar6 = *pfVar5;
    pfVar5 = pfVar5 + 1;
    pfVar6 = pfVar6 + 1;
  }
  if (0 < *(int *)(param_1 + 0x3c)) {
    puVar1 = (undefined4 *)(iVar3 + 0x44);
    do {
      pfVar5 = afStack_14;
      pfVar6 = (float *)(puVar1 + -5);
      for (iVar3 = 5; iVar3 != 0; iVar3 = iVar3 + -1) {
        *pfVar6 = *pfVar5;
        pfVar5 = pfVar5 + 1;
        pfVar6 = pfVar6 + 1;
      }
      iVar4 = iVar4 + 1;
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0;
      puVar1 = puVar1 + 0x18;
    } while (iVar4 < *(int *)(param_1 + 0x3c));
  }
  return;
}

