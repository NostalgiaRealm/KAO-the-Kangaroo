// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401127

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004175a0(int *param_1,float *param_2,float *param_3,int param_4,undefined4 param_5,
                       float param_6)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  float *pfVar4;
  uint *puVar5;
  undefined4 uVar6;
  float10 fVar7;
  undefined4 uVar8;
  float afStack_208 [6];
  float fStack_1f0;
  float fStack_1e8;
  float fStack_1e4;
  float fStack_1e0;
  float fStack_1d8;
  float fStack_1d4;
  float fStack_1d0;
  uint auStack_1c8 [32];
  undefined1 auStack_148 [8];
  uint auStack_140 [79];
  
  switch(param_5) {
  default:
    goto switchD_004175bb_caseD_0;
  case 1:
    if (param_3[1] < _DAT_004c73c8) {
      return;
    }
    pfVar4 = afStack_208;
    iVar2 = 4;
    afStack_208[1] = -((param_3[2] * param_2[2] + *param_2 * *param_3 + param_3[3]) / param_3[1]);
    afStack_208[0] = param_6 + *param_2;
    afStack_208[2] = param_6 + param_2[2];
    afStack_208[4] = param_6 + *param_2;
    fStack_1d0 = param_6 + param_2[2];
    afStack_208[5] = afStack_208[1];
    fStack_1f0 = param_2[2] - param_6;
    fStack_1e8 = *param_2 - param_6;
    fStack_1d8 = *param_2 - param_6;
    fStack_1e4 = afStack_208[1];
    fStack_1e0 = param_2[2] - param_6;
    fStack_1d4 = afStack_208[1];
    do {
      thunk_FUN_00417ad0(pfVar4,(double)((*pfVar4 * *param_3 +
                                          pfVar4[1] * param_3[1] + pfVar4[2] * param_3[2] +
                                         param_3[3]) - (float)_DAT_004c7070),param_3);
      pfVar4 = pfVar4 + 4;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
    thunk_FUN_00494f00(auStack_148,afStack_208,&DAT_0057d728,4);
    if ((auStack_140[4] & auStack_140[0x1c] & auStack_140[0x14] & auStack_140[0xc]) != 0) {
      return;
    }
    iVar2 = 0;
    do {
      *(undefined4 *)((int)auStack_1c8 + iVar2) = *(undefined4 *)((int)auStack_140 + iVar2 + 8);
      *(undefined4 *)((int)auStack_1c8 + iVar2 + 4) =
           *(undefined4 *)((int)auStack_140 + iVar2 + 0xc);
      *(undefined4 *)((int)auStack_1c8 + iVar2 + 8) = *(undefined4 *)((int)auStack_140 + iVar2);
      *(undefined4 *)((int)auStack_1c8 + iVar2 + 0xc) =
           *(undefined4 *)((int)auStack_140 + iVar2 + 4);
      *(undefined1 **)((int)auStack_1c8 + iVar2 + 0x1c) = auStack_148 + iVar2;
      *(undefined4 *)((int)auStack_1c8 + iVar2 + 0x18) = 0xff000000;
      iVar2 = iVar2 + 0x20;
    } while (iVar2 < 0x80);
    auStack_1c8[4] = 0;
    auStack_1c8[5] = 0;
    auStack_1c8[0xc] = 0;
    auStack_1c8[0xd] = 0x3f800000;
    auStack_1c8[0x14] = 0x3f800000;
    auStack_1c8[0x15] = 0x3f800000;
    auStack_1c8[0x1c] = 0x3f800000;
    auStack_1c8[0x1d] = 0;
    if (((auStack_140[0x1c] | auStack_140[0x14] | auStack_140[0xc] | auStack_140[4]) & 0x10) == 0) {
      iVar2 = 4;
      puVar5 = auStack_1c8;
    }
    else {
      iVar2 = thunk_FUN_00495520(auStack_140 + 0x1e,auStack_1c8,4,1);
      if (iVar2 == 0) {
        return;
      }
      puVar5 = auStack_140 + 0x1e;
    }
    uVar8 = 2;
    uVar6 = 5;
    (*DAT_005ccda8)();
    (*DAT_005ccda8)(3,DAT_00522954,uVar6,uVar8);
    thunk_FUN_00439550(puVar5,iVar2);
    return;
  case 2:
    if (param_3[1] < _DAT_004c73c8) {
      return;
    }
    iVar3 = 0;
    iVar2 = param_4;
    if (0 < *param_1) {
      do {
        fVar7 = (float10)thunk_FUN_00417b20();
        thunk_FUN_00417a80(iVar2,iVar2,(double)(fVar7 - (float10)_DAT_004c7070),param_3);
        iVar2 = iVar2 + 0x10;
        iVar3 = iVar3 + 1;
      } while (iVar3 < *param_1);
    }
    break;
  case 3:
    iVar2 = FUN_00417df0(param_1,param_2,param_3,param_4);
    if (iVar2 == 0) {
      return;
    }
    break;
  case 4:
    FUN_00417b50(param_1,param_2,param_3,param_6,
                 ((uint)*(byte *)((int)param_1 + 0xa7) * 0x41) / 0xff);
    return;
  }
  thunk_FUN_00494f00(param_1[6],param_4,&DAT_0057d728,*param_1);
  iVar2 = 0;
  if (0 < *param_1) {
    iVar3 = 0;
    do {
      iVar2 = iVar2 + 1;
      *(undefined4 *)(iVar3 + 0x1c + param_1[6]) = 0xff000000;
      iVar3 = iVar3 + 0x20;
    } while (iVar2 < *param_1);
  }
  uVar8 = 1;
  uVar6 = 1;
  (*DAT_005ccda8)();
  (*DAT_005ccda8)(5,2,uVar6,uVar8);
  (*DAT_005ccda8)(0xf,1);
  uVar6 = 3;
  uVar1 = ((uint)*(byte *)((int)param_1 + 0xa7) * 0x41) / 0xff;
  (*DAT_005ccda8)(3,0);
  if ((char)uVar1 != -1) {
    uVar6 = 2;
  }
  if ((DAT_004dfa41 == '\x01') || (DAT_004dfa41 == '\x02')) {
    thunk_FUN_00414840(param_1,0,uVar1,uVar6);
  }
  else {
    thunk_FUN_00414bd0(param_1,0,uVar1,uVar6);
  }
  (*DAT_005ccda8)();
switchD_004175bb_caseD_0:
  return;
}


