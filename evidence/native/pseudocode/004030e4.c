// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004030e4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00408a40(undefined4 *param_1,undefined4 param_2,float param_3)

{
  float fVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  float afStack_90 [6];
  float fStack_78;
  float fStack_74;
  float fStack_70;
  float afStack_6c [9];
  undefined4 uStack_48;
  short sStack_44;
  short sStack_42;
  short sStack_40;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_4;
  
  iVar2 = thunk_FUN_0043c600(*param_1);
  if (iVar2 == 0) {
    thunk_FUN_0042ec60(s_no_particle_emiters____004cd634);
  }
  sStack_44 = *(short *)(param_1 + 5) << 3;
  sStack_42 = (*(short *)(param_1 + 6) + 0x1000) * 8;
  uStack_14 = param_1[2];
  sStack_40 = *(short *)(param_1 + 7) << 3;
  uStack_10 = param_1[3];
  uStack_c = param_1[4];
  uStack_4 = param_1[8];
  uStack_48 = 0x24;
  uVar3 = thunk_FUN_0043c500(*param_1,param_1[0xc],&uStack_48);
  thunk_FUN_0043c630(*param_1,afStack_90,param_2,param_1[0xc],(uint)param_1[0xd] % uVar3);
  uVar3 = thunk_FUN_0043c500(*param_1,param_1[0xc],&uStack_48);
  thunk_FUN_0043c630(*param_1,afStack_6c,param_2,param_1[0xc],(param_1[0xd] + 1) % uVar3);
  fVar1 = (float)_DAT_004c7070 - param_3;
  iVar2 = 0;
  do {
    iVar4 = iVar2 + 0xc;
    *(float *)((int)afStack_90 + iVar2) = fVar1 * *(float *)((int)afStack_90 + iVar2);
    *(float *)((int)afStack_90 + iVar2 + 4) = fVar1 * *(float *)((int)afStack_90 + iVar2 + 4);
    *(float *)((int)afStack_90 + iVar2 + 8) = fVar1 * *(float *)((int)afStack_90 + iVar2 + 8);
    *(float *)((int)afStack_6c + iVar2) = param_3 * *(float *)((int)afStack_6c + iVar2);
    *(float *)((int)afStack_6c + iVar2 + 4) = param_3 * *(float *)((int)afStack_6c + iVar2 + 4);
    *(float *)((int)afStack_6c + iVar2 + 8) = param_3 * *(float *)((int)afStack_6c + iVar2 + 8);
    *(float *)((int)afStack_90 + iVar2) =
         *(float *)((int)afStack_6c + iVar2) + *(float *)((int)afStack_90 + iVar2);
    *(float *)((int)afStack_90 + iVar2 + 4) =
         *(float *)((int)afStack_90 + iVar2 + 4) + *(float *)((int)afStack_6c + iVar2 + 4);
    *(float *)((int)afStack_90 + iVar2 + 8) =
         *(float *)((int)afStack_90 + iVar2 + 8) + *(float *)((int)afStack_6c + iVar2 + 8);
    iVar2 = iVar4;
  } while (iVar4 < 0x24);
  afStack_90[0] = (afStack_90[3] + afStack_90[0] + fStack_78) * _DAT_004c7138;
  afStack_90[1] = (fStack_74 + afStack_90[4] + afStack_90[1]) * _DAT_004c7138;
  param_1[0x5e] = afStack_90[0];
  afStack_90[2] = (fStack_70 + afStack_90[5] + afStack_90[2]) * _DAT_004c7138;
  param_1[0x5f] = afStack_90[1];
  param_1[0x60] = afStack_90[2];
  param_1[0x61] = afStack_90[0] + (float)param_1[0x7e];
  param_1[0x62] = afStack_90[1] + (float)param_1[0x7f];
  param_1[99] = afStack_90[2] + (float)param_1[0x80];
  param_1[100] = afStack_90[0] + (float)param_1[0x81];
  param_1[0x65] = afStack_90[1] + (float)param_1[0x82];
  param_1[0x66] = afStack_90[2] + (float)param_1[0x83];
  uVar3 = thunk_FUN_0043c500(*param_1,param_1[0xc],&uStack_48);
  thunk_FUN_0043c630(*param_1,afStack_90,param_2,param_1[0xc],(uint)param_1[0xd] % uVar3);
  param_1[0x67] =
       (fStack_70 - afStack_90[2]) * (afStack_90[4] - afStack_90[1]) -
       (fStack_74 - afStack_90[1]) * (afStack_90[5] - afStack_90[2]);
  param_1[0x68] =
       (fStack_78 - afStack_90[0]) * (afStack_90[5] - afStack_90[2]) -
       (fStack_70 - afStack_90[2]) * (afStack_90[3] - afStack_90[0]);
  param_1[0x69] =
       (fStack_74 - afStack_90[1]) * (afStack_90[3] - afStack_90[0]) -
       (fStack_78 - afStack_90[0]) * (afStack_90[4] - afStack_90[1]);
  fVar1 = SQRT((float)param_1[0x69] * (float)param_1[0x69] +
               (float)param_1[0x68] * (float)param_1[0x68] +
               (float)param_1[0x67] * (float)param_1[0x67]);
  if (_DAT_004c7084 < fVar1) {
    fVar1 = _DAT_004c707c / fVar1;
    param_1[0x67] = fVar1 * (float)param_1[0x67];
    param_1[0x68] = fVar1 * (float)param_1[0x68];
    param_1[0x69] = fVar1 * (float)param_1[0x69];
  }
  param_1[0x67] = (float)param_1[0x67] * _DAT_004c70e0;
  param_1[0x68] = (float)param_1[0x68] * _DAT_004c70e0;
  param_1[0x69] = (float)param_1[0x69] * _DAT_004c70e0;
  param_1[0x67] = (float)param_1[0x5e] + (float)param_1[0x67];
  param_1[0x68] = (float)param_1[0x5f] + (float)param_1[0x68];
  param_1[0x69] = (float)param_1[0x60] + (float)param_1[0x69];
  return;
}


