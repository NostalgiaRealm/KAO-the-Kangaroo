// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004017ad

int thunk_FUN_0049bfc0(undefined4 param_1,undefined4 param_2,byte param_3,undefined4 param_4,
                      byte param_5,byte param_6,undefined4 param_7,undefined4 param_8,char param_9,
                      char param_10,undefined4 param_11,char param_12)

{
  char cVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  char *pcVar8;
  uint uVar9;
  uint uVar10;
  uint *puVar11;
  undefined4 *puVar12;
  char *pcVar13;
  uint *puVar14;
  undefined4 *puVar15;
  int iStack00000034;
  int iStack0000004e;
  undefined4 uStack00000052;
  undefined4 uStack00000056;
  undefined4 uStack0000005a;
  uint uStack0000005e;
  int iStack00000062;
  undefined2 uStack00000066;
  undefined4 uStack0000006a;
  int iStack0000006e;
  int iStack00000072;
  uint uStack00000076;
  undefined4 uStack0000007a;
  undefined4 uStack0000007e;
  int in_stack_00002088;
  
  FUN_004b3b20();
  iVar4 = (*DAT_005ccd64)();
  uVar5 = (*DAT_005ccd58)();
  iStack00000034 = (*DAT_005ccd5c)();
  param_11 = (undefined4 *)thunk_FUN_0049a380();
  (*DAT_005ccd6c)();
  if (0x800 < uVar5) {
    return -1;
  }
  iStack0000004e = iStack00000034 * uVar5 * 3 + 0x36;
  uStack0000007a = 0x1000000;
  uStack0000007e = 0x1000000;
  uStack00000052 = 0;
  uStack00000056 = 0x36;
  uStack0000005a = 0x28;
  uStack00000066 = 1;
  uStack0000006a = 0;
  uStack0000005e = uVar5;
  iStack00000062 = iStack00000034;
  iStack0000006e = iStack00000034 * uVar5 * 3;
  iStack00000072 = iStack00000034;
  uStack00000076 = uVar5;
  do {
    if (in_stack_00002088 == 0) {
      FUN_004b364e();
    }
    else {
      FUN_004b364e();
    }
    if (DAT_005cce4c == 0) {
      FUN_004b364e();
    }
    else {
      uVar9 = 0xffffffff;
      pcVar8 = &stack0x00000484;
      do {
        pcVar13 = pcVar8;
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        pcVar13 = pcVar8 + 1;
        cVar1 = *pcVar8;
        pcVar8 = pcVar13;
      } while (cVar1 != '\0');
      uVar9 = ~uVar9;
      pcVar8 = pcVar13 + -uVar9;
      pcVar13 = &stack0x00000084;
      for (uVar10 = uVar9 >> 2; uVar10 != 0; uVar10 = uVar10 - 1) {
        *(undefined4 *)pcVar13 = *(undefined4 *)pcVar8;
        pcVar8 = pcVar8 + 4;
        pcVar13 = pcVar13 + 4;
      }
      for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
        *pcVar13 = *pcVar8;
        pcVar8 = pcVar8 + 1;
        pcVar13 = pcVar13 + 1;
      }
    }
    iVar6 = FUN_004b4199();
    iVar3 = DAT_005ccf70;
    if (iVar6 == 0) {
      iVar6 = FUN_004b4199();
      if (iVar6 == 0) {
        thunk_FUN_0042ec60();
      }
      FUN_004b3eeb();
      iVar6 = (*DAT_005ccd48)();
      if (iVar6 == 0) {
        thunk_FUN_0042ec60();
      }
      iVar7 = (*DAT_005ccd60)();
      if (-1 < iStack00000034 + -1) {
        puVar11 = (uint *)((iStack00000034 + -1) * iVar7 + iVar6);
        do {
          if (iVar4 == 0x10) {
            if (uVar5 != 0) {
              pcVar8 = &stack0x00000885;
              puVar14 = puVar11;
              param_2 = uVar5;
              do {
                uVar2 = (ushort)*puVar14;
                puVar14 = (uint *)((int)puVar14 + 2);
                pcVar8[-1] = (char)(uVar2 >> (param_6 & 0x1f)) << (8U - param_9 & 0x1f);
                *pcVar8 = (char)(uVar2 >> (param_3 & 0x1f)) << (8U - param_10 & 0x1f);
                pcVar8[1] = (char)(uVar2 >> (param_5 & 0x1f)) << (8U - param_12 & 0x1f);
                param_2 = param_2 - 1;
                pcVar8 = pcVar8 + 3;
              } while (param_2 != 0);
            }
          }
          else if (iVar4 == 0x18) {
            if (uVar5 != 0) {
              param_2 = uVar5 + 1 >> 1;
              pcVar8 = &stack0x00000885;
              puVar14 = puVar11;
              do {
                uVar2 = *(ushort *)((int)puVar14 + 2);
                uVar9 = *puVar14;
                pcVar8[-1] = (char)(uVar9 >> (param_6 & 0x1f)) << (8U - param_9 & 0x1f);
                *pcVar8 = (char)(uVar9 >> (param_3 & 0x1f)) << (8U - param_10 & 0x1f);
                uVar10 = (uint)(ushort)puVar14[1] << 8 | (uint)(uVar2 >> 8);
                pcVar8[1] = (char)(uVar9 >> (param_5 & 0x1f)) << (8U - param_12 & 0x1f);
                pcVar8[2] = (char)(uVar10 >> (param_6 & 0x1f)) << (8U - param_9 & 0x1f);
                pcVar8[3] = (char)(uVar10 >> (param_3 & 0x1f)) << (8U - param_10 & 0x1f);
                param_2 = param_2 - 1;
                pcVar8[4] = (char)(uVar10 >> (param_5 & 0x1f)) << (8U - param_12 & 0x1f);
                pcVar8 = pcVar8 + 6;
                puVar14 = (uint *)((int)puVar14 + 6);
              } while (param_2 != 0);
            }
          }
          else if ((iVar4 == 0x20) && (uVar5 != 0)) {
            pcVar8 = &stack0x00000885;
            puVar14 = puVar11;
            param_1 = uVar5;
            do {
              uVar9 = *puVar14;
              puVar14 = puVar14 + 1;
              pcVar8[-1] = (char)(uVar9 >> (param_6 & 0x1f)) << (8U - param_9 & 0x1f);
              *pcVar8 = (char)(uVar9 >> (param_3 & 0x1f)) << (8U - param_10 & 0x1f);
              param_1 = param_1 - 1;
              pcVar8[1] = (char)(uVar9 >> (param_5 & 0x1f)) << (8U - param_12 & 0x1f);
              pcVar8 = pcVar8 + 3;
            } while (param_1 != 0);
          }
          uVar9 = uVar5 * 3;
          puVar12 = (undefined4 *)&stack0x00000884;
          puVar15 = param_11;
          for (uVar10 = uVar9 >> 2; uVar10 != 0; uVar10 = uVar10 - 1) {
            *puVar15 = *puVar12;
            puVar12 = puVar12 + 1;
            puVar15 = puVar15 + 1;
          }
          param_11 = (undefined4 *)((int)param_11 + uVar9);
          for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
            *(undefined1 *)puVar15 = *(undefined1 *)puVar12;
            puVar12 = (undefined4 *)((int)puVar12 + 1);
            puVar15 = (undefined4 *)((int)puVar15 + 1);
          }
          puVar11 = (uint *)((int)puVar11 - iVar7);
          iStack00000034 = iStack00000034 + -1;
        } while (iStack00000034 != 0);
      }
      FUN_004b3eeb();
      FUN_004b40cc();
      thunk_FUN_0049a740();
      (*DAT_005ccd4c)();
      return iVar3;
    }
    FUN_004b40cc();
    DAT_005ccf70 = DAT_005ccf70 + 1;
  } while( true );
}


