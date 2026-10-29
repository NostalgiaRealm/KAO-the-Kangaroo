// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004023fb

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_0041da80(undefined4 *param_1)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  float fStack_a4;
  float fStack_a0;
  float fStack_9c;
  float fStack_98;
  float fStack_94;
  float fStack_90;
  undefined4 uStack_8c;
  float fStack_88;
  undefined4 uStack_84;
  undefined1 auStack_80 [4];
  float fStack_7c;
  undefined1 auStack_74 [12];
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_30;
  undefined4 uStack_20;
  
  uVar1 = thunk_FUN_0043c500(*param_1,param_1[0xc]);
  thunk_FUN_0043c540(*param_1,&fStack_98,&fStack_a4,param_1[0xc],(uint)param_1[0xd] % uVar1);
  iVar2 = DAT_00523868;
  fStack_98 = fStack_98 * _DAT_004c749c;
  fStack_94 = fStack_94 * _DAT_004c749c;
  fStack_90 = fStack_90 * _DAT_004c749c;
  uStack_8c = (&DAT_00513c48)[DAT_00523868 * 0xb8];
  fStack_a4 = fStack_a4 * _DAT_004c749c;
  fStack_88 = (float)(&DAT_00513c4c)[DAT_00523868 * 0xb8];
  uStack_84 = (&DAT_00513c50)[DAT_00523868 * 0xb8];
  fStack_a0 = fStack_a0 * _DAT_004c749c;
  fStack_9c = fStack_9c * _DAT_004c749c;
  uVar1 = thunk_FUN_0043c500((&DAT_00513c40)[DAT_00523868 * 0xb8],
                             (&DAT_00513c70)[DAT_00523868 * 0xb8]);
  thunk_FUN_0043c540((&DAT_00513c40)[iVar2 * 0xb8],auStack_74,auStack_80,
                     (&DAT_00513c70)[iVar2 * 0xb8],(uint)(&DAT_00513c74)[iVar2 * 0xb8] % uVar1);
  fStack_88 = fStack_88 + fStack_7c;
  iVar2 = thunk_FUN_00407a60(&fStack_98,&fStack_a4,param_1 + 2,&uStack_8c,
                             (float)param_1[9] + (float)_DAT_004c7258);
  if ((iVar2 != 0) && (DAT_005238b8 == 0)) {
    if (((&DAT_00513ca0)[DAT_00523868 * 0x2e0] != 'A') && (DAT_004cf1b0 == -1)) {
      thunk_FUN_00408660(&DAT_00513c40 + DAT_00523868 * 0xb8,0);
      uStack_20 = 0;
      uStack_30 = 0x44d;
      iVar5 = DAT_00523868 * 0x2e0;
      uStack_68 = *(undefined4 *)(&DAT_00513db8 + iVar5);
      uStack_64 = *(undefined4 *)(&DAT_00513dbc + iVar5);
      uStack_60 = *(undefined4 *)(&DAT_00513dc0 + iVar5);
      DAT_004cf1b0 = thunk_FUN_004764e0(0x2d,&uStack_68,0,0);
    }
    uVar3 = thunk_FUN_0049e5c0(s_charact_100ton_004cf508,1,0,0,0,0,0);
    thunk_FUN_0049e620(uVar3);
    iVar5 = DAT_00523868;
    DAT_005238b8 = 1;
    iVar4 = DAT_00523868 * 0x2e0;
    (&DAT_00513c70)[DAT_00523868 * 0xb8] = *(undefined4 *)(&DAT_00513cd0 + iVar4);
    (&DAT_00513e68)[iVar5 * 0xb8] = 3;
    (&DAT_00513c74)[iVar5 * 0xb8] = 0;
    (&DAT_00513ca0)[iVar4] = 0x41;
    (&DAT_00513d58)[iVar5 * 0xb8] = 0;
  }
  return iVar2;
}


