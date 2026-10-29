/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044daec FUN_0044daec
 * Signature and identifiers may be inferred. Body: 0044daec-0044dbb4
 * Decompiler message: 
 */

void FUN_0044daec(int *param_1)

{
  uint *puVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  uint *local_c;
  int local_8;
  
  puStack_1c = &stack0xfffffffc;
  local_c = (uint *)0x0;
  puStack_20 = &LAB_0044dbb5;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  iVar2 = (**(code **)(*(int *)param_1[0x7f] + 0x14))();
  FUN_0044d9e8(param_1,iVar2);
  if (-1 < *(int *)(param_1[0x7e] + 8) + -1) {
    iVar2 = 0;
    local_8 = *(int *)(param_1[0x7e] + 8);
    do {
      (**(code **)(*(int *)param_1[0x7f] + 0xc))((int *)param_1[0x7f],iVar2,&local_c);
      puVar1 = local_c;
      iVar3 = FUN_0040f860((undefined4 *)param_1[0x7e],iVar2);
      FUN_0042c2ec(iVar3,puVar1);
      iVar2 = iVar2 + 1;
      local_8 = local_8 + -1;
    } while (local_8 != 0);
  }
  if (-1 < param_1[0x80]) {
    *(undefined1 *)((int)param_1 + 0x209) = 1;
    piVar4 = (int *)FUN_0040f860((undefined4 *)param_1[0x7e],param_1[0x80]);
    (**(code **)(*piVar4 + 0xb8))(piVar4,1);
    *(undefined1 *)((int)param_1 + 0x209) = 0;
  }
  FUN_0044d7a4(param_1);
  (**(code **)(*param_1 + 0x74))();
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0044dbbc;
  puStack_20 = (undefined1 *)0x44dbb4;
  FUN_00403ae8((int *)&local_c);
  return;
}

