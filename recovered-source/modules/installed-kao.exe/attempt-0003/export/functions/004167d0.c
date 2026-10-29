/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004167d0 FUN_004167d0
 * Signature and identifiers may be inferred. Body: 004167d0-00416c98
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004167d0(int param_1,undefined4 param_2,int param_3,float param_4,int param_5,float param_6
                 ,float param_7,undefined4 param_8,int param_9)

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
  undefined1 local_118 [64];
  float local_d8 [17];
  float local_94;
  float local_90;
  undefined1 local_8c [16];
  undefined1 local_7c [16];
  undefined1 local_6c [16];
  undefined1 local_5c [16];
  undefined1 local_4c [16];
  undefined1 local_3c [16];
  undefined1 local_2c [20];
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  
  thunk_FUN_0042dc50(local_118,param_8);
  thunk_FUN_0042cbd0(local_118,&DAT_004cde7c,local_118);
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
    thunk_FUN_00410820(local_6c,pfVar5);
    thunk_FUN_00410820(local_4c,pfVar3);
    thunk_FUN_00410820(local_8c,pfVar9);
    thunk_FUN_00410820(local_2c,pfVar10);
    thunk_FUN_00498400(local_5c,local_6c,local_4c,param_4);
    thunk_FUN_00498400(local_3c,local_8c,local_2c,param_6);
    thunk_FUN_00498400(local_7c,local_5c,local_3c,param_7);
    local_10 = (*pfVar3 - *pfVar5) * param_4 + *pfVar5;
    local_18 = (pfVar3[1] - pfVar5[1]) * param_4 + pfVar5[1];
    local_14 = (pfVar3[2] - pfVar5[2]) * param_4 + pfVar5[2];
    local_94 = (pfVar10[1] - pfVar9[1]) * param_6 + pfVar9[1];
    local_90 = (pfVar10[2] - pfVar9[2]) * param_6 + pfVar9[2];
    local_10 = (((*pfVar10 - *pfVar9) * param_6 + *pfVar9) - local_10) * param_7 + local_10;
    local_c = (local_94 - local_18) * param_7 + local_18;
    local_8 = (local_90 - local_14) * param_7 + local_14;
    thunk_FUN_004980a0(local_d8,local_7c);
    if (((uint)pfVar5[1] & 0x2000) != 0) {
      pfVar5 = local_d8;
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
    thunk_FUN_00410590(local_6c,iVar6);
    thunk_FUN_00410590(local_4c,iVar8);
    thunk_FUN_00410590(local_8c,iVar7);
    thunk_FUN_00410590(local_2c,iVar4);
    thunk_FUN_00498400(local_5c,local_6c,local_4c,param_4);
    thunk_FUN_00498400(local_3c,local_8c,local_2c,param_6);
    thunk_FUN_00498400(local_7c,local_5c,local_3c,param_7);
    local_10 = (*(float *)(iVar8 + 8) - *(float *)(iVar6 + 8)) * param_4 + *(float *)(iVar6 + 8);
    local_18 = (*(float *)(iVar8 + 0xc) - *(float *)(iVar6 + 0xc)) * param_4 +
               *(float *)(iVar6 + 0xc);
    local_14 = (*(float *)(iVar8 + 0x10) - *(float *)(iVar6 + 0x10)) * param_4 +
               *(float *)(iVar6 + 0x10);
    local_94 = (*(float *)(iVar4 + 0xc) - *(float *)(iVar7 + 0xc)) * param_6 +
               *(float *)(iVar7 + 0xc);
    local_90 = (*(float *)(iVar4 + 0x10) - *(float *)(iVar7 + 0x10)) * param_6 +
               *(float *)(iVar7 + 0x10);
    local_10 = (((*(float *)(iVar4 + 8) - *(float *)(iVar7 + 8)) * param_6 + *(float *)(iVar7 + 8))
               - local_10) * param_7 + local_10;
    local_c = (local_94 - local_18) * param_7 + local_18;
    local_8 = (local_90 - local_14) * param_7 + local_14;
    thunk_FUN_004980a0(local_d8,local_7c);
    if ((*(byte *)(iVar6 + 1) & 0x80) != 0) {
      pfVar5 = local_d8;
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
  thunk_FUN_0042cef0(local_d8,&local_10);
  thunk_FUN_0042cbd0(param_2,local_d8,local_118);
  return;
}

