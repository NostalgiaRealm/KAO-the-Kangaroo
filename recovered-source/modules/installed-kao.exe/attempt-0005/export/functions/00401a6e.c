/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401a6e thunk_FUN_004167d0
 * Signature and identifiers may be inferred. Body: 00401a6e-00401a72
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004167d0(int param_1,undefined4 param_2,int param_3,float param_4,int param_5,
                       float param_6,float param_7,undefined4 param_8,int param_9)

{
  int *piVar1;
  int iVar2;
  float *pfVar3;
  int iVar4;
  float *pfVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  float *pfVar9;
  float *pfVar10;
  undefined1 auStack_118 [64];
  float afStack_d8 [17];
  float fStack_94;
  float fStack_90;
  undefined1 auStack_8c [16];
  undefined1 auStack_7c [16];
  undefined1 auStack_6c [16];
  undefined1 auStack_5c [16];
  undefined1 auStack_4c [16];
  undefined1 auStack_3c [16];
  undefined1 auStack_2c [20];
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  
  thunk_FUN_0042dc50(auStack_118,param_8);
  thunk_FUN_0042cbd0(auStack_118,&DAT_004cde7c,auStack_118);
  if (*(int *)(param_1 + 0x44) == 0) {
    DAT_00647e38 = (int)ROUND(param_4 - _DAT_004ce1f4);
    param_4 = param_4 - (float)DAT_00647e38;
    piVar1 = (int *)(*(int *)(param_1 + 0x38) + param_3 * 0x28);
    iVar8 = piVar1[9];
    iVar4 = *(int *)(param_1 + 0x3c);
    if (DAT_00647e38 == *piVar1 + -1) {
      pfVar5 = (float *)(*(int *)(param_1 + 0x48) + ((DAT_00647e38 + iVar8) * iVar4 + param_9) * 0xc
                        );
      pfVar3 = (float *)(*(int *)(param_1 + 0x48) + (iVar4 * iVar8 + param_9) * 0xc);
    }
    else {
      pfVar5 = (float *)(*(int *)(param_1 + 0x48) + ((DAT_00647e38 + iVar8) * iVar4 + param_9) * 0xc
                        );
      pfVar3 = pfVar5 + iVar4 * 3;
    }
    DAT_00647e38 = (int)ROUND(param_6 - _DAT_004ce1f4);
    param_6 = param_6 - (float)DAT_00647e38;
    piVar1 = (int *)(*(int *)(param_1 + 0x38) + param_5 * 0x28);
    iVar8 = piVar1[9];
    iVar4 = *(int *)(param_1 + 0x3c);
    if (DAT_00647e38 == *piVar1 + -1) {
      pfVar9 = (float *)(*(int *)(param_1 + 0x48) + ((iVar8 + DAT_00647e38) * iVar4 + param_9) * 0xc
                        );
      pfVar10 = (float *)(*(int *)(param_1 + 0x48) + (iVar4 * iVar8 + param_9) * 0xc);
    }
    else {
      pfVar9 = (float *)(*(int *)(param_1 + 0x48) + ((iVar8 + DAT_00647e38) * iVar4 + param_9) * 0xc
                        );
      pfVar10 = pfVar9 + iVar4 * 3;
    }
    thunk_FUN_00410820(auStack_6c,pfVar5);
    thunk_FUN_00410820(auStack_4c,pfVar3);
    thunk_FUN_00410820(auStack_8c,pfVar9);
    thunk_FUN_00410820(auStack_2c,pfVar10);
    thunk_FUN_00498400(auStack_5c,auStack_6c,auStack_4c,param_4);
    thunk_FUN_00498400(auStack_3c,auStack_8c,auStack_2c,param_6);
    thunk_FUN_00498400(auStack_7c,auStack_5c,auStack_3c,param_7);
    fStack_10 = (*pfVar3 - *pfVar5) * param_4 + *pfVar5;
    fStack_18 = (pfVar3[1] - pfVar5[1]) * param_4 + pfVar5[1];
    fStack_14 = (pfVar3[2] - pfVar5[2]) * param_4 + pfVar5[2];
    fStack_94 = (pfVar10[1] - pfVar9[1]) * param_6 + pfVar9[1];
    fStack_90 = (pfVar10[2] - pfVar9[2]) * param_6 + pfVar9[2];
    fStack_10 = (((*pfVar10 - *pfVar9) * param_6 + *pfVar9) - fStack_10) * param_7 + fStack_10;
    fStack_c = (fStack_94 - fStack_18) * param_7 + fStack_18;
    fStack_8 = (fStack_90 - fStack_14) * param_7 + fStack_14;
    thunk_FUN_004980a0(afStack_d8,auStack_7c);
    if (((uint)pfVar5[1] & 0x2000) != 0) {
      pfVar5 = afStack_d8;
      iVar8 = 3;
      do {
        iVar4 = 3;
        pfVar3 = pfVar5;
        do {
          *pfVar3 = -*pfVar3;
          pfVar3 = pfVar3 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
        pfVar5 = pfVar5 + 4;
        iVar8 = iVar8 + -1;
      } while (iVar8 != 0);
    }
  }
  else {
    DAT_00647e38 = (int)ROUND(param_4 - _DAT_004ce1f4);
    param_4 = param_4 - (float)DAT_00647e38;
    piVar1 = (int *)(*(int *)(param_1 + 0x38) + param_3 * 0x28);
    iVar8 = piVar1[9];
    iVar4 = *(int *)(param_1 + 0x3c);
    if (DAT_00647e38 == *piVar1 + -1) {
      iVar6 = *(int *)(param_1 + 0x44) + ((DAT_00647e38 + iVar8) * iVar4 + param_9) * 0x14;
      iVar8 = *(int *)(param_1 + 0x44) + (iVar4 * iVar8 + param_9) * 0x14;
    }
    else {
      iVar6 = *(int *)(param_1 + 0x44) + ((DAT_00647e38 + iVar8) * iVar4 + param_9) * 0x14;
      iVar8 = iVar6 + iVar4 * 0x14;
    }
    DAT_00647e38 = (int)ROUND(param_6 - _DAT_004ce1f4);
    param_6 = param_6 - (float)DAT_00647e38;
    piVar1 = (int *)(*(int *)(param_1 + 0x38) + param_5 * 0x28);
    iVar4 = piVar1[9];
    iVar2 = *(int *)(param_1 + 0x3c);
    if (DAT_00647e38 == *piVar1 + -1) {
      iVar7 = *(int *)(param_1 + 0x44) + ((iVar4 + DAT_00647e38) * iVar2 + param_9) * 0x14;
      iVar4 = *(int *)(param_1 + 0x44) + (iVar2 * iVar4 + param_9) * 0x14;
    }
    else {
      iVar7 = *(int *)(param_1 + 0x44) + ((iVar4 + DAT_00647e38) * iVar2 + param_9) * 0x14;
      iVar4 = iVar7 + iVar2 * 0x14;
    }
    thunk_FUN_00410590(auStack_6c,iVar6);
    thunk_FUN_00410590(auStack_4c,iVar8);
    thunk_FUN_00410590(auStack_8c,iVar7);
    thunk_FUN_00410590(auStack_2c,iVar4);
    thunk_FUN_00498400(auStack_5c,auStack_6c,auStack_4c,param_4);
    thunk_FUN_00498400(auStack_3c,auStack_8c,auStack_2c,param_6);
    thunk_FUN_00498400(auStack_7c,auStack_5c,auStack_3c,param_7);
    fStack_10 = (*(float *)(iVar8 + 8) - *(float *)(iVar6 + 8)) * param_4 + *(float *)(iVar6 + 8);
    fStack_18 = (*(float *)(iVar8 + 0xc) - *(float *)(iVar6 + 0xc)) * param_4 +
                *(float *)(iVar6 + 0xc);
    fStack_14 = (*(float *)(iVar8 + 0x10) - *(float *)(iVar6 + 0x10)) * param_4 +
                *(float *)(iVar6 + 0x10);
    fStack_94 = (*(float *)(iVar4 + 0xc) - *(float *)(iVar7 + 0xc)) * param_6 +
                *(float *)(iVar7 + 0xc);
    fStack_90 = (*(float *)(iVar4 + 0x10) - *(float *)(iVar7 + 0x10)) * param_6 +
                *(float *)(iVar7 + 0x10);
    fStack_10 = (((*(float *)(iVar4 + 8) - *(float *)(iVar7 + 8)) * param_6 + *(float *)(iVar7 + 8))
                - fStack_10) * param_7 + fStack_10;
    fStack_c = (fStack_94 - fStack_18) * param_7 + fStack_18;
    fStack_8 = (fStack_90 - fStack_14) * param_7 + fStack_14;
    thunk_FUN_004980a0(afStack_d8,auStack_7c);
    if ((*(byte *)(iVar6 + 1) & 0x80) != 0) {
      pfVar5 = afStack_d8;
      iVar8 = 3;
      do {
        iVar4 = 3;
        pfVar3 = pfVar5;
        do {
          *pfVar3 = -*pfVar3;
          pfVar3 = pfVar3 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
        pfVar5 = pfVar5 + 4;
        iVar8 = iVar8 + -1;
      } while (iVar8 != 0);
    }
  }
  thunk_FUN_0042cef0(afStack_d8,&fStack_10);
  thunk_FUN_0042cbd0(param_2,afStack_d8,auStack_118);
  return;
}

