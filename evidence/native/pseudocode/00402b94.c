// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402b94

void thunk_FUN_004ad790(int param_1,int param_2,undefined4 param_3,undefined4 param_4,int param_5)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  uint *puVar11;
  int iVar12;
  uint uVar13;
  uint *puVar14;
  undefined4 *puVar15;
  int unaff_retaddr;
  int iStack00000018;
  
  FUN_004b3b20();
  FUN_004b364e();
  thunk_FUN_004528e0();
  if ((param_5 != 0x300) || (param_2 != 0x240)) {
    thunk_FUN_0042ec60();
  }
  puVar2 = (undefined4 *)&stack0x00000428;
  iVar5 = 0x100;
  do {
    iVar8 = 0;
    puVar2[-2] = 0x300;
    puVar2[-1] = 0;
    *puVar2 = 0x240;
    puVar2[1] = 0;
    puVar2 = puVar2 + 4;
    iVar5 = iVar5 + -1;
    iVar12 = unaff_retaddr;
  } while (iVar5 != 0);
  do {
    iVar5 = 0;
    do {
      iVar3 = (uint)*(byte *)(iVar12 + 3) * 0x10;
      if (iVar5 < *(int *)(&stack0x00000420 + iVar3)) {
        *(int *)(&stack0x00000420 + iVar3) = iVar5;
      }
      if (*(int *)(&stack0x00000424 + iVar3) < iVar5) {
        *(int *)(&stack0x00000424 + iVar3) = iVar5;
      }
      if (iVar8 < *(int *)(&stack0x00000428 + iVar3)) {
        *(int *)(&stack0x00000428 + iVar3) = iVar8;
      }
      if (*(int *)(&stack0x0000042c + iVar3) < iVar8) {
        *(int *)(&stack0x0000042c + iVar3) = iVar8;
      }
      iVar12 = iVar12 + 4;
      iVar5 = iVar5 + 1;
    } while (iVar5 < 0x300);
    iVar8 = iVar8 + 1;
  } while (iVar8 < 0x240);
  iVar5 = thunk_FUN_0049a380();
  thunk_FUN_004479d0();
  thunk_FUN_0049a740();
  FUN_004b364e();
  thunk_FUN_004528e0();
  if ((param_2 != 0x300) || (unaff_retaddr != 0x240)) {
    thunk_FUN_0042ec60();
  }
  iVar12 = thunk_FUN_0049a380();
  thunk_FUN_004479d0();
  thunk_FUN_0049a740();
  FUN_004b364e();
  thunk_FUN_004528e0();
  if ((unaff_retaddr != 0x300) || (param_1 != 0x240)) {
    thunk_FUN_0042ec60();
  }
  iVar8 = thunk_FUN_0049a380();
  thunk_FUN_004479d0();
  thunk_FUN_0049a740();
  puVar11 = (uint *)&stack0x00000434;
  param_1 = 0xff;
  do {
    if ((int)puVar11[-1] <= (int)*puVar11) {
      if ((int)puVar11[1] <= (int)puVar11[2]) {
        puVar11[-1] = (uint)(((longlong)(int)puVar11[-1] * (longlong)DAT_00632c88 & 0xffffffffU) /
                            0x300);
        *puVar11 = ((*puVar11 + 1) * DAT_00632c88 - 1) / 0x300;
        puVar11[1] = (uint)(((longlong)(int)puVar11[1] * (longlong)DAT_00628c74 & 0xffffffffU) /
                           0x240);
        uVar9 = ((puVar11[2] + 1) * DAT_00628c74 - 1) / 0x240;
        puVar11[2] = uVar9;
        uVar13 = (*puVar11 - puVar11[-1]) + 1;
        iVar3 = (uVar9 - puVar11[1]) + 1;
        if (DAT_006473c0 == 0x1f) {
          thunk_FUN_0042ec60();
        }
        iVar1 = DAT_006473c0;
        iVar10 = DAT_006473c0 * 0x110;
        puVar14 = (uint *)(&DAT_00645250 + iVar10);
        for (iVar6 = 0x44; iVar6 != 0; iVar6 = iVar6 + -1) {
          *puVar14 = 0;
          puVar14 = puVar14 + 1;
        }
        uVar4 = thunk_FUN_0049a380();
        (&DAT_00645268)[iVar1 * 0x44] = uVar4;
        uVar4 = thunk_FUN_0049a380();
        (&DAT_0064526c)[iVar1 * 0x44] = uVar4;
        uVar4 = thunk_FUN_0049a380();
        *(undefined4 *)(&DAT_00645270 + iVar10) = uVar4;
        *(undefined4 *)(&DAT_00645260 + iVar10) = 1;
        *(uint *)(&DAT_00645250 + iVar10) = puVar11[-1];
        *(uint *)(&DAT_00645254 + iVar10) = puVar11[1];
        *(uint *)(&DAT_00645258 + iVar10) = uVar13;
        *(int *)(&DAT_0064525c + iVar10) = iVar3;
        (&DAT_00645264)[iVar1 * 0x44] = 0;
        param_3 = 0;
        if (0 < iVar3) {
          iStack00000018 = 0;
          do {
            iVar6 = (puVar11[1] + param_3) * DAT_00632c88 + puVar11[-1];
            puVar2 = (undefined4 *)(iVar12 + iVar6 * 4);
            puVar15 = (undefined4 *)(iStack00000018 + (&DAT_00645268)[iVar1 * 0x44]);
            for (uVar9 = uVar13 & 0x3fffffff; uVar9 != 0; uVar9 = uVar9 - 1) {
              *puVar15 = *puVar2;
              puVar2 = puVar2 + 1;
              puVar15 = puVar15 + 1;
            }
            for (iVar7 = 0; iVar7 != 0; iVar7 = iVar7 + -1) {
              *(undefined1 *)puVar15 = *(undefined1 *)puVar2;
              puVar2 = (undefined4 *)((int)puVar2 + 1);
              puVar15 = (undefined4 *)((int)puVar15 + 1);
            }
            puVar2 = (undefined4 *)(iVar5 + iVar6 * 4);
            puVar15 = (undefined4 *)((&DAT_0064526c)[iVar1 * 0x44] + iStack00000018);
            for (uVar9 = uVar13 & 0x3fffffff; uVar9 != 0; uVar9 = uVar9 - 1) {
              *puVar15 = *puVar2;
              puVar2 = puVar2 + 1;
              puVar15 = puVar15 + 1;
            }
            for (iVar7 = 0; iVar7 != 0; iVar7 = iVar7 + -1) {
              *(undefined1 *)puVar15 = *(undefined1 *)puVar2;
              puVar2 = (undefined4 *)((int)puVar2 + 1);
              puVar15 = (undefined4 *)((int)puVar15 + 1);
            }
            puVar2 = (undefined4 *)(iVar8 + iVar6 * 4);
            puVar15 = (undefined4 *)(iStack00000018 + *(int *)(&DAT_00645270 + iVar10));
            for (uVar9 = uVar13 & 0x3fffffff; uVar9 != 0; uVar9 = uVar9 - 1) {
              *puVar15 = *puVar2;
              puVar2 = puVar2 + 1;
              puVar15 = puVar15 + 1;
            }
            for (iVar6 = 0; iVar6 != 0; iVar6 = iVar6 + -1) {
              *(undefined1 *)puVar15 = *(undefined1 *)puVar2;
              puVar2 = (undefined4 *)((int)puVar2 + 1);
              puVar15 = (undefined4 *)((int)puVar15 + 1);
            }
            param_3 = param_3 + 1;
            iStack00000018 = iStack00000018 + uVar13 * 4;
          } while (param_3 < iVar3);
        }
        DAT_006473c0 = DAT_006473c0 + 1;
      }
    }
    puVar11 = puVar11 + 4;
    param_1 = param_1 + -1;
  } while (param_1 != 0);
  if (DAT_006473c0 == 0) {
    thunk_FUN_0042ec60();
  }
  if (DAT_006473c0 != 0x1f) {
    thunk_FUN_0042ec60();
  }
  thunk_FUN_0049a740();
  thunk_FUN_0049a740();
  DAT_00645264 = 1;
  DAT_006473c8 = iVar5;
  return;
}


