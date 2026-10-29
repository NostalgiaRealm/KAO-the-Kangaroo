/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046d430 FUN_0046d430
 * Signature and identifiers may be inferred. Body: 0046d430-0046e332
 * Decompiler message: 
 */

void FUN_0046d430(int *param_1,undefined4 param_2)

{
  byte bVar1;
  uint ***pppuVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  int *piVar6;
  uint *puVar7;
  int iVar8;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  int extraout_ECX_03;
  int extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  char cVar9;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 uVar10;
  undefined *unaff_EBX;
  uint uVar11;
  uint ****unaff_EDI;
  int *in_FS_OFFSET;
  undefined1 uVar12;
  undefined1 uVar13;
  undefined4 *local_e4;
  byte *local_e0;
  uint *local_dc;
  byte *local_d8;
  byte *local_d4;
  byte *local_d0;
  char *local_cc;
  char *local_c8;
  undefined4 *local_c4;
  undefined *local_c0;
  undefined4 *local_bc;
  undefined *local_b8;
  undefined4 *local_b4;
  int local_b0;
  byte *local_ac;
  byte *local_a8;
  undefined4 *local_a4;
  undefined4 *local_a0;
  undefined4 *local_9c;
  byte *local_98;
  byte *local_94;
  byte *local_90;
  byte *local_8c;
  uint *local_88;
  uint *local_84;
  undefined4 *local_80;
  undefined4 *local_7c;
  int local_78;
  int local_74;
  undefined4 *local_70;
  uint ***local_6c;
  uint ***local_68;
  uint *local_64;
  uint ***local_60;
  byte *local_5c;
  byte *local_58;
  uint **local_54;
  uint ***local_50;
  char ***local_4c;
  uint **local_48;
  uint ***local_44;
  char ***local_40;
  uint **local_3c;
  uint ***local_38;
  char ***local_34;
  undefined4 *local_30;
  undefined4 *puVar14;
  char *pcVar15;
  uint **ppuVar16;
  char ***pppcVar17;
  uint ***local_24;
  uint *local_20;
  uint **local_1c;
  int *local_c;
  
  local_1c = (uint **)&stack0xfffffffc;
  iVar8 = 0x1c;
  do {
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  cVar9 = (char)param_2;
  local_20 = (uint *)&LAB_0046e333;
  local_24 = (uint ***)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  FUN_0042b8d4(param_1,CONCAT31((int3)((uint)param_2 >> 8),5),0);
  param_1[0x57] = 0;
  *(undefined1 *)(param_1 + 0x56) = 1;
  if (cVar9 == '\0') {
    local_30 = (undefined4 *)0x46d695;
    piVar3 = FUN_004118c4((int *)&PTR_reviewed_launcher_004113d0_0040e804,'\x01',DAT_0047d4d8,"INI",
                          (undefined *)param_1[0x70]);
    FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&local_44);
    FUN_00408584((undefined *)local_44,(int *)&local_40);
    pcVar15 = (char *)param_1[0x70];
    local_30 = (undefined4 *)&DAT_0046e478;
    local_34 = (char ***)0x46d6cf;
    FUN_00403e28(param_1 + 0x6f,3);
    local_34 = (char ***)0x46d6dc;
    FUN_00411700((int)piVar3,(undefined *)param_1[0x6f]);
    local_34 = (char ***)0x46d6e3;
    FUN_00402e44(piVar3);
    local_34 = (char ***)0x46d6f5;
    local_c = FUN_0044e95c((int *)&PTR_FUN_0044e900,'\x01',(undefined4 *)param_1[0x6f]);
    local_34 = (char ***)0x0;
    local_38 = (uint ***)0x46d70c;
    iVar8 = (**(code **)(*local_c + 8))(local_c,"Version",&DAT_0046e34c);
    param_1[0x71] = iVar8;
    uVar12 = iVar8 == DAT_0047c548;
    pppcVar17 = local_40;
    if (iVar8 < DAT_0047c548) {
      local_38 = (uint ***)0x46d726;
      FUN_0044e604((uint *)"Skin File is an old version.\rPlease use skin builder to update it.");
      pppcVar17 = local_40;
    }
    local_38 = (uint ***)0x0;
    local_3c = (uint **)&stack0xffffffe8;
    local_40 = (char ***)0x46d73d;
    (**(code **)*local_c)(local_c,"BITMAPINFO","MaskBitmap");
    local_44 = &local_1c;
    local_48 = (uint **)0x46d756;
    local_40 = (char ***)unaff_EDI;
    (**(code **)*local_c)(local_c,"BITMAPINFO","MouseUpBitmap");
    local_48 = local_1c;
    local_4c = (char ***)&local_24;
    local_50 = (uint ***)0x46d76f;
    (**(code **)*local_c)(local_c,"BITMAPINFO","MouseDownBitmap");
    local_50 = local_24;
    local_54 = &local_20;
    local_58 = (byte *)0x46d788;
    (**(code **)*local_c)(local_c,"BITMAPINFO","MouseOnBitmap");
    local_58 = (byte *)0x0;
    local_5c = &stack0xffffffd8;
    local_60 = (uint ***)0x46d79f;
    (**(code **)*local_c)(local_c,"BITMAPINFO","NumbersBitmap");
    local_60 = (uint ***)0x0;
    local_64 = (uint *)&stack0xffffffd4;
    local_68 = (uint ***)0x46d7b6;
    (**(code **)*local_c)(local_c,"BITMAPINFO","TextBitmap");
    local_68 = (uint ***)0x46d7c1;
    FUN_00403e78(local_20,(uint *)local_24);
    if ((bool)uVar12) {
      *(undefined1 *)(param_1 + 0x56) = 0;
    }
    local_68 = (uint ***)0x0;
    local_6c = (uint ***)0x46d7de;
    pppuVar2 = (uint ***)(**(code **)(*local_c + 8))(local_c,"HOTAREAINFO","Count");
    local_64 = (uint *)0x46d7f7;
    local_60 = pppuVar2;
    FUN_00404e74(param_1 + 0x5a,(int)&DAT_0046cc44,1);
    local_60 = (uint ***)0x46d80a;
    FUN_0046d350(param_1,param_1 + 0x50,(char *)unaff_EDI);
    local_60 = (uint ***)0x46d81a;
    FUN_0046d350(param_1,param_1 + 0x51,(char *)local_1c);
    local_60 = (uint ***)0x46d82a;
    FUN_0046d350(param_1,param_1 + 0x52,(char *)local_20);
    local_60 = (uint ***)0x46d83a;
    FUN_0046d350(param_1,param_1 + 0x53,(char *)local_24);
    if (pppcVar17 != (char ***)0x0) {
      local_60 = (uint ***)0x46d850;
      FUN_0046d350(param_1,param_1 + 0x54,(char *)pppcVar17);
    }
    if (pcVar15 != (char *)0x0) {
      local_60 = (uint ***)0x46d866;
      FUN_0046d350(param_1,param_1 + 0x55,pcVar15);
    }
  }
  else {
    FUN_00408584((undefined *)param_1[0x6f],(int *)&local_30);
    local_c = FUN_0044e95c((int *)&PTR_FUN_0044e900,'\x01',(undefined4 *)param_1[0x6f]);
    ppuVar16 = (uint **)0x0;
    iVar8 = (**(code **)(*local_c + 8))(local_c,"Version",&DAT_0046e34c);
    param_1[0x71] = iVar8;
    uVar12 = iVar8 == DAT_0047c548;
    if (iVar8 < DAT_0047c548) {
      FUN_0044e604((uint *)"Skin File is an old version.\rPlease use skin builder to update it.");
    }
    puVar14 = (undefined4 *)0x0;
    local_30 = (undefined4 *)&stack0xffffffe8;
    local_34 = (char ***)0x46d4df;
    (**(code **)*local_c)(local_c,"BITMAPINFO","MaskBitmap");
    local_38 = &local_1c;
    local_3c = (uint **)0x46d4f8;
    local_34 = (char ***)unaff_EDI;
    (**(code **)*local_c)(local_c,"BITMAPINFO","MouseUpBitmap");
    local_3c = local_1c;
    local_40 = (char ***)&local_24;
    local_44 = (uint ***)0x46d511;
    (**(code **)*local_c)(local_c,"BITMAPINFO","MouseDownBitmap");
    local_44 = local_24;
    local_48 = &local_20;
    local_4c = (char ***)0x46d52a;
    (**(code **)*local_c)(local_c,"BITMAPINFO","MouseOnBitmap");
    local_4c = (char ***)0x0;
    local_50 = (uint ***)&stack0xffffffd8;
    local_54 = (uint **)0x46d541;
    (**(code **)*local_c)(local_c,"BITMAPINFO","NumbersBitmap");
    local_54 = (uint **)0x0;
    local_58 = &stack0xffffffd4;
    local_5c = (byte *)0x46d558;
    (**(code **)*local_c)(local_c,"BITMAPINFO","TextBitmap");
    local_5c = (byte *)0x46d563;
    FUN_00403e78(local_20,(uint *)local_24);
    if ((bool)uVar12) {
      *(undefined1 *)(param_1 + 0x56) = 0;
    }
    local_5c = (byte *)0x46d57a;
    FUN_00403db4((int *)&stack0xffffffe8,local_30,unaff_EDI);
    local_5c = (byte *)0x46d588;
    FUN_00403db4((int *)&local_1c,local_30,local_1c);
    local_5c = (byte *)0x46d596;
    FUN_00403db4((int *)&local_24,local_30,local_24);
    if (local_20 != (uint *)0x0) {
      local_5c = (byte *)0x46d5aa;
      FUN_00403db4((int *)&local_20,local_30,local_20);
    }
    if (ppuVar16 != (uint **)0x0) {
      local_5c = (byte *)0x46d5be;
      FUN_00403db4((int *)&stack0xffffffd8,local_30,ppuVar16);
    }
    if (puVar14 != (undefined4 *)0x0) {
      local_5c = (byte *)0x46d5d2;
      FUN_00403db4((int *)&stack0xffffffd4,local_30,puVar14);
    }
    local_5c = (byte *)0x0;
    local_60 = (uint ***)0x46d5e6;
    pppuVar2 = (uint ***)(**(code **)(*local_c + 8))(local_c,"HOTAREAINFO","Count");
    local_64 = (uint *)0x46d5ff;
    local_60 = pppuVar2;
    FUN_00404e74(param_1 + 0x5a,(int)&DAT_0046cc44,1);
    local_60 = (uint ***)0x46d612;
    FUN_0046d294(param_1,param_1 + 0x50,(undefined *)unaff_EDI);
    local_60 = (uint ***)0x46d622;
    FUN_0046d294(param_1,param_1 + 0x51,(undefined *)local_1c);
    local_60 = (uint ***)0x46d632;
    FUN_0046d294(param_1,param_1 + 0x52,(undefined *)local_20);
    local_60 = (uint ***)0x46d642;
    FUN_0046d294(param_1,param_1 + 0x53,(undefined *)local_24);
    if (ppuVar16 != (uint **)0x0) {
      local_60 = (uint ***)0x46d658;
      FUN_0046d294(param_1,param_1 + 0x54,(undefined *)ppuVar16);
    }
    if (puVar14 != (undefined4 *)0x0) {
      local_60 = (uint ***)0x46d672;
      FUN_0046d294(param_1,param_1 + 0x55,(undefined *)puVar14);
    }
  }
  local_60 = (uint ***)0x46d86d;
  FUN_0046e5c0(param_1);
  local_60 = (uint ***)0x46d879;
  piVar3 = (int *)FUN_00402e14((int *)&PTR_FUN_0040e4e8,'\x01',extraout_ECX);
  if (0 < (int)pppuVar2) {
    iVar8 = 1;
    local_38 = pppuVar2;
    do {
      local_60 = (uint ***)0x46d894;
      (**(code **)(*piVar3 + 0x40))();
      local_60 = (uint ***)0x46e488;
      local_64 = (uint *)&stack0xfffffff0;
      local_68 = (uint ***)0x46d8a7;
      FUN_004082f8(iVar8,(int *)&local_48);
      local_68 = (uint ***)0x46d8b6;
      (**(code **)*local_c)(local_c,"HOTAREAINFO",local_48);
      local_68 = (uint ***)0x46d8c3;
      FUN_00470fc0(piVar3,unaff_EBX,0x2c);
      local_68 = (uint ***)0x46d8d0;
      (**(code **)(*piVar3 + 0xc))(piVar3,0,&local_4c);
      local_68 = (uint ***)0x46d8e5;
      FUN_00403b3c((int *)(param_1[0x5a] + -0x24 + iVar8 * 0x24),local_4c);
      local_68 = (uint ***)0x46d8f5;
      (**(code **)(*piVar3 + 0xc))(piVar3,1,&local_50);
      local_68 = (uint ***)0x46d8fd;
      uVar4 = FUN_00408328((byte *)local_50);
      *(undefined4 *)(param_1[0x5a] + -0x20 + iVar8 * 0x24) = uVar4;
      local_68 = (uint ***)0x46d91a;
      (**(code **)(*piVar3 + 0xc))(piVar3,2,&local_54);
      local_68 = (uint ***)0x46d922;
      uVar4 = FUN_00408328((byte *)local_54);
      *(undefined4 *)(param_1[0x5a] + -0x1c + iVar8 * 0x24) = uVar4;
      local_68 = (uint ***)0x46d93f;
      (**(code **)(*piVar3 + 0xc))(piVar3,3,&local_58);
      local_68 = (uint ***)0x46d947;
      uVar4 = FUN_00408328(local_58);
      *(undefined4 *)(param_1[0x5a] + -0x18 + iVar8 * 0x24) = uVar4;
      local_68 = (uint ***)0x46d964;
      (**(code **)(*piVar3 + 0xc))(piVar3,4,&local_5c);
      local_68 = (uint ***)0x46d96c;
      uVar4 = FUN_00408328(local_5c);
      *(undefined4 *)(param_1[0x5a] + -0x14 + iVar8 * 0x24) = uVar4;
      local_68 = (uint ***)0x46d989;
      (**(code **)(*piVar3 + 0xc))(piVar3,5,&local_60);
      local_68 = (uint ***)0x46d99e;
      FUN_00403b3c((int *)(param_1[0x5a] + -8 + iVar8 * 0x24),local_60);
      *(undefined1 *)(param_1[0x5a] + -0x10 + iVar8 * 0x24) = 0;
      local_68 = (uint ***)0x46d9be;
      FUN_00403ae8((int *)(param_1[0x5a] + -0xc + iVar8 * 0x24));
      *(undefined1 *)(param_1[0x5a] + -4 + iVar8 * 0x24) = 0;
      local_68 = (uint ***)0x46d9d4;
      iVar5 = (**(code **)(*piVar3 + 0x14))();
      uVar12 = iVar5 == 7;
      if (6 < iVar5) {
        *(undefined1 *)(param_1[0x5a] + -0x10 + iVar8 * 0x24) = 1;
        local_68 = (uint ***)0x46d9f7;
        (**(code **)(*piVar3 + 0xc))(piVar3,6,&local_64);
        local_68 = (uint ***)0x46da04;
        FUN_00403e78(local_64,(uint *)"FALSE");
        if ((bool)uVar12) {
          *(undefined1 *)(param_1[0x5a] + -0xf + iVar8 * 0x24) = 0;
        }
        else {
          *(undefined1 *)(param_1[0x5a] + -0xf + iVar8 * 0x24) = 1;
        }
      }
      local_68 = (uint ***)0x46da2c;
      iVar5 = (**(code **)(*piVar3 + 0x14))();
      if (iVar5 == 8) {
        local_60 = (uint ***)0x46da45;
        (**(code **)(*piVar3 + 0xc))(piVar3,7,&local_68);
        local_60 = (uint ***)0x46da53;
        local_34 = (char ***)
                   (**(code **)(*(int *)param_1[0x6a] + 0x50))((int *)param_1[0x6a],local_68);
        if ((uint ****)local_34 == (uint ****)0xffffffff) {
          local_60 = (uint ***)0x46da67;
          local_34 = (char ***)(**(code **)(*(int *)param_1[0x6a] + 0x14))();
          local_60 = (uint ***)0x46da7a;
          (**(code **)(*piVar3 + 0xc))(piVar3,7,&local_6c);
          local_60 = (uint ***)0x46da88;
          (**(code **)(*(int *)param_1[0x6a] + 0x34))((int *)param_1[0x6a],local_6c);
          local_60 = (uint ***)0x46da98;
          (**(code **)(*(int *)param_1[0x6b] + 0x34))((int *)param_1[0x6b],&DAT_0046e4c0);
        }
        local_60 = (uint ***)0x46daa8;
        (**(code **)(*piVar3 + 0xc))(piVar3,7,&local_70);
        local_60 = (uint ***)0x46dabd;
        FUN_00403b3c((int *)(param_1[0x5a] + -0xc + iVar8 * 0x24),local_70);
        if (*(char *)(param_1[0x5a] + -0xf + iVar8 * 0x24) == '\x01') {
          local_60 = (uint ***)0x46dad8;
          FUN_004082f8(iVar8 + -1,&local_74);
          local_60 = (uint ***)0x46dae9;
          (**(code **)(*(int *)param_1[0x6b] + 0x20))((int *)param_1[0x6b],local_34,local_74);
        }
        *(undefined1 *)(param_1[0x5a] + -0x10 + iVar8 * 0x24) = 1;
      }
      iVar8 = iVar8 + 1;
      local_38 = (uint ***)((int)local_38 + -1);
    } while (local_38 != (uint ***)0x0);
  }
  local_60 = (uint ***)0x0;
  local_64 = (uint *)0x46db15;
  pppuVar2 = (uint ***)(**(code **)(*local_c + 8))(local_c,"DISPLAYINFO","Count");
  local_64 = (uint *)0x1;
  local_68 = (uint ***)0x46db2b;
  uVar12 = (**(code **)(*local_c + 8))(local_c,"DISPLAYINFO","Charset");
  *(undefined1 *)(param_1 + 0x5e) = uVar12;
  local_6c = (uint ***)0x46db48;
  local_68 = pppuVar2;
  FUN_00404e74(param_1 + 0x5b,(int)&DAT_0046cc68,1);
  if (0 < (int)pppuVar2) {
    iVar8 = 1;
    local_38 = pppuVar2;
    do {
      local_68 = (uint ***)0x46db63;
      (**(code **)(*piVar3 + 0x40))();
      local_68 = (uint ***)0x46e4f0;
      local_6c = (uint ***)&stack0xfffffff0;
      local_70 = (undefined4 *)0x46db76;
      FUN_004082f8(iVar8,&local_78);
      local_70 = (undefined4 *)0x46db85;
      (**(code **)*local_c)(local_c,"DISPLAYINFO",local_78);
      local_70 = (undefined4 *)0x46db92;
      FUN_00470fc0(piVar3,unaff_EBX,0x2c);
      local_70 = (undefined4 *)0x46db9f;
      (**(code **)(*piVar3 + 0xc))(piVar3,0,&local_7c);
      local_70 = (undefined4 *)0x46dbb4;
      FUN_00403b3c((int *)(param_1[0x5b] + -0x24 + iVar8 * 0x24),local_7c);
      uVar12 = *(int *)(param_1[0x5b] + -0x18 + iVar8 * 0x24) == 0;
      uVar4 = extraout_ECX_00;
      if (!(bool)uVar12) {
        local_70 = (undefined4 *)0x46dbd6;
        FUN_00402e44(*(int **)(param_1[0x5b] + -0x18 + iVar8 * 0x24));
        uVar4 = extraout_ECX_01;
      }
      local_70 = (undefined4 *)0x46dbe2;
      piVar6 = FUN_00416cd4((int *)&PTR_FUN_004157e8,'\x01',uVar4);
      *(int **)(param_1[0x5b] + -0x18 + iVar8 * 0x24) = piVar6;
      local_3c = (uint **)(param_1[0x5b] + -0x24 + iVar8 * 0x24);
      local_70 = (undefined4 *)0x46dc10;
      FUN_004171d8((int *)local_3c[3],(char)param_1[0x5e]);
      local_70 = (undefined4 *)0x46dc20;
      (**(code **)(*piVar3 + 0xc))(piVar3,1,&local_80);
      local_70 = (undefined4 *)0x46dc2e;
      FUN_004170d0((int *)local_3c[3],local_80);
      local_70 = (undefined4 *)0x46dc3f;
      FUN_00417174((int *)local_3c[3],0);
      local_70 = (undefined4 *)0x46dc4f;
      (**(code **)(*piVar3 + 0xc))(piVar3,2,&local_84);
      local_70 = (undefined4 *)0x46dc5c;
      FUN_00403e78(local_84,(uint *)&DAT_0046e530);
      uVar13 = 0;
      if ((bool)uVar12) {
        puVar7 = local_3c[3];
        local_70 = (undefined4 *)0x46dc6b;
        bVar1 = FUN_00417168((int)puVar7);
        uVar13 = (bVar1 | 1) == 0;
        local_70 = (undefined4 *)0x46dc7a;
        FUN_00417174((int *)puVar7,bVar1 | 1);
      }
      local_70 = (undefined4 *)0x46dc8d;
      (**(code **)(*piVar3 + 0xc))(piVar3,3,&local_88);
      local_70 = (undefined4 *)0x46dc9d;
      FUN_00403e78(local_88,(uint *)&DAT_0046e530);
      if ((bool)uVar13) {
        puVar7 = local_3c[3];
        local_70 = (undefined4 *)0x46dcac;
        bVar1 = FUN_00417168((int)puVar7);
        local_70 = (undefined4 *)0x46dcbb;
        FUN_00417174((int *)puVar7,bVar1 | 2);
      }
      local_70 = (undefined4 *)0x46dcce;
      (**(code **)(*piVar3 + 0xc))(piVar3,4,&local_8c);
      local_70 = (undefined4 *)0x46dcd9;
      iVar5 = FUN_00408328(local_8c);
      local_70 = (undefined4 *)0x46dce6;
      FUN_00417148((int *)local_3c[3],iVar5);
      local_70 = (undefined4 *)0x46dcf9;
      (**(code **)(*piVar3 + 0xc))(piVar3,5,&local_90);
      local_70 = (undefined4 *)0x46dd04;
      iVar5 = FUN_00408328(local_90);
      local_70 = (undefined4 *)0x46dd11;
      FUN_00416ea8((int *)local_3c[3],iVar5,extraout_ECX_02);
      local_70 = (undefined4 *)0x46dd24;
      (**(code **)(*piVar3 + 0xc))(piVar3,6,&local_94);
      local_70 = (undefined4 *)0x46dd2f;
      puVar7 = (uint *)FUN_00408328(local_94);
      local_3c[1] = puVar7;
      local_70 = (undefined4 *)0x46dd48;
      (**(code **)(*piVar3 + 0xc))(piVar3,7,&local_98);
      local_70 = (undefined4 *)0x46dd53;
      puVar7 = (uint *)FUN_00408328(local_98);
      local_3c[2] = puVar7;
      local_70 = (undefined4 *)0x46dd61;
      iVar5 = (**(code **)(*piVar3 + 0x14))();
      if (8 < iVar5) {
        local_70 = (undefined4 *)0x46dd79;
        (**(code **)(*piVar3 + 0xc))(piVar3,8,&local_9c);
        local_70 = (undefined4 *)0x46dd8a;
        FUN_00403b3c((int *)(local_3c + 4),local_9c);
      }
      local_70 = (undefined4 *)0x46dd95;
      FUN_00403ae8((int *)(local_3c + 5));
      local_70 = (undefined4 *)0x46dd9d;
      iVar5 = (**(code **)(*piVar3 + 0x14))();
      if (9 < iVar5) {
        local_70 = (undefined4 *)0x46ddb5;
        (**(code **)(*piVar3 + 0xc))(piVar3,9,&local_a0);
        local_70 = (undefined4 *)0x46ddc6;
        FUN_00403b3c((int *)(local_3c + 5),local_a0);
      }
      local_70 = (undefined4 *)0x46ddd1;
      FUN_00403ae8((int *)(local_3c + 6));
      local_70 = (undefined4 *)0x46ddd9;
      iVar5 = (**(code **)(*piVar3 + 0x14))();
      if (10 < iVar5) {
        local_70 = (undefined4 *)0x46ddf1;
        (**(code **)(*piVar3 + 0xc))(piVar3,10,&local_a4);
        local_70 = (undefined4 *)0x46de02;
        FUN_00403b3c((int *)(local_3c + 6),local_a4);
      }
      local_70 = (undefined4 *)0x46de0a;
      iVar5 = (**(code **)(*piVar3 + 0x14))();
      if (0xc < iVar5) {
        local_68 = (uint ***)0x46de22;
        (**(code **)(*piVar3 + 0xc))(piVar3,0xb,&local_a8);
        local_68 = (uint ***)0x46de32;
        puVar7 = (uint *)FUN_00408364(local_a8,10,extraout_ECX_03);
        local_3c[7] = puVar7;
        local_68 = (uint ***)0x46de4b;
        (**(code **)(*piVar3 + 0xc))(piVar3,0xc,&local_ac);
        local_68 = (uint ***)0x46de5b;
        puVar7 = (uint *)FUN_00408364(local_ac,10,extraout_ECX_04);
        local_3c[8] = puVar7;
      }
      iVar8 = iVar8 + 1;
      local_38 = (uint ***)((int)local_38 + -1);
    } while (local_38 != (uint ***)0x0);
  }
  local_68 = (uint ***)0x0;
  local_6c = (uint ***)0x46de7f;
  pppuVar2 = (uint ***)(**(code **)(*local_c + 8))(local_c,"TRACKBARINFO","Count");
  local_70 = (undefined4 *)0x46de98;
  local_6c = pppuVar2;
  FUN_00404e74(param_1 + 0x5c,(int)&DAT_0046cc8c,1);
  if (0 < (int)pppuVar2) {
    uVar11 = 1;
    local_38 = pppuVar2;
    do {
      local_6c = (uint ***)0x46deb3;
      (**(code **)(*piVar3 + 0x40))();
      local_6c = (uint ***)0x46e560;
      local_70 = (undefined4 *)&stack0xfffffff0;
      local_74 = 0x46dec9;
      FUN_004082f8(uVar11,&local_b0);
      local_74 = 0x46dedb;
      (**(code **)*local_c)(local_c,"TRACKBARINFO",local_b0);
      local_74 = 0x46dee8;
      FUN_00470fc0(piVar3,unaff_EBX,0x2c);
      local_74 = 0x46def8;
      (**(code **)(*piVar3 + 0xc))(piVar3,0,&local_b4);
      local_74 = 0x46df14;
      FUN_00403b3c((int *)(param_1[0x5c] + -0x30 + uVar11 * 0x30),local_b4);
      if (cVar9 == '\0') {
        local_74 = 0x46dfbd;
        (**(code **)(*piVar3 + 0xc))(piVar3,1,&local_c8);
        local_74 = 0x46dfdb;
        FUN_0046d350(param_1,(int *)(param_1[0x5c] + -0x2c + uVar11 * 0x30),local_c8);
        local_74 = 0x46dfee;
        (**(code **)(*piVar3 + 0xc))(piVar3,2,&local_cc);
        local_74 = 0x46e00c;
        FUN_0046d350(param_1,(int *)(param_1[0x5c] + -0x28 + uVar11 * 0x30),local_cc);
      }
      else {
        local_74 = 0x46df31;
        (**(code **)(*piVar3 + 0xc))(piVar3,1,&local_bc);
        local_74 = 0x46df45;
        FUN_00403db4((int *)&local_b8,local_30,local_bc);
        local_74 = 0x46df63;
        FUN_0046d294(param_1,(int *)(param_1[0x5c] + -0x2c + uVar11 * 0x30),local_b8);
        local_74 = 0x46df76;
        (**(code **)(*piVar3 + 0xc))(piVar3,2,&local_c4);
        local_74 = 0x46df8a;
        FUN_00403db4((int *)&local_c0,local_30,local_c4);
        local_74 = 0x46dfa8;
        FUN_0046d294(param_1,(int *)(param_1[0x5c] + -0x28 + uVar11 * 0x30),local_c0);
      }
      local_74 = 0x46e022;
      uVar4 = (**(code **)(**(int **)(param_1[0x5c] + -0x28 + uVar11 * 0x30) + 0x2c))();
      *(undefined4 *)(param_1[0x5c] + -0x10 + uVar11 * 0x30) = uVar4;
      local_74 = 0x46e049;
      uVar4 = (**(code **)(**(int **)(param_1[0x5c] + -0x28 + uVar11 * 0x30) + 0x20))();
      *(undefined4 *)(param_1[0x5c] + -0xc + uVar11 * 0x30) = uVar4;
      local_74 = 0x46e06d;
      (**(code **)(*piVar3 + 0xc))(piVar3,3,&local_d0);
      local_74 = 0x46e078;
      uVar4 = FUN_00408328(local_d0);
      *(undefined4 *)(param_1[0x5c] + -0x24 + uVar11 * 0x30) = uVar4;
      local_74 = 0x46e09c;
      (**(code **)(*piVar3 + 0xc))(piVar3,4,&local_d4);
      local_74 = 0x46e0a7;
      uVar4 = FUN_00408328(local_d4);
      *(undefined4 *)(param_1[0x5c] + -0x20 + uVar11 * 0x30) = uVar4;
      local_74 = 0x46e0cb;
      (**(code **)(*piVar3 + 0xc))(piVar3,5,&local_d8);
      local_74 = 0x46e0d6;
      uVar4 = FUN_00408328(local_d8);
      *(undefined4 *)(param_1[0x5c] + -0x1c + uVar11 * 0x30) = uVar4;
      *(undefined1 *)(param_1[0x5c] + -4 + uVar11 * 0x30) = 0;
      uVar12 = (uVar11 & 0x7fffffff) == 0;
      *(undefined1 *)(param_1[0x5c] + -3 + uVar11 * 0x30) = 100;
      local_74 = 0x46e11e;
      (**(code **)(*piVar3 + 0xc))(piVar3,6,&local_dc);
      local_74 = 0x46e12e;
      FUN_00403e78(local_dc,(uint *)&DAT_0046e59c);
      if ((bool)uVar12) {
        *(undefined1 *)(param_1[0x5c] + -0x18 + uVar11 * 0x30) = 0;
      }
      else {
        *(undefined1 *)(param_1[0x5c] + -0x18 + uVar11 * 0x30) = 1;
      }
      local_74 = 0x46e15e;
      iVar8 = (**(code **)(*piVar3 + 0x14))();
      if (iVar8 < 8) {
        *(undefined1 *)(param_1[0x5c] + -0x17 + uVar11 * 0x30) = 0;
      }
      else {
        local_74 = 0x46e176;
        (**(code **)(*piVar3 + 0xc))(piVar3,7,&local_e0);
        local_74 = 0x46e181;
        uVar4 = FUN_00408328(local_e0);
        *(char *)(param_1[0x5c] + -0x17 + uVar11 * 0x30) = (char)uVar4;
      }
      local_74 = 0x46e1bc;
      FUN_00403ae8((int *)(param_1[0x5c] + -8 + uVar11 * 0x30));
      local_74 = 0x46e1c4;
      iVar8 = (**(code **)(*piVar3 + 0x14))();
      if (8 < iVar8) {
        local_6c = (uint ***)0x46e1dc;
        (**(code **)(*piVar3 + 0xc))(piVar3,8,&local_e4);
        local_6c = (uint ***)0x46e1f8;
        FUN_00403b3c((int *)(param_1[0x5c] + -8 + uVar11 * 0x30),local_e4);
      }
      if (*(char *)(param_1[0x5c] + -0x18 + uVar11 * 0x30) == '\x01') {
        *(int *)(param_1[0x5c] + -0x14 + uVar11 * 0x30) =
             (int)((*(int *)(param_1[0x5c] + -0x1c + uVar11 * 0x30) -
                   *(int *)(param_1[0x5c] + -0x10 + uVar11 * 0x30)) *
                  (uint)*(byte *)(param_1[0x5c] + -0x17 + uVar11 * 0x30)) / 100;
      }
      else {
        *(int *)(param_1[0x5c] + -0x14 + uVar11 * 0x30) =
             (int)((*(int *)(param_1[0x5c] + -0x1c + uVar11 * 0x30) -
                   *(int *)(param_1[0x5c] + -0xc + uVar11 * 0x30)) *
                  (uint)*(byte *)(param_1[0x5c] + -0x17 + uVar11 * 0x30)) / 100;
      }
      uVar11 = uVar11 + 1;
      local_38 = (uint ***)((int)local_38 + -1);
    } while (local_38 != (uint ***)0x0);
  }
  local_6c = (uint ***)0x46e2be;
  FUN_00402e44(piVar3);
  local_6c = (uint ***)0x46e2c6;
  FUN_00402e44(local_c);
  param_1[0x6d] = -1;
  uVar4 = extraout_ECX_05;
  uVar10 = extraout_EDX;
  if (cVar9 == '\0') {
    local_6c = (uint ***)0x46e2e1;
    FUN_004084ec((undefined *)param_1[0x6f]);
    uVar4 = extraout_ECX_06;
    uVar10 = extraout_EDX_00;
  }
  if (*(short *)((int)param_1 + 0x1a2) != 0) {
    local_6c = (uint ***)0x46e2f9;
    (*(code *)param_1[0x68])(param_1[0x69],param_1);
    uVar4 = extraout_ECX_07;
    uVar10 = extraout_EDX_01;
  }
  local_6c = (uint ***)0x46e300;
  FUN_0046fb20((int)param_1,uVar10,uVar4);
  *in_FS_OFFSET = (int)local_68;
  local_60 = (uint ***)&LAB_0046e33a;
  local_64 = (uint *)0x46e31d;
  FUN_00403b0c((int *)&local_e4,0x2a);
  local_64 = (uint *)0x46e32a;
  FUN_00403b0c((int *)&local_30,7);
  local_64 = (uint *)0x46e332;
  FUN_00403ae8((int *)&stack0xfffffff0);
  return;
}

