/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402234 thunk_FUN_0044e770
 * Signature and identifiers may be inferred. Body: 00402234-00402238
 * Decompiler message: 
 */

undefined4 thunk_FUN_0044e770(void)

{
  int iVar1;
  undefined1 **ppuVar2;
  int *piVar3;
  char *pcVar4;
  int **ppiVar5;
  int *piStack_48;
  dword *pdStack_44;
  undefined1 **ppuStack_40;
  int *piStack_3c;
  dword *pdStack_38;
  int *piStack_34;
  undefined1 *puStack_30;
  int *piStack_2c;
  undefined4 uStack_28;
  int aiStack_1c [3];
  int iStack_10;
  
  piStack_2c = aiStack_1c;
  uStack_28 = 0;
  puStack_30 = &stack0x00000004;
  piStack_34 = DAT_0055a7d8;
  pdStack_38 = (dword *)0x44e78c;
  iVar1 = (**(code **)(*DAT_0055a7d8 + 0xc))();
  if (iVar1 != 0) {
    pdStack_38 = (dword *)s_IDirectInput__CreateDevice_FAILE_004d3a04;
    piStack_3c = (int *)0x44e79b;
    CallDLL();
    return 0;
  }
  pdStack_38 = DWORD_ARRAY_004b2f80;
  piStack_3c = piStack_2c;
  ppuStack_40 = (undefined1 **)0x44e7b2;
  iVar1 = (**(code **)(*piStack_2c + 0x2c))();
  if (iVar1 != 0) {
    ppuStack_40 = (undefined1 **)s_IDirectInputDevice__SetDataForma_004d39d0;
LAB_0044e7bb:
    pdStack_44 = (dword *)0x44e7c1;
    CallDLL();
    pdStack_44 = pdStack_38;
    piStack_48 = (int *)0x44e7cb;
    (**(code **)(*pdStack_38 + 8))();
    return 0;
  }
  ppuStack_40 = (undefined1 **)0x6;
  pdStack_44 = (dword *)DAT_00634ce8;
  piStack_48 = piStack_34;
  iVar1 = (**(code **)(*piStack_34 + 0x34))();
  if (iVar1 == 0) {
    piStack_3c = (int *)0x18;
    pdStack_38 = (dword *)0x10;
    piStack_34 = (int *)0x0;
    puStack_30 = (undefined1 *)0x1;
    piStack_2c = (int *)0xfffffc18;
    uStack_28 = 1000;
    iVar1 = (**(code **)(*ppuStack_40 + 0x18))(ppuStack_40,4,&piStack_3c);
    if (iVar1 < 0) {
      ppuStack_40 = (undefined1 **)s_IDirectInputDevice_DIPH_RANGE_fo_004d3954;
      goto LAB_0044e7bb;
    }
    ppuStack_40 = &puStack_30;
    pdStack_44 = (dword *)0x4;
    piStack_48 = piStack_34;
    puStack_30 = (undefined1 *)0x18;
    piStack_2c = (int *)0x10;
    uStack_28 = 4;
    aiStack_1c[0] = 1000;
    iVar1 = (**(code **)(*piStack_34 + 0x18))();
    if (iVar1 < 0) {
      pcVar4 = s_IDirectInputDevice_DIPH_RANGE_fo_004d3914;
    }
    else {
      ppiVar5 = &piStack_3c;
      piVar3 = (int *)0x5;
      piStack_3c = (int *)0x14;
      pdStack_38 = (dword *)0x10;
      piStack_34 = (int *)0x0;
      puStack_30 = (undefined1 *)0x1;
      piStack_2c = (int *)0x1388;
      iVar1 = (**(code **)(*ppuStack_40 + 0x18))(ppuStack_40);
      if (iVar1 < 0) {
        CallDLL(s_IDirectInputDevice___SetProperty_004d38cc);
        (**(code **)(*piVar3 + 8))(piVar3);
        return 0;
      }
      piStack_48 = (int *)0x14;
      pdStack_44 = (dword *)0x10;
      ppuStack_40 = (undefined1 **)0x4;
      piStack_3c = (int *)0x1;
      pdStack_38 = (dword *)0x1388;
      iVar1 = (*(code *)(*ppiVar5)[6])(ppiVar5,5,&piStack_48);
      if (-1 < iVar1) {
        if (iStack_10 == 0) {
          (**(code **)(*ppuStack_40 + 8))(ppuStack_40);
          return 1;
        }
        ppuVar2 = ppuStack_40;
        (**(code **)*ppuStack_40)(ppuStack_40,&DAT_004c8c98,&DAT_0055a7e4);
        (**(code **)(*DAT_0055a7e4 + 0x1c))(DAT_0055a7e4);
        CallDLL(s_Current_device_fulfills_all_requ_004d3838);
        (**(code **)(*ppuVar2 + 8))(ppuVar2);
        return 1;
      }
      pcVar4 = s_IDirectInputDevice___SetProperty_004d3884;
    }
  }
  else {
    pcVar4 = s_IDirectInputDevice__SetCooperati_004d3994;
  }
  CallDLL(pcVar4);
  (**(code **)(*pdStack_44 + 8))(pdStack_44);
  return 0;
}

