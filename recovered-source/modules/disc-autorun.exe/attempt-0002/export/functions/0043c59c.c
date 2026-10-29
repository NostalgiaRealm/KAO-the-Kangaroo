/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043c59c FUN_0043c59c
 * Signature and identifiers may be inferred. Body: 0043c59c-0043c77d
 * Decompiler message: 
 */

void FUN_0043c59c(int *param_1,int *param_2,int *param_3,int *param_4)

{
  bool bVar1;
  char cVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  byte bVar7;
  uint *in_FS_OFFSET;
  bool bVar8;
  undefined1 uVar9;
  uint uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 *local_28;
  tagRECT local_24;
  int local_14;
  int local_10;
  int *local_c;
  int *local_8;
  
  puStack_38 = &stack0xfffffffc;
  local_28 = (undefined4 *)0x0;
  local_14 = 0;
  puStack_3c = &LAB_0043c77e;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&uStack_40;
  local_c = param_2;
  local_8 = param_3;
  piVar3 = (int *)FUN_00403020(param_1,param_2,param_3);
  uVar4 = FUN_00402fbc(piVar3,(int)&PTR_FUN_00439b28);
  bVar8 = (char)uVar4 == '\0';
  if (bVar8) {
    uVar9 = 1;
  }
  else {
    uVar9 = bVar8;
    FUN_0043c550();
  }
  bVar8 = !bVar8;
  iVar5 = thunk_FUN_0043ceb8((int)param_1);
  local_10 = FUN_0043c520((int)param_1);
  FUN_00403e78((uint *)param_1[9],(uint *)&LAB_0043c798);
  if ((bool)uVar9) {
    *param_4 = 5;
    *local_8 = -2;
    bVar1 = false;
  }
  else if ((local_10 == 0) || ((0x7fffffff < (uint)param_1[0xd] && (bVar8)))) {
    if ((param_1[0x10] == 0) ||
       (cVar2 = (**(code **)(*(int *)param_1[0x10] + 0x1c))(), cVar2 != '\0')) {
      *local_8 = -7;
      bVar1 = false;
    }
    else {
      *local_8 = 0x10;
      if (!bVar8) {
        *param_4 = 0x10;
      }
      bVar1 = true;
    }
  }
  else {
    *local_8 = *(int *)(local_10 + 0x28);
    if (!bVar8) {
      *param_4 = *(int *)(local_10 + 0x24);
    }
    bVar1 = true;
  }
  if ((bVar1) && (!bVar8)) {
    *local_8 = *local_8 + 0xf;
  }
  if (!bVar8) {
    *param_4 = *param_4 + 3;
  }
  FUN_00402abc(&local_24.left,0x10,0);
  if (iVar5 == 0) {
    uVar4 = FUN_00402fbc((int *)0x0,(int)&PTR_FUN_00439e00);
    bVar7 = bRam00000050;
    if ((char)uVar4 == '\0') {
      bVar7 = 0;
    }
  }
  else {
    bVar7 = 0;
  }
  if (*(ushort *)(param_1 + 0x15) == 0) {
    FUN_00403b80(&local_14,param_1[9]);
  }
  else {
    FUN_0043a23c(*(ushort *)(param_1 + 0x15),(int *)&local_28);
    FUN_00403db4(&local_14,(undefined4 *)param_1[9],local_28);
  }
  uVar6 = (uint)(*(ushort *)(&DAT_0047b904 + (uint)bVar7 * 2) | 0x560);
  FUN_0043b088((int)param_1,local_c,local_14,uVar6,'\0',&local_24);
  *local_8 = *local_8 + (local_24.right - local_24.left) + 7;
  if (*(short *)((int)param_1 + 0x9a) != 0) {
    (*(code *)param_1[0x26])(param_1[0x27],param_1,local_c,param_4,local_8);
  }
  *in_FS_OFFSET = uVar6;
  FUN_00403ae8((int *)&local_28);
  FUN_00403ae8(&local_14);
  return;
}

