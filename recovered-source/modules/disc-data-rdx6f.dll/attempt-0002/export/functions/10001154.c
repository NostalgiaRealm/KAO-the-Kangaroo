/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10001154 thunk_FUN_10006b70
 * Signature and identifiers may be inferred. Body: 10001154-10001158
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10006b70(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  char *pcVar2;
  uint uVar3;
  char *pcVar4;
  int iVar5;
  int extraout_ECX;
  int iVar6;
  int unaff_ESI;
  byte *pbVar7;
  int *unaff_EDI;
  undefined4 *puVar8;
  undefined4 *puVar9;
  int *piVar10;
  int *piStack_4bc;
  char *pcStack_4b8;
  undefined4 uVar11;
  undefined4 auStack_47c [2];
  undefined4 uStack_474;
  undefined4 uStack_470;
  undefined4 auStack_464 [12];
  undefined4 auStack_434 [9];
  undefined4 uStack_410;
  undefined4 uStack_404;
  uint *puStack_2c;
  int iStack_28;
  int iStack_8;
  
  thunk_FUN_10002030(auStack_47c,0x101007,0x1000,0x14);
  uStack_474 = param_3[7];
  puVar9 = &DAT_10025d34 + param_3[4] * 8;
  puVar8 = auStack_434;
  for (iVar5 = 8; iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar8 = *puVar9;
    puVar9 = puVar9 + 1;
    puVar8 = puVar8 + 1;
  }
  uStack_470 = param_3[6];
  uStack_404 = 0;
  iVar5 = (**(code **)(*DAT_100bed34 + 0x18))();
  if (iVar5 != 0) {
    puVar9 = (undefined4 *)(DAT_100de130 + 0xc);
    pcStack_4b8 = (char *)0x10006bf5;
    pcStack_4b8 = thunk_FUN_10003470(iVar5);
    piStack_4bc = (int *)s_Surface_creation_error___s_1001e880;
    (*(code *)*puVar9)();
  }
  if ((&DAT_10025d40)[param_3[4] * 8] == 8) {
    puVar9 = &uStack_410;
    for (iVar5 = 0x100; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar9 = 0;
      puVar9 = puVar9 + 1;
    }
    puVar9 = &uStack_410;
    iVar5 = 0x100;
    puVar1 = (undefined1 *)(iStack_8 + 1);
    do {
      *(undefined1 *)puVar9 = puVar1[1];
      (puVar1 + 4)[(int)auStack_434 + (0x20 - iStack_8)] = *puVar1;
      puVar1[(int)&uStack_410 + (1 - iStack_8)] = puVar1[-1];
      puVar9 = puVar9 + 1;
      iVar5 = iVar5 + -1;
      puVar1 = puVar1 + 4;
    } while (iVar5 != 0);
    pcStack_4b8 = &stack0xfffffb60;
    uVar11 = 0;
    piStack_4bc = &uStack_410;
    (**(code **)(*DAT_100bed34 + 0x14))(DAT_100bed34,0x4c);
    (**(code **)(*(int *)*param_3 + 0x7c))((int *)*param_3,uVar11);
    if (unaff_EDI != (int *)0x0) {
      pcStack_4b8 = (char *)0x10006c9e;
      (**(code **)(*unaff_EDI + 8))();
    }
  }
  piStack_4bc = (int *)*param_3;
  pcStack_4b8 = &DAT_100184a0;
  iVar5 = (**(code **)*piStack_4bc)();
  if (iVar5 != 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_Cant_obtain_texture_pointer_1001e85c);
  }
  if (*(int *)(&DAT_10028dd4 + DAT_10025cbc * 0x2fc4) != 0) {
    unaff_ESI = 0;
    if ((&DAT_10025d40)[param_3[4] * 8] != 8) {
      unaff_ESI = 0xffffff;
    }
    iVar5 = (**(code **)(*(int *)*param_3 + 0x74))((int *)*param_3,8,&stack0xfffffb60);
    if (iVar5 != 0) {
      (**(code **)(DAT_100de130 + 0xc))(s_Cant_set_color_key_1001e840);
    }
  }
  thunk_FUN_10002030((undefined4 *)&stack0xfffffb68,0,0,0);
  uVar11 = 1;
  piVar10 = (int *)0x0;
  iVar5 = (**(code **)(*(int *)*param_3 + 100))((int *)*param_3,0,&stack0xfffffb68,1,0);
  uVar3 = 0;
  if (iVar5 != 0) {
    pcStack_4b8 = (undefined *)0x1;
    thunk_FUN_10002030((undefined4 *)&stack0xfffffb54,0x1007,0x1800,0);
    puVar9 = &DAT_10025d34 + param_3[4] * 8;
    puVar8 = auStack_464;
    for (iVar5 = 8; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar8 = *puVar9;
      puVar9 = puVar9 + 1;
      puVar8 = puVar8 + 1;
    }
    iVar5 = (**(code **)(*DAT_100bed34 + 0x18))(DAT_100bed34,&stack0xfffffb54,&piStack_4bc,0);
    if (iVar5 != 0) {
      puVar9 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar2 = thunk_FUN_10003470(iVar5);
      (*(code *)*puVar9)(s_Create_surface_error___s_1001e820,pcVar2);
    }
    thunk_FUN_10002030(&piStack_4bc,0,0,0);
    iVar5 = (**(code **)(*piVar10 + 100))(piVar10,0,&piStack_4bc,1,0);
    uVar3 = 0;
    if (iVar5 != 0) {
      puVar9 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar2 = thunk_FUN_10003470(iVar5);
      uVar3 = (*(code *)*puVar9)(s_Could_not_lock_temp_surface___08_1001e7f4,iVar5,pcVar2);
    }
  }
  if (((param_3[8] != 0) && (iVar5 = param_3[4] * 0x20, (&DAT_10025d40)[param_3[4] * 8] != 0)) &&
     (iStack_28 != 0)) {
    puVar9 = param_3 + 10;
    pbVar7 = (byte *)(iStack_28 + 2);
    iVar6 = 0x100;
    do {
      uVar3 = thunk_FUN_10007000(CONCAT22((short)((uint)param_3[4] >> 0x10),(ushort)*pbVar7),
                                 CONCAT22((short)((uint)iVar5 >> 0x10),(ushort)pbVar7[-1]),
                                 CONCAT22((short)(uVar3 >> 0x10),(ushort)pbVar7[-2]),0,param_3[4]);
      *(short *)puVar9 = (short)uVar3;
      puVar9 = (undefined4 *)((int)puVar9 + 2);
      pbVar7 = pbVar7 + 4;
      iVar6 = iVar6 + -1;
      iVar5 = extraout_ECX;
    } while (iVar6 != 0);
  }
  thunk_FUN_10006940((uint *)0x0,puStack_2c,iStack_28,(int)param_3,unaff_ESI);
  pcVar2 = pcStack_4b8;
  if (pcStack_4b8 == (undefined *)0x0) {
    (**(code **)(*(int *)*param_3 + 0x80))((int *)*param_3,0);
  }
  else {
    (**(code **)(*piStack_4bc + 0x80))(piStack_4bc,0);
    piVar10 = (int *)0x0;
    iVar5 = (**(code **)(*(int *)*param_3 + 0x14))((int *)*param_3,0,uVar11,0,0x1000000);
    if (iVar5 != 0) {
      puVar9 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar4 = thunk_FUN_10003470(iVar5);
      (*(code *)*puVar9)(s_Blit___s_1001e7e4,pcVar4);
    }
    if (piVar10 != (int *)0x0) {
      (**(code **)(*piVar10 + 8))(piVar10);
    }
  }
  param_3[9] = (uint)(pcVar2 == (undefined *)0x0);
  return;
}

