/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004459e0 reviewed_launcher_004459e0
 * Signature and identifiers may be inferred. Body: 004459e0-00445c4f;00445c63-00445c6a
 * Decompiler message: 
 */

int * reviewed_launcher_004459e0(int *param_1,int *param_2)

{
  int *piVar1;
  bool bVar2;
  undefined4 uVar3;
  HWND pHVar4;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  int *piVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  DAT_0047b924 = DAT_0047b924 + 1;
  if (param_1[0x8e] == 0) {
    if (param_1 == param_2) {
      param_1[0x82] = 0;
    }
    else {
      param_1[0x82] = (int)param_2;
    }
  }
  *(int **)(DAT_0047d7d4 + 0x58) = param_2;
  *(int **)(DAT_0047d7d4 + 0x5c) = param_1;
  puStack_18 = (undefined1 *)0x445a37;
  FUN_0040f9f8(*(int **)(DAT_0047d7d4 + 0x44),(int)param_1);
  puStack_18 = (undefined1 *)0x445a48;
  FUN_0040f8dc(*(int **)(DAT_0047d7d4 + 0x44),0,(int)param_1);
  puStack_18 = (undefined1 *)0x445a55;
  uVar3 = FUN_00402fbc(param_1,(int)&PTR_reviewed_launcher_00432eb8_00440848);
  if ((char)uVar3 == '\0') {
    *(undefined4 *)(DAT_0047d7d4 + 0x60) = 0;
  }
  else {
    *(int **)(DAT_0047d7d4 + 0x60) = param_1;
    puStack_18 = (undefined1 *)0x445a70;
    FUN_0040f9f8(*(int **)(DAT_0047d7d4 + 0x40),(int)param_1);
    puStack_18 = (undefined1 *)0x445a81;
    FUN_0040f8dc(*(int **)(DAT_0047d7d4 + 0x40),0,(int)param_1);
  }
  if ((*(byte *)(param_2 + 0x11) & 0x20) != 0) {
    return (int *)0x0;
  }
  *(ushort *)(param_2 + 0x11) = *(ushort *)(param_2 + 0x11) | 0x20;
  puStack_1c = &LAB_00445c50;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  piVar1 = *(int **)(DAT_0047d7d4 + 0x6c);
  puStack_18 = &stack0xfffffffc;
  if (param_1 != piVar1) {
    puStack_18 = &stack0xfffffffc;
    if (piVar1 != (int *)0x0) {
      puStack_18 = &stack0xfffffffc;
      pHVar4 = (HWND)FUN_00432394(piVar1);
      *(undefined4 *)(DAT_0047d7d4 + 0x6c) = 0;
      bVar2 = FUN_00441ac8(pHVar4,0xb001);
      if (!bVar2) {
        FUN_0040363c();
        return (int *)0x0;
      }
    }
    *(int **)(DAT_0047d7d4 + 0x6c) = param_1;
    pHVar4 = (HWND)FUN_00432394(param_1);
    bVar2 = FUN_00441ac8(pHVar4,CONCAT22(extraout_var,0xb000));
    if (!bVar2) {
      FUN_0040363c();
      return (int *)0x0;
    }
  }
  if (param_1[0x83] == 0) {
    param_1[0x83] = (int)param_1;
  }
  if ((int *)param_1[0x83] != param_2) {
    while ((param_1[0x83] != 0 && (bVar2 = thunk_FUN_0042f0ad(param_1[0x83],(int)param_2), !bVar2)))
    {
      pHVar4 = (HWND)FUN_00432394((int *)param_1[0x83]);
      param_1[0x83] = *(int *)(param_1[0x83] + 0x24);
      bVar2 = FUN_00441ac8(pHVar4,CONCAT22(extraout_var_00,0xb01b));
      if (!bVar2) {
        FUN_0040363c();
        return (int *)0x0;
      }
    }
    while (piVar1 = param_2, (int *)param_1[0x83] != param_2) {
      do {
        piVar5 = piVar1;
        piVar1 = (int *)piVar5[9];
      } while ((int *)piVar5[9] != (int *)param_1[0x83]);
      param_1[0x83] = (int)piVar5;
      pHVar4 = (HWND)FUN_00432394(piVar5);
      bVar2 = FUN_00441ac8(pHVar4,CONCAT22(extraout_var_01,0xb01a));
      if (!bVar2) {
        FUN_0040363c();
        return (int *)0x0;
      }
    }
    for (piVar1 = (int *)param_2[9]; piVar1 != (int *)0x0; piVar1 = (int *)piVar1[9]) {
      uVar3 = FUN_00402fbc(piVar1,(int)&LAB_0043f7e0);
      if ((char)uVar3 != '\0') {
        (**(code **)(*piVar1 + 0xb8))(piVar1,param_2);
      }
    }
    FUN_0042d260((int)param_1,0xb007,0,param_2);
    piVar1 = (int *)param_1[0x99];
    if ((piVar1 != (int *)0x0) && (piVar1 != param_2)) {
      FUN_0042d260((int)piVar1,0xb02a,0,0);
    }
  }
  *in_FS_OFFSET = uStack_20;
  *(ushort *)(param_2 + 0x11) = *(ushort *)(param_2 + 0x11) & 0xffdf;
  return param_2;
}

