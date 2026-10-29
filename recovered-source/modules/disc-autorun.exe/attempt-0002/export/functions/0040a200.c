/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040a200 FUN_0040a200
 * Signature and identifiers may be inferred. Body: 0040a200-0040a460;0040a463-0040a511
 * Decompiler message: 
 */

void FUN_0040a200(int param_1,int *param_2,double *param_3)

{
  bool bVar1;
  WORD WVar2;
  undefined4 uVar3;
  PCNZCH pCVar4;
  undefined2 extraout_var;
  int iVar5;
  uint uVar6;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  ushort uVar7;
  uint uVar8;
  undefined4 *in_FS_OFFSET;
  undefined **ppuVar9;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined *local_2c;
  undefined *local_28;
  int local_24;
  undefined *local_20;
  byte local_1c;
  byte local_1b;
  char local_1a;
  byte local_19;
  ushort local_18;
  ushort local_16;
  ushort local_14;
  ushort local_12;
  ushort local_10;
  char local_e;
  undefined1 local_d;
  double *local_c;
  int local_8;
  
  puStack_3c = &stack0xfffffffc;
  local_2c = (undefined *)0x0;
  local_28 = (undefined *)0x0;
  local_24 = 0;
  local_20 = (undefined *)0x0;
  puStack_40 = &LAB_0040a512;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  uVar8 = 0;
  local_16 = 0;
  local_18 = 0;
  local_1c = 0;
  local_d = 0;
  local_c = param_3;
  uVar3 = FUN_0040a0c8((int)DAT_0047d4fc);
  local_e = (char)uVar3;
  local_8 = 0;
  if (*DAT_0047d4fc == 'g') {
    FUN_0040a114(param_1,param_2);
    FUN_00403f70(param_1,1,*param_2 - 1,&local_24);
    FUN_00408078(local_24,(int *)&local_20);
    local_8 = FUN_0040a150(local_20);
  }
  else {
    pCVar4 = FUN_0040bb24(&DAT_0040a52c,DAT_0047d4fc);
    if (0 < (int)pCVar4) {
      local_8 = DAT_0047d5d8;
    }
  }
  bVar1 = FUN_00409f70(param_1,param_2,&local_10,(char *)&local_19);
  if (((bVar1) && (uVar3 = FUN_0040a090(param_1,param_2,DAT_0047d4f9), (char)uVar3 != '\0')) &&
     (bVar1 = FUN_00409f70(param_1,param_2,&local_12,&local_1a), bVar1)) {
    uVar3 = FUN_0040a090(param_1,param_2,DAT_0047d4f9);
    if ((char)uVar3 == '\0') {
      WVar2 = FUN_0040935c();
      uVar8 = CONCAT22(extraout_var,WVar2);
      if (local_e == '\x01') {
        local_18 = local_10;
        local_16 = local_12;
      }
      else {
        local_16 = local_10;
        local_18 = local_12;
      }
    }
    else {
      bVar1 = FUN_00409f70(param_1,param_2,&local_14,(char *)&local_1b);
      if (!bVar1) goto LAB_0040a4f7;
      if (local_e == '\0') {
        uVar8 = (uint)local_14;
        local_1c = local_1b;
        local_16 = local_10;
        local_18 = local_12;
      }
      else if (local_e == '\x01') {
        uVar8 = (uint)local_14;
        local_1c = local_1b;
        local_16 = local_12;
        local_18 = local_10;
      }
      else if (local_e == '\x02') {
        uVar8 = (uint)local_10;
        local_1c = local_19;
        local_16 = local_12;
        local_18 = local_14;
      }
      if (local_8 < 1) {
        if (local_1c < 3) {
          WVar2 = FUN_0040935c();
          uVar7 = (short)uVar8 + (short)((int)((uint)WVar2 - (uint)DAT_0047b0d8) / 100) * 100;
          uVar8 = (uint)uVar7;
          if ((DAT_0047b0d8 != 0) && ((int)(uint)uVar7 < (int)((uint)WVar2 - (uint)DAT_0047b0d8))) {
            uVar8 = (uint)(ushort)(uVar7 + 100);
          }
        }
      }
      else {
        uVar8 = FUN_0040a1a4(uVar8,extraout_EDX,extraout_ECX,(int)&stack0xfffffffc);
      }
    }
    FUN_0040a090(param_1,param_2,DAT_0047d4f9);
    FUN_00409f4c(param_1,param_2);
    if ((DAT_0047d5b8 != '\0') && (iVar5 = FUN_00404054("ddd",DAT_0047d4fc), iVar5 != 0)) {
      if ((byte)(*DAT_0047d510 - 0x30U) < 10) {
        FUN_0040a114(param_1,param_2);
      }
      else {
        do {
          while ((iVar5 = FUN_00403d68(param_1), *param_2 <= iVar5 &&
                 (*(char *)(param_1 + -1 + *param_2) != ' '))) {
            *param_2 = *param_2 + 1;
          }
          FUN_00409f4c(param_1,param_2);
          iVar5 = FUN_00403d68(param_1);
          if (iVar5 < *param_2) break;
          ppuVar9 = &local_28;
          uVar6 = FUN_00403d68((int)DAT_0047d508);
          FUN_00403f70(param_1,*param_2,uVar6,(int *)ppuVar9);
          iVar5 = FUN_00407fe4(DAT_0047d508,local_28);
          if (iVar5 == 0) break;
          ppuVar9 = &local_2c;
          uVar6 = FUN_00403d68((int)DAT_0047d50c);
          FUN_00403f70(param_1,*param_2,uVar6,(int *)ppuVar9);
          iVar5 = FUN_00407fe4(DAT_0047d50c,local_2c);
        } while (iVar5 != 0);
      }
    }
    local_d = FUN_00409108(uVar8,local_16,local_18,local_c);
  }
LAB_0040a4f7:
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_0040a519;
  puStack_40 = (undefined1 *)0x40a511;
  FUN_00403b0c((int *)&local_2c,4);
  return;
}

