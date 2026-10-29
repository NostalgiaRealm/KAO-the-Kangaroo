/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00459ef0 FUN_00459ef0
 * Signature and identifiers may be inferred. Body: 00459ef0-0045a2a4;0045a2ec-0045a2f5
 * Decompiler message: 
 */

int * FUN_00459ef0(int *param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  HPALETTE pHVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar7;
  undefined4 uStack_2d0;
  undefined1 *puStack_2cc;
  undefined1 *puStack_2c8;
  undefined4 uStack_2b4;
  undefined1 *puStack_2b0;
  undefined1 *puStack_2ac;
  undefined4 uStack_2a8;
  undefined1 *puStack_2a4;
  undefined1 *puStack_2a0;
  undefined4 local_290 [4];
  undefined4 local_280 [39];
  undefined4 local_1e4;
  char local_1e0;
  undefined4 local_1dc;
  int local_1d8 [2];
  int local_1d0;
  int local_1b0;
  int local_19c;
  undefined4 local_194;
  undefined4 local_184;
  undefined4 local_180;
  undefined4 local_16c;
  uint local_168;
  int local_15c;
  int local_154;
  uint local_150;
  int local_14c;
  char local_11;
  int local_10;
  int *local_c;
  int *local_8;
  
  local_c = (int *)param_1[9];
  if (local_c == (int *)0x0) {
    puStack_2a0 = (undefined1 *)0x459f22;
    local_8 = param_1;
    piVar1 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',param_3);
    local_8[9] = (int)piVar1;
    local_c = (int *)local_8[9];
    local_11 = '\x01';
    puStack_2a0 = (undefined1 *)0x459f43;
    FUN_00459728((int)local_8,local_280);
    puStack_2a4 = &LAB_0045a2e5;
    uStack_2a8 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_2a8;
    puStack_2b0 = &LAB_0045a2b6;
    uStack_2b4 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_2b4;
    puStack_2ac = &stack0xfffffffc;
    puStack_2a0 = &stack0xfffffffc;
    FUN_0041d01c((int *)local_8[9],(HANDLE)0x0);
    if ((*(char *)((int)local_8 + 0x36) == '\x01') || (local_1b0 == 1)) {
      FUN_0041d3c0((int *)local_8[9],3);
    }
    else {
      FUN_0041d3c0((int *)local_8[9],6);
    }
    puStack_2c8 = (undefined1 *)0x459fb2;
    FUN_0040ede8(0,0,0,local_290,0);
    puStack_2c8 = (undefined1 *)0x459fcc;
    FUN_00403020(local_8,local_8,0);
    puStack_2cc = &LAB_0045a2a5;
    uStack_2d0 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_2d0;
    pHVar2 = (HPALETTE)local_8[0xc];
    puStack_2c8 = &stack0xfffffffc;
    if (pHVar2 != (HPALETTE)0x0) {
      if (*(char *)((int)local_8 + 0x36) == '\x01') {
        puStack_2c8 = &stack0xfffffffc;
        FUN_00459e68((int)local_1d8,pHVar2);
        pHVar2 = FUN_0041bcc4((HPALETTE)local_8[0xc]);
        (**(code **)(*(int *)local_8[9] + 0x38))((int *)local_8[9],pHVar2);
        local_11 = '\0';
      }
      else {
        puStack_2c8 = &stack0xfffffffc;
        DeleteObject(pHVar2);
        local_8[0xc] = 0;
      }
    }
    FUN_0045bfc4(local_1d8);
    piVar1 = (int *)local_8[9];
    FUN_0041d01c(piVar1,(HANDLE)0x0);
    (**(code **)(*piVar1 + 0x40))(piVar1,local_16c);
    (**(code **)(*piVar1 + 0x34))(piVar1,local_168);
    local_10 = FUN_0041c608((int)piVar1,0);
    iVar3 = FUN_0041c608((int)piVar1,1);
    uVar4 = iVar3 - local_10;
    if (((int)uVar4 < 1) || (iVar3 = local_15c, (uVar4 & 3) != 0)) {
      iVar3 = 1;
    }
    if (local_19c != 0) {
      while (iVar5 = FUN_0045ab20(local_1d8), iVar5 != 2) {
        FUN_0045c284(local_1d8,local_14c);
        if ((((*(int *)(local_1d0 + 0xc) == 0) && (local_154 != 0)) &&
            (uVar6 = FUN_0041c584(local_8[9]), (char)uVar6 == '\x03')) && (local_11 != '\0')) {
          uVar6 = FUN_00459dc0((int)local_1d8);
          (**(code **)(*(int *)local_8[9] + 0x38))((int *)local_8[9],uVar6);
          *(undefined1 *)((int)local_8 + 0x1a) = 1;
        }
        local_10 = FUN_0041c608(local_8[9],0);
        while (local_150 < local_168) {
          iVar5 = FUN_0045c148(local_1d8,&local_10,iVar3);
          local_10 = local_10 + uVar4 * iVar5;
        }
        FUN_0045c2e4(local_1d8);
      }
      local_194 = local_1e4;
      local_184 = local_1dc;
      if (local_1e0 != '\0') {
        local_180 = 0xffffffff;
        local_154 = 0;
      }
      FUN_0045c284(local_1d8,local_14c);
      local_10 = FUN_0041c608(local_8[9],0);
    }
    if (((local_19c == 0) || (local_1e0 != '\0')) && ((local_154 != 0 && (local_11 != '\0')))) {
      uVar6 = FUN_00459dc0((int)local_1d8);
      (**(code **)(*(int *)local_8[9] + 0x38))((int *)local_8[9],uVar6);
      *(undefined1 *)((int)local_8 + 0x1a) = 1;
      local_10 = FUN_0041c608(local_8[9],0);
    }
    while (local_150 < local_168) {
      iVar5 = FUN_0045c148(local_1d8,&local_10,iVar3);
      local_10 = local_10 + uVar4 * iVar5;
    }
    if (local_19c != 0) {
      FUN_0045c2e4(local_1d8);
    }
    FUN_0045ac34(local_1d8);
    *in_FS_OFFSET = uStack_2d0;
    puStack_2c8 = &LAB_0045a2ac;
    puStack_2cc = (undefined1 *)0x45a24d;
    iVar3 = FUN_0040ae38();
    if (iVar3 == 0) {
      puStack_2cc = (undefined1 *)0x64;
    }
    else {
      puStack_2cc = (undefined1 *)0x0;
    }
    uStack_2d0 = CONCAT31((int3)((uint)local_8 >> 8),*(undefined1 *)((int)local_8 + 0x1a));
    FUN_0040ede8(0,0,0,local_290,0);
    puVar7 = local_290;
    uVar6 = 0;
    FUN_00403020(local_8,local_8,CONCAT31((int3)((uint)extraout_ECX >> 8),2));
    if (*(char *)((int)local_8 + 0x1a) != '\0') {
      local_8 = (int *)(**(code **)(*local_8 + 0x10))(local_8,local_8,*local_8,uVar6,puVar7);
    }
    return local_8;
  }
  return local_c;
}

