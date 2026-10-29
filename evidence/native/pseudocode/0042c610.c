// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0042c610

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0042c610(int *param_1)

{
  float fVar1;
  int iVar2;
  float *pfVar3;
  short *psVar4;
  short sVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  short *psVar10;
  float local_88;
  float local_84;
  float local_80;
  float local_7c;
  float local_78;
  float local_74;
  float local_70;
  float local_6c;
  float local_68;
  float local_64;
  float local_60;
  float local_5c;
  float local_58;
  float local_54;
  float local_50;
  float local_4c;
  float local_48;
  float local_44;
  undefined1 local_40 [64];
  
  iVar2 = *param_1;
  if (param_1[0x102] != 0) {
    fVar1 = (float)((float10)(DAT_00557d3c & 3) * (float10)_DAT_004c7140);
    if (param_1[0xbf] == 0) {
      thunk_FUN_00416240(*(undefined4 *)(iVar2 + 0x18c),&local_7c,&local_88,
                         param_1[(param_1[0xbb] + 1) * 6],(float)(uint)param_1[0xbc] + fVar1);
    }
    else {
      thunk_FUN_00416240(*(undefined4 *)(iVar2 + 0x18c),&local_70,&local_64,
                         param_1[(param_1[0xbb] + 1) * 6],(float)(uint)param_1[0xbc] + fVar1);
      thunk_FUN_00416240(*(undefined4 *)(iVar2 + 0x18c),&local_4c,&local_58,
                         param_1[(param_1[0xbd] + 1) * 6],(float)(uint)param_1[0xbe] + fVar1);
      if (local_4c <= local_70) {
        local_7c = local_4c;
      }
      else {
        local_7c = local_70;
      }
      if (local_48 <= local_6c) {
        local_78 = local_48;
      }
      else {
        local_78 = local_6c;
      }
      if (local_44 <= local_68) {
        local_74 = local_44;
      }
      else {
        local_74 = local_68;
      }
      if (local_64 <= local_58) {
        local_88 = local_58;
      }
      else {
        local_88 = local_64;
      }
      if (local_60 <= local_54) {
        local_84 = local_54;
      }
      else {
        local_84 = local_60;
      }
      if (local_5c <= local_50) {
        local_80 = local_50;
      }
      else {
        local_80 = local_5c;
      }
    }
    thunk_FUN_0042dc50(local_40,iVar2 + 0x144);
    thunk_FUN_004a62d0(iVar2 + 4,iVar2 + 0x10,&local_7c,&local_88,local_40);
    return;
  }
  if ((DAT_00557d3c & 3) == 0) {
    iVar6 = 3;
    pfVar3 = (float *)(iVar2 + 0x10);
    psVar4 = (short *)(*(int *)(*(int *)(iVar2 + 0x24) + param_1[(param_1[0xbb] + 1) * 6] * 4) +
                      param_1[0xbc] * 0xc);
    do {
      iVar6 = iVar6 + -1;
      pfVar3[-3] = (float)(int)*psVar4;
      *pfVar3 = (float)(int)psVar4[3];
      pfVar3 = pfVar3 + 1;
      psVar4 = psVar4 + 1;
    } while (iVar6 != 0);
    return;
  }
  iVar6 = param_1[0xbc];
  if (iVar6 == param_1[param_1[0xbb] * 6 + 8] + -1) {
    iVar7 = 0;
  }
  else {
    iVar7 = iVar6 + 1;
  }
  iVar9 = 3;
  iVar8 = *(int *)(*(int *)(iVar2 + 0x24) + param_1[(param_1[0xbb] * 3 + 3) * 2] * 4);
  psVar10 = (short *)(iVar8 + iVar7 * 0xc);
  iVar8 = iVar8 + iVar6 * 0xc;
  psVar4 = (short *)(iVar8 + 6);
  iVar8 = (int)psVar10 - iVar8;
  pfVar3 = (float *)(iVar2 + 0x10);
  do {
    sVar5 = *psVar10;
    if (psVar4[-3] < *psVar10) {
      sVar5 = psVar4[-3];
    }
    pfVar3[-3] = (float)(int)sVar5;
    sVar5 = *(short *)(iVar8 + (int)psVar4);
    if (sVar5 < *psVar4) {
      sVar5 = *psVar4;
    }
    psVar10 = psVar10 + 1;
    psVar4 = psVar4 + 1;
    iVar9 = iVar9 + -1;
    *pfVar3 = (float)(int)sVar5;
    pfVar3 = pfVar3 + 1;
  } while (iVar9 != 0);
  return;
}


