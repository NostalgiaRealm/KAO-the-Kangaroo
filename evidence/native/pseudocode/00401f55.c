// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401f55

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0045c740(void)

{
  int *piVar1;
  float fVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  void *pvVar11;
  undefined4 *puVar12;
  undefined4 *puVar13;
  char *pcVar14;
  undefined4 *puVar15;
  float10 fVar16;
  void *in_stack_0000147c;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_004c52e6;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  FUN_004b3b20();
  DAT_00563d28 = 0;
  FUN_004b364e();
  DAT_0055b2d0 = 0;
  FUN_004b364e();
  thunk_FUN_004a4870();
  pvVar11 = (void *)0x0;
  pvStack_c = (void *)0x0;
  cVar3 = thunk_FUN_004a4b30();
  while (cVar3 != '\0') {
    if (0xf < DAT_0055b2d0) {
      thunk_FUN_004a4a50();
    }
    pcVar4 = _strchr(&stack0x0000007c,0x20);
    if (pcVar4 == (char *)0x0) {
      thunk_FUN_004a4a50();
    }
    *pcVar4 = '\0';
    iVar5 = FUN_004b3395();
    while (iVar5 != 0) {
      iVar5 = FUN_004b3395();
    }
    fVar16 = (float10)FUN_004b4710();
    uVar10 = DAT_0055b2d0;
    if ((float10)_DAT_004c7460 <= fVar16) {
      if (fVar16 <= (float10)_DAT_004c77a0) {
        fVar2 = (float)fVar16;
      }
      else {
        fVar2 = 175.0;
      }
    }
    else {
      fVar2 = 10.0;
    }
    iVar5 = DAT_0055b2d0 * 0x229;
    FUN_004b364e();
    if (&DAT_0055b2d8 + iVar5 == &DAT_0055b2d8) {
      thunk_FUN_00451a30();
    }
    else {
      FUN_004b364e();
      thunk_FUN_004549c0();
      thunk_FUN_00428ac0();
      thunk_FUN_00475260();
    }
    (&DAT_0055bb78)[uVar10 * 0x229] = fVar2;
    (&DAT_0055bad8)[uVar10 * 0x229] = 0;
    FUN_004b364e();
    thunk_FUN_004a4870();
    cVar3 = thunk_FUN_004a4b30();
    while (cVar3 != '\0') {
      if (0x1ff < (uint)(&DAT_0055bad8)[uVar10 * 0x229]) {
        thunk_FUN_004a4a50();
      }
      piVar1 = &DAT_0055b2d8 + iVar5 + (&DAT_0055bad8)[uVar10 * 0x229];
      iVar6 = thunk_FUN_0049a380();
      *piVar1 = iVar6;
      pcVar4 = _strchr(&stack0x0000087c,0x3a);
      if (pcVar4 == (char *)0x0) {
        thunk_FUN_004a4a50();
      }
      *pcVar4 = '\0';
      pcVar4 = (char *)thunk_FUN_0042ef00();
      uVar8 = 0xffffffff;
      do {
        pcVar14 = pcVar4;
        if (uVar8 == 0) break;
        uVar8 = uVar8 - 1;
        pcVar14 = pcVar4 + 1;
        cVar3 = *pcVar4;
        pcVar4 = pcVar14;
      } while (cVar3 != '\0');
      uVar8 = ~uVar8;
      pcVar4 = pcVar14 + -uVar8;
      pcVar14 = (char *)*piVar1;
      for (uVar9 = uVar8 >> 2; uVar9 != 0; uVar9 = uVar9 - 1) {
        *(undefined4 *)pcVar14 = *(undefined4 *)pcVar4;
        pcVar4 = pcVar4 + 4;
        pcVar14 = pcVar14 + 4;
      }
      for (uVar8 = uVar8 & 3; uVar8 != 0; uVar8 = uVar8 - 1) {
        *pcVar14 = *pcVar4;
        pcVar4 = pcVar4 + 1;
        pcVar14 = pcVar14 + 1;
      }
      thunk_FUN_0042ef00();
      FUN_004b364e();
      thunk_FUN_0040fb60();
      FUN_004b364e();
      FUN_004b4765();
      uVar7 = thunk_FUN_00453440();
      *(undefined4 *)(*piVar1 + 0xe0) = uVar7;
      thunk_FUN_00415af0();
      (&DAT_0055bad8)[uVar10 * 0x229] = (&DAT_0055bad8)[uVar10 * 0x229] + 1;
      cVar3 = thunk_FUN_004a4b30();
      pvVar11 = pvStack_c;
    }
    (&DAT_0055bae0)[uVar10 * 0x229] = DAT_005a95a8;
    uVar7 = thunk_FUN_0049a450();
    (&DAT_0055badc)[uVar10 * 0x229] = uVar7;
    puVar13 = &DAT_00635728;
    puVar12 = &DAT_0055bae4 + uVar10 * 0x229;
    for (iVar5 = 0x21; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar12 = *puVar13;
      puVar13 = puVar13 + 1;
      puVar12 = puVar12 + 1;
    }
    puVar13 = &DAT_00635728;
    for (iVar5 = 0x21; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar13 = 0;
      puVar13 = puVar13 + 1;
    }
    thunk_FUN_00429f00();
    DAT_005a95a8 = 0;
    iVar5 = (&DAT_0055bb6c)[uVar10 * 0x229];
    thunk_FUN_004a4a00();
    puStack_8 = (undefined1 *)((int)pvVar11 * 8);
    uStack_4 = 0;
    thunk_FUN_0042ebd0();
    pvVar11 = (void *)((int)pvVar11 + iVar5);
    DAT_0055b2d0 = DAT_0055b2d0 + 1;
    pvStack_c = pvVar11;
    cVar3 = thunk_FUN_004a4b30();
  }
  puStack_8 = (undefined1 *)((int)pvVar11 * 8);
  uStack_4 = 0;
  thunk_FUN_0042ebd0();
  uVar10 = DAT_0055b2d0;
  uVar8 = 0xffffffff;
  pcVar4 = s_world_textures_8BIT__004da8f4;
  do {
    pcVar14 = pcVar4;
    if (uVar8 == 0) break;
    uVar8 = uVar8 - 1;
    pcVar14 = pcVar4 + 1;
    cVar3 = *pcVar4;
    pcVar4 = pcVar14;
  } while (cVar3 != '\0');
  uVar8 = ~uVar8;
  pcVar4 = pcVar14 + -uVar8;
  pcVar14 = s_world_textures_8BIT__004d52ec;
  for (uVar9 = uVar8 >> 2; uVar9 != 0; uVar9 = uVar9 - 1) {
    *(undefined4 *)pcVar14 = *(undefined4 *)pcVar4;
    pcVar4 = pcVar4 + 4;
    pcVar14 = pcVar14 + 4;
  }
  for (uVar8 = uVar8 & 3; uVar8 != 0; uVar8 = uVar8 - 1) {
    *pcVar14 = *pcVar4;
    pcVar4 = pcVar4 + 1;
    pcVar14 = pcVar14 + 1;
  }
  if (uVar10 == 0) {
    thunk_FUN_0042ec60();
  }
  DAT_00563d18 = 1;
  DAT_00563d1c = 0;
  DAT_00563d24 = 0;
  DAT_00563d20 = &DAT_0055b2d8;
  __ftol();
  (*DAT_005ccd64)();
  (*DAT_005ccd5c)();
  (*DAT_005ccd58)();
  thunk_FUN_00495230();
  puVar13 = DAT_00563d20;
  DAT_005a95a8 = DAT_00563d20[0x202];
  puVar12 = (undefined4 *)DAT_00563d20[0x201];
  puVar15 = &DAT_0057fe00;
  for (uVar10 = (uint)(DAT_00563d20[0x202] * 0x8c) >> 2; uVar10 != 0; uVar10 = uVar10 - 1) {
    *puVar15 = *puVar12;
    puVar12 = puVar12 + 1;
    puVar15 = puVar15 + 1;
  }
  for (iVar5 = 0; iVar5 != 0; iVar5 = iVar5 + -1) {
    *(undefined1 *)puVar15 = *(undefined1 *)puVar12;
    puVar12 = (undefined4 *)((int)puVar12 + 1);
    puVar15 = (undefined4 *)((int)puVar15 + 1);
  }
  puVar13 = puVar13 + 0x203;
  puVar12 = &DAT_00635728;
  for (iVar5 = 0x21; iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar12 = *puVar13;
    puVar13 = puVar13 + 1;
    puVar12 = puVar12 + 1;
  }
  thunk_FUN_00429eb0();
  thunk_FUN_004a4a00();
  ExceptionList = in_stack_0000147c;
  return;
}


