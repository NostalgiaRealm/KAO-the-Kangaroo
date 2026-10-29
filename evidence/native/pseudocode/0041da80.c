// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0041da80

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0041da80(undefined4 *param_1)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  float local_a4;
  float local_a0;
  float local_9c;
  float local_98;
  float local_94;
  float local_90;
  undefined4 local_8c;
  float local_88;
  undefined4 local_84;
  undefined1 local_80 [4];
  float local_7c;
  undefined1 local_74 [12];
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_30;
  undefined4 local_20;
  
  uVar1 = thunk_FUN_0043c500(*param_1,param_1[0xc]);
  thunk_FUN_0043c540(*param_1,&local_98,&local_a4,param_1[0xc],(uint)param_1[0xd] % uVar1);
  iVar2 = DAT_00523868;
  local_98 = local_98 * _DAT_004c749c;
  local_94 = local_94 * _DAT_004c749c;
  local_90 = local_90 * _DAT_004c749c;
  local_8c = (&DAT_00513c48)[DAT_00523868 * 0xb8];
  local_a4 = local_a4 * _DAT_004c749c;
  local_88 = (float)(&DAT_00513c4c)[DAT_00523868 * 0xb8];
  local_84 = (&DAT_00513c50)[DAT_00523868 * 0xb8];
  local_a0 = local_a0 * _DAT_004c749c;
  local_9c = local_9c * _DAT_004c749c;
  uVar1 = thunk_FUN_0043c500((&DAT_00513c40)[DAT_00523868 * 0xb8],
                             (&DAT_00513c70)[DAT_00523868 * 0xb8]);
  thunk_FUN_0043c540((&DAT_00513c40)[iVar2 * 0xb8],local_74,local_80,(&DAT_00513c70)[iVar2 * 0xb8],
                     (uint)(&DAT_00513c74)[iVar2 * 0xb8] % uVar1);
  local_88 = local_88 + local_7c;
  iVar2 = thunk_FUN_00407a60(&local_98,&local_a4,param_1 + 2,&local_8c,
                             (float)param_1[9] + (float)_DAT_004c7258);
  if ((iVar2 != 0) && (DAT_005238b8 == 0)) {
    if (((&DAT_00513ca0)[DAT_00523868 * 0x2e0] != 'A') && (DAT_004cf1b0 == -1)) {
      thunk_FUN_00408660(&DAT_00513c40 + DAT_00523868 * 0xb8,0);
      local_20 = 0;
      local_30 = 0x44d;
      iVar5 = DAT_00523868 * 0x2e0;
      local_68 = *(undefined4 *)(&DAT_00513db8 + iVar5);
      local_64 = *(undefined4 *)(&DAT_00513dbc + iVar5);
      local_60 = *(undefined4 *)(&DAT_00513dc0 + iVar5);
      DAT_004cf1b0 = thunk_FUN_004764e0(0x2d,&local_68,0,0);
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


