/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00478c98 FUN_00478c98
 * Signature and identifiers may be inferred. Body: 00478c98-00478eb7
 * Decompiler message: 
 */

void FUN_00478c98(int param_1,int *param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  uint *local_1c;
  undefined4 *local_18;
  undefined **local_14;
  int local_10;
  int local_c;
  char local_5;
  
  puStack_2c = &stack0xfffffffc;
  local_1c = (uint *)0x0;
  local_18 = (undefined4 *)0x0;
  puStack_30 = &LAB_00478eb8;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_5 = '\x01';
  piVar1 = (int *)FUN_00402fd4(param_2,(int)&LAB_00420d3c);
  FUN_0042c448((int)piVar1,0xff);
  FUN_00402fd4(param_2,(int)&LAB_00420d3c);
  FUN_0042482c(piVar1,0);
  FUN_00402fd4(param_2,(int)&LAB_00420d3c);
  FUN_0042c2ec((int)piVar1,(uint *)0x0);
  FUN_00402fd4(param_2,(int)&LAB_00420d3c);
  FUN_0042482c(piVar1,1);
  FUN_00402fd4(param_2,(int)&LAB_00420d3c);
  (**(code **)(*piVar1 + 0x78))();
  local_10 = *(int *)(param_1 + 0x410);
  (**(code **)(local_10 + 0x18))();
  while (local_5 != '\0') {
    (**(code **)(local_10 + 0x28))();
    local_c = 0;
    local_14 = &PTR_s_undef_0047c574;
    do {
      if (*(char *)(*(int *)(local_10 + 0xc) + local_c) != '\0') {
        local_5 = '\0';
        piVar1 = (int *)FUN_00402fd4(param_2,(int)&LAB_00420d3c);
        uVar4 = 1;
        FUN_0042482c(piVar1,0);
        FUN_00402fd4(param_2,(int)&LAB_00420d3c);
        FUN_0042c2ec((int)piVar1,(uint *)*local_14);
        FUN_00402fd4(param_2,(int)&LAB_00420d3c);
        iVar3 = piVar1[3];
        FUN_00402fd4(param_2,(int)&LAB_00420d3c);
        FUN_0042c2bc((int)piVar1,(int *)&local_18);
        FUN_00403b3c((int *)(&DAT_0047d8f0 + iVar3 * 4),local_18);
        FUN_00402fd4(param_2,(int)&LAB_00420d3c);
        FUN_0042482c(piVar1,1);
        iVar3 = 1;
        piVar1 = &DAT_0047d8f4;
        do {
          iVar2 = FUN_00402fd4(param_2,(int)&LAB_00420d3c);
          FUN_0042c2bc(iVar2,(int *)&local_1c);
          FUN_00403e78(local_1c,(uint *)*piVar1);
          if ((bool)uVar4) {
            iVar2 = FUN_00402fd4(param_2,(int)&LAB_00420d3c);
            if (iVar3 != *(int *)(iVar2 + 0xc)) {
              FUN_00403b3c(piVar1,(undefined4 *)"UNDEFINED");
              FUN_00479630(DAT_0047d92c);
            }
          }
          iVar3 = iVar3 + 1;
          piVar1 = piVar1 + 1;
          uVar4 = iVar3 == 0xf;
        } while (!(bool)uVar4);
      }
      local_c = local_c + 1;
      local_14 = local_14 + 1;
    } while (local_c != 0x114);
  }
  (**(code **)(local_10 + 0x1c))();
  piVar1 = (int *)FUN_00402fd4(param_2,(int)&LAB_00420d3c);
  FUN_0042c448((int)piVar1,-0x7ffffffb);
  FUN_00402fd4(param_2,(int)&LAB_00420d3c);
  (**(code **)(*piVar1 + 0x78))();
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_00478ebf;
  puStack_30 = (undefined1 *)0x478eb7;
  FUN_00403b0c((int *)&local_1c,2);
  return;
}

