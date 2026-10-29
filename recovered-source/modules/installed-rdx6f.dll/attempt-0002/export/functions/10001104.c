/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001104 thunk_FUN_100021a0
 * Signature and identifiers may be inferred. Body: 10001104-10001108
 * Decompiler message: 
 */

void thunk_FUN_100021a0(void)

{
  int iVar1;
  undefined4 *puVar2;
  char *pcVar3;
  undefined4 *puStack_5d0;
  undefined4 uStack_5cc;
  uint uStack_5a8;
  undefined4 auStack_5a4 [92];
  undefined1 auStack_434 [1020];
  int iStack_38;
  int iStack_34;
  int iStack_8;
  
  puVar2 = auStack_5a4;
  for (iVar1 = 0x5f; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puStack_5d0 = auStack_5a4;
  auStack_5a4[0] = 0x17c;
  uStack_5cc = 0;
  iVar1 = (**(code **)(*DAT_100bed34 + 0x2c))(DAT_100bed34);
  if (iVar1 != 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_Cant_get_caps__enum_cpp__1001cd7c);
  }
  if ((uStack_5a8 & 0x80000) == 0) {
    *(undefined4 *)(iStack_8 + 0x2f8c) = 0;
  }
  else {
    *(undefined4 *)(iStack_8 + 0x2f8c) = 1;
  }
  if ((uStack_5a8 & 0x20000) == 0) {
    *(undefined4 *)(iStack_8 + 0x2f90) = 0;
  }
  else {
    *(undefined4 *)(iStack_8 + 0x2f90) = 1;
  }
  *(undefined4 *)(iStack_8 + 0x2fb0) = 0;
  iVar1 = (**(code **)(*DAT_100bed34 + 0x6c))(DAT_100bed34,auStack_434,0);
  if (iVar1 != 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_Cant_get_device_identifier__1001cd58);
  }
  (**(code **)(DAT_100de130 + 8))(s_D3D__dwVendorId_0x_08X__dwDevice_1001cd24,iStack_38,iStack_34);
  uStack_5cc = 0;
  puStack_5d0 = (undefined4 *)0x0;
  thunk_FUN_10002150(&PTR_caseD_8876081c_10004000,&puStack_5d0,&uStack_5cc);
  puVar2 = puStack_5d0;
  *(undefined4 *)(iStack_8 + 0x2f98) = uStack_5cc;
  uStack_5cc = 0;
  puStack_5d0 = (undefined4 *)0x0;
  thunk_FUN_10002150(&LAB_10001000,&puStack_5d0,&uStack_5cc);
  *(undefined4 *)(iStack_8 + 0x2f9c) = uStack_5cc;
  *(undefined4 *)(iStack_8 + 0x2fb4) = 0;
  *(undefined4 *)(iStack_8 + 0x2fb8) = 0x1000;
  if (ABS((float10)(uint)((int)puVar2 - (int)puStack_5d0)) <= (float10)((uint)puVar2 >> 2)) {
    *(undefined4 *)(iStack_8 + 0x2fa0) = 0;
  }
  else {
    *(undefined4 *)(iStack_8 + 0x2fa0) = 1;
    *(int *)(iStack_8 + 0x2f98) = *(int *)(iStack_8 + 0x2f98) - (int)puStack_5d0;
  }
  *(int *)(iStack_8 + 0x2fc0) = iStack_34;
  *(int *)(iStack_8 + 0x2fbc) = iStack_38;
  if (iStack_38 == 0x5333) {
    if (iStack_34 == 0x8a22) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__S3_SAVAGE_4_1001cd0c);
      *(undefined4 *)(iStack_8 + 0x2fb8) = 0x500;
      return;
    }
  }
  else if (iStack_38 == 0x1002) {
    (**(code **)(DAT_100de130 + 8))(s_D3D__ATI_video_card_1001ccf0);
    if ((((iStack_34 == 0x4742) || (iStack_34 == 0x4744)) || (iStack_34 == 0x4749)) ||
       (iStack_34 == 0x4750)) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__ATI_Rage_Pro_1001ccc0);
      *(undefined4 *)(iStack_8 + 0x2fb0) = 1;
      *(undefined4 *)(iStack_8 + 0x2fb4) = 1;
      return;
    }
    if (iStack_34 == 0x5246) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__ATI_Rage_128_1001ccd8);
      return;
    }
  }
  else if (iStack_38 == 0x121a) {
    (**(code **)(DAT_100de130 + 8))(s_D3D__3dfx_video_card_1001cca4);
    if (iStack_34 == 1) {
      pcVar3 = s_D3D__3dfx_Voodoo_1001cc8c;
LAB_10002422:
      (**(code **)(DAT_100de130 + 8))(pcVar3);
      *(undefined4 *)(iStack_8 + 0x2fb0) = 1;
      *(undefined4 *)(iStack_8 + 0x2fb4) = 1;
      return;
    }
    if (iStack_34 == 2) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__3dfx_Voodoo2_1001cc74);
      *(undefined4 *)(iStack_8 + 0x2fb0) = 0;
      return;
    }
    if (iStack_34 == 3) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__3dfx_Voodoo_Banshee_1001cc54);
      *(undefined4 *)(iStack_8 + 0x2fb0) = 0;
      return;
    }
    if (iStack_34 == 5) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__3dfx_Voodoo3_1001cc3c);
      *(undefined4 *)(iStack_8 + 0x2fb8) = 0x500;
      return;
    }
  }
  else if (iStack_38 == 0x8086) {
    (**(code **)(DAT_100de130 + 8))(s_D3D__Intel_video_card_1001cc20);
    if (iStack_34 == 0x7800) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__Intel_i740_1001cc0c);
      return;
    }
  }
  else {
    if (iStack_38 == 0x10de) {
      (**(code **)(DAT_100de130 + 8))(s_D3D__NVidia_video_card_1001cbf0);
      if ((iStack_34 == 0x18) || (iStack_34 == 0x19)) {
        pcVar3 = s_D3D__Riva_128_1001cb5c;
        goto LAB_10002422;
      }
      if (iStack_34 == 0x20) {
        pcVar3 = s_D3D__Riva_TNT_1001cbdc;
      }
      else {
        if (iStack_34 == 0x28) {
          (**(code **)(DAT_100de130 + 8))(s_D3D__Riva_TNT2_1001cbc8);
          return;
        }
        if (iStack_34 == 0x29) {
          (**(code **)(DAT_100de130 + 8))(s_D3D__Riva_TNT2_Ultra_1001cbac);
          return;
        }
        if ((iStack_34 == 0x100) || (iStack_34 == 0x101)) {
          (**(code **)(DAT_100de130 + 8))(s_D3D__NVidia_GeForce256_1001cb70);
          return;
        }
        if (iStack_34 != 0x150) {
          return;
        }
        pcVar3 = s_D3D__NVidia_GeForce2_GTS_1001cb8c;
      }
    }
    else {
      if (iStack_38 == 0x102b) {
        (**(code **)(DAT_100de130 + 8))(s_D3D__Matrox_video_card_1001cb40);
        if (iStack_34 == 0x521) {
          (**(code **)(DAT_100de130 + 8))(s_D3D__Matrox_G200_1001cb28);
          return;
        }
        if (iStack_34 != 0x525) {
          return;
        }
        (**(code **)(DAT_100de130 + 8))(s_D3D__Matrox_G400_1001cb10);
        return;
      }
      pcVar3 = s_D3D__Direct3D_accelerator_1001caf0;
    }
    (**(code **)(DAT_100de130 + 8))(pcVar3);
  }
  return;
}

