/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045a4a8 FUN_0045a4a8
 * Signature and identifiers may be inferred. Body: 0045a4a8-0045a5bd;0045a5c5-0045a5dd
 * Decompiler message: 
 */

void FUN_0045a4a8(int *param_1,int param_2,int *param_3)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 extraout_ECX;
  int iVar3;
  undefined **ppuVar4;
  undefined4 *in_FS_OFFSET;
  byte bVar5;
  undefined4 uStack_25c;
  undefined1 *puStack_258;
  undefined1 *puStack_254;
  undefined4 *local_242 [6];
  undefined4 local_22a;
  undefined4 local_226;
  int local_21e;
  undefined4 local_80 [29];
  int *local_c;
  int *local_8;
  
  bVar5 = 0;
  puStack_254 = (undefined1 *)0x45a4c4;
  local_c = param_3;
  local_8 = param_1;
  FUN_0045a454((int)param_1,param_2,param_3);
  puStack_254 = (undefined1 *)0x45a4cf;
  FUN_00402e44((int *)local_8[9]);
  local_8[9] = 0;
  iVar2 = local_8[8];
  puStack_254 = (undefined1 *)0x45a4e9;
  puVar1 = (undefined4 *)
           FUN_00402e14((int *)&PTR_reviewed_launcher_004117c4_0040e794,'\x01',extraout_ECX);
  *(undefined4 **)(iVar2 + 8) = puVar1;
  puStack_254 = (undefined1 *)0x45a4f6;
  (**(code **)*puVar1)(puVar1,param_2);
  puStack_254 = (undefined1 *)0x45a506;
  FUN_004113d4(local_c,*(undefined4 *)(*(int *)(iVar2 + 8) + 4),param_2);
  if (0 < param_2) {
    ppuVar4 = &PTR_FUN_0047bc48;
    puVar1 = local_80;
    for (iVar3 = 0x1d; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar1 = *ppuVar4;
      ppuVar4 = ppuVar4 + (uint)bVar5 * -2 + 1;
      puVar1 = puVar1 + (uint)bVar5 * -2 + 1;
    }
    local_242[0] = local_80;
    puStack_254 = (undefined1 *)0x45a53b;
    FUN_0045a7b0((int *)local_242,0x3d,0x1c2);
    puStack_258 = &LAB_0045a5be;
    uStack_25c = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_25c;
    puStack_254 = &stack0xfffffffc;
    FUN_00411390(*(int **)(iVar2 + 8),0);
    FUN_0045bf58((int)local_242,*(undefined4 *)(iVar2 + 8));
    FUN_0045aab4((int *)local_242,-1);
    *(undefined4 *)(iVar2 + 0x10) = local_22a;
    *(undefined4 *)(iVar2 + 0xc) = local_226;
    *(bool *)(iVar2 + 0x14) = local_21e == 1;
    iVar2 = FUN_0045ac00((int *)local_242);
    *(bool *)((int)local_8 + 0x39) = iVar2 != 0;
    *in_FS_OFFSET = uStack_25c;
    puStack_254 = (undefined1 *)0x45a5c5;
    puStack_258 = (undefined1 *)0x45a5bd;
    FUN_0045a878((int)local_242);
    return;
  }
  *(undefined1 *)((int)local_8 + 0x1a) = 1;
  puStack_254 = (undefined1 *)0x45a5d7;
  (**(code **)(*local_8 + 0x10))(local_8,local_8);
  return;
}

