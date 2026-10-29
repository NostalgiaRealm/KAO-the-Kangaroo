/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402a59 thunk_FUN_0043c6c0
 * Signature and identifiers may be inferred. Body: 00402a59-00402a5d
 * Decompiler message: 
 */

void thunk_FUN_0043c6c0(int param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5,
                       undefined4 param_6,undefined4 param_7,uint param_8,uint param_9,
                       undefined4 param_10)

{
  undefined *puVar1;
  float fVar2;
  undefined2 *puVar3;
  int iVar4;
  int iVar5;
  float *pfVar6;
  undefined2 uStack_50;
  undefined2 uStack_4e;
  undefined2 uStack_4c;
  float afStack_48 [9];
  float afStack_24 [9];
  
  puVar1 = &DAT_00528cd8 + param_1 * 0xf4;
  puVar3 = (undefined2 *)
           ((*(int *)(&DAT_00528ce0 + param_1 * 0xf4) + param_3) * 0x10 +
           *(int *)(&DAT_00528cf4 + param_1 * 0xf4));
  uStack_50 = *puVar3;
  uStack_4e = puVar3[2];
  uStack_4c = puVar3[4];
  if (param_8 == 0) {
    FUN_0043c8a0(puVar1,param_2,&uStack_50,param_4,param_5,param_10);
    return;
  }
  if (param_8 == param_9) {
    FUN_0043c8a0(puVar1,param_2,&uStack_50,param_6,param_7,param_10);
    return;
  }
  FUN_0043c8a0(puVar1,afStack_48,&uStack_50,param_4,param_5,param_10);
  FUN_0043c8a0(puVar1,afStack_24,&uStack_50,param_6,param_7,param_10);
  fVar2 = (float)param_8 / (float)(int)param_9;
  iVar4 = 0;
  pfVar6 = (float *)(param_2 + 8);
  do {
    iVar5 = iVar4 + 0xc;
    *(float *)(iVar4 + param_2) =
         (*(float *)((int)afStack_24 + iVar4) - *(float *)((int)afStack_48 + iVar4)) * fVar2 +
         *(float *)((int)afStack_48 + iVar4);
    pfVar6[-1] = (*(float *)((int)afStack_24 + iVar4 + 4) - *(float *)((int)afStack_48 + iVar4 + 4))
                 * fVar2 + *(float *)((int)afStack_48 + iVar4 + 4);
    *pfVar6 = (*(float *)((int)afStack_24 + iVar4 + 8) - *(float *)((int)afStack_48 + iVar4 + 8)) *
              fVar2 + *(float *)((int)afStack_48 + iVar4 + 8);
    iVar4 = iVar5;
    pfVar6 = pfVar6 + 3;
  } while (iVar5 < 0x24);
  return;
}

