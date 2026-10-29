// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401c44

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0042c610(int *param_1)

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
  float fStack_88;
  float fStack_84;
  float fStack_80;
  float fStack_7c;
  float fStack_78;
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  undefined1 auStack_40 [64];
  
  iVar2 = *param_1;
  if (param_1[0x102] != 0) {
    fVar1 = (float)((float10)(DAT_00557d3c & 3) * (float10)_DAT_004c7140);
    if (param_1[0xbf] == 0) {
      thunk_FUN_00416240(*(undefined4 *)(iVar2 + 0x18c),&fStack_7c,&fStack_88,
                         param_1[(param_1[0xbb] + 1) * 6],(float)(uint)param_1[0xbc] + fVar1);
    }
    else {
      thunk_FUN_00416240(*(undefined4 *)(iVar2 + 0x18c),&fStack_70,&fStack_64,
                         param_1[(param_1[0xbb] + 1) * 6],(float)(uint)param_1[0xbc] + fVar1);
      thunk_FUN_00416240(*(undefined4 *)(iVar2 + 0x18c),&fStack_4c,&fStack_58,
                         param_1[(param_1[0xbd] + 1) * 6],(float)(uint)param_1[0xbe] + fVar1);
      if (fStack_4c <= fStack_70) {
        fStack_7c = fStack_4c;
      }
      else {
        fStack_7c = fStack_70;
      }
      if (fStack_48 <= fStack_6c) {
        fStack_78 = fStack_48;
      }
      else {
        fStack_78 = fStack_6c;
      }
      if (fStack_44 <= fStack_68) {
        fStack_74 = fStack_44;
      }
      else {
        fStack_74 = fStack_68;
      }
      if (fStack_64 <= fStack_58) {
        fStack_88 = fStack_58;
      }
      else {
        fStack_88 = fStack_64;
      }
      if (fStack_60 <= fStack_54) {
        fStack_84 = fStack_54;
      }
      else {
        fStack_84 = fStack_60;
      }
      if (fStack_5c <= fStack_50) {
        fStack_80 = fStack_50;
      }
      else {
        fStack_80 = fStack_5c;
      }
    }
    thunk_FUN_0042dc50(auStack_40,iVar2 + 0x144);
    thunk_FUN_004a62d0(iVar2 + 4,iVar2 + 0x10,&fStack_7c,&fStack_88,auStack_40);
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


