// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040272a

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00431e70(void)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined4 *puVar6;
  undefined2 *puVar7;
  undefined1 *puVar8;
  short *psVar9;
  short *psVar10;
  char *pcVar11;
  char *pcVar12;
  bool bVar13;
  char cStack_21;
  uint uStack_20;
  int iStack_1c;
  int iStack_18;
  char *pcStack_14;
  uint uStack_10;
  uint uStack_c;
  undefined1 uStack_8;
  undefined1 uStack_7;
  undefined2 uStack_6;
  undefined2 uStack_4;
  undefined1 uStack_2;
  undefined1 uStack_1;
  
  uStack_c = DAT_0053eb78;
  puVar8 = &DAT_0052b2f8;
  uStack_20 = 0;
  uVar5 = DAT_0053eb78;
  pcVar12 = DAT_0052620c;
  if (DAT_0053eb78 != 0) {
    do {
      pcStack_14 = pcVar12;
      iStack_1c = __ftol();
      iStack_18 = __ftol();
      if (*(int *)(puVar8 + 0x10) != 0x24) {
        thunk_FUN_0042ec60(s_dw2record__must_by_rot_CTRL2_EUL_004d0638);
      }
      if (*pcVar12 != puVar8[1]) {
        cStack_21 = puVar8[1] != '\0';
        DAT_00526204 = DAT_00526204 + 1;
        if (0xffeff < DAT_005261f4 + 1U) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 4;
        iVar3 = DAT_005261f4 + 1;
        uVar4 = DAT_005261f4 + 2;
        DAT_005261f4 = iVar3;
        if (0xffeff < uVar4) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined1 *)(DAT_005261ec + DAT_005261f4) = (undefined1)uStack_20;
        iVar3 = DAT_005261f4 + 1;
        uVar4 = DAT_005261f4 + 2;
        DAT_005261f4 = iVar3;
        if (0xffeff < uVar4) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(char *)(DAT_005261ec + DAT_005261f4) = cStack_21;
        DAT_005261f4 = DAT_005261f4 + 1;
      }
      if (puVar8[1] != '\0') {
        if ((uint)(byte)pcVar12[0x78] != *(uint *)(puVar8 + 0x184)) {
          cStack_21 = (char)*(uint *)(puVar8 + 0x184);
          DAT_00526204 = DAT_00526204 + 1;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0xf;
          iVar3 = DAT_005261f4 + 1;
          uVar5 = DAT_005261f4 + 2;
          DAT_005261f4 = iVar3;
          if (0xffeff < uVar5) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = (undefined1)uStack_20;
          iVar3 = DAT_005261f4 + 1;
          uVar5 = DAT_005261f4 + 2;
          DAT_005261f4 = iVar3;
          if (0xffeff < uVar5) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(char *)(DAT_005261ec + DAT_005261f4) = cStack_21;
          DAT_005261f4 = DAT_005261f4 + 1;
        }
        uVar5 = *(uint *)(puVar8 + 0x7c);
        if (*(uint *)(pcVar12 + 100) != uVar5) {
          if (((uVar5 ^ *(uint *)(pcVar12 + 100)) & 0xffffff) == 0) {
            cStack_21 = puVar8[0x7f];
            DAT_00526204 = DAT_00526204 + 1;
            if (0xffeff < DAT_005261f4 + 1U) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 1;
            iVar3 = DAT_005261f4 + 1;
            uVar5 = DAT_005261f4 + 2;
            DAT_005261f4 = iVar3;
            if (0xffeff < uVar5) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined1 *)(DAT_005261ec + DAT_005261f4) = (undefined1)uStack_20;
            iVar3 = DAT_005261f4 + 1;
            uVar5 = DAT_005261f4 + 2;
            DAT_005261f4 = iVar3;
            if (0xffeff < uVar5) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(char *)(DAT_005261ec + DAT_005261f4) = cStack_21;
            DAT_005261f4 = DAT_005261f4 + 1;
          }
          else {
            DAT_00526204 = DAT_00526204 + 1;
            uStack_10 = uVar5;
            if (0xffeff < DAT_005261f4 + 1U) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0;
            iVar3 = DAT_005261f4 + 1;
            uVar5 = DAT_005261f4 + 2;
            DAT_005261f4 = iVar3;
            if (0xffeff < uVar5) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined1 *)(DAT_005261ec + DAT_005261f4) = (undefined1)uStack_20;
            DAT_005261f4 = DAT_005261f4 + 1;
            thunk_FUN_00431540(&uStack_10,4);
          }
        }
        if ((((*(int *)(pcVar12 + 0x54) != *(int *)(puVar8 + 0x60)) ||
             (*(int *)(pcVar12 + 0x4c) != iStack_1c)) ||
            (*(int *)(pcVar12 + 0x58) != *(int *)(puVar8 + 100))) ||
           ((*(int *)(pcVar12 + 0x50) != iStack_18 ||
            (*(int *)(pcVar12 + 0x5c) != *(int *)(puVar8 + 0x68))))) {
          uStack_8 = puVar8[0x60];
          uStack_7 = puVar8[100];
          uStack_4 = (undefined2)iStack_18;
          uStack_6 = (undefined2)iStack_1c;
          uStack_2 = puVar8[0x68];
          DAT_00526204 = DAT_00526204 + 1;
          uStack_1 = puVar8[0x6c];
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 2;
          iVar3 = DAT_005261f4 + 1;
          uVar5 = DAT_005261f4 + 2;
          DAT_005261f4 = iVar3;
          if (0xffeff < uVar5) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = (undefined1)uStack_20;
          DAT_005261f4 = DAT_005261f4 + 1;
          thunk_FUN_00431540(&uStack_8,8);
        }
        cVar1 = puVar8[3];
        if (pcVar12[1] != cVar1) {
          DAT_00526204 = DAT_00526204 + 1;
          cStack_21 = cVar1;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 3;
          iVar3 = DAT_005261f4 + 1;
          uVar5 = DAT_005261f4 + 2;
          DAT_005261f4 = iVar3;
          if (0xffeff < uVar5) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = (undefined1)uStack_20;
          DAT_005261f4 = DAT_005261f4 + 1;
          thunk_FUN_00431540(&cStack_21,1);
        }
        if ((((float)_DAT_004c7180 < ABS(*(float *)(pcVar12 + 0x38) - *(float *)(puVar8 + 0x44))) ||
            ((float)_DAT_004c7180 < ABS(*(float *)(pcVar12 + 0x3c) - *(float *)(puVar8 + 0x48)))) ||
           ((float)_DAT_004c7180 < ABS(*(float *)(pcVar12 + 0x40) - *(float *)(puVar8 + 0x4c)))) {
          DAT_00526204 = DAT_00526204 + 1;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 5;
          iVar3 = DAT_005261f4 + 1;
          uVar5 = DAT_005261f4 + 2;
          DAT_005261f4 = iVar3;
          if (0xffeff < uVar5) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = (undefined1)uStack_20;
          iVar3 = DAT_005261f4 + 1;
          uVar5 = DAT_005261f4 + 0x11;
          DAT_005261f4 = iVar3;
          if (0xffeff < uVar5) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          puVar6 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
          *puVar6 = *(undefined4 *)(puVar8 + 0x44);
          puVar6[1] = *(undefined4 *)(puVar8 + 0x48);
          puVar6[2] = *(undefined4 *)(puVar8 + 0x4c);
          puVar6[3] = *(undefined4 *)(puVar8 + 0x50);
          DAT_005261f4 = DAT_005261f4 + 0x10;
        }
        pcVar12 = pcStack_14;
        iVar3 = 3;
        bVar13 = true;
        psVar9 = (short *)(pcStack_14 + 8);
        psVar10 = (short *)(puVar8 + 0x14);
        do {
          if (iVar3 == 0) break;
          iVar3 = iVar3 + -1;
          bVar13 = *psVar9 == *psVar10;
          psVar9 = psVar9 + 1;
          psVar10 = psVar10 + 1;
        } while (bVar13);
        if (!bVar13) {
          if ((*(short *)(pcStack_14 + 8) == *(short *)(puVar8 + 0x14)) &&
             (*(short *)(pcStack_14 + 0xc) == *(short *)(puVar8 + 0x18))) {
            uStack_10 = (uint)*(ushort *)(puVar8 + 0x16);
            DAT_00526204 = DAT_00526204 + 1;
            if (0xffeff < DAT_005261f4 + 1U) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 7;
            iVar3 = DAT_005261f4 + 1;
            uVar5 = DAT_005261f4 + 2;
            DAT_005261f4 = iVar3;
            if (0xffeff < uVar5) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined1 *)(DAT_005261ec + DAT_005261f4) = (undefined1)uStack_20;
            iVar3 = DAT_005261f4 + 1;
            uVar5 = DAT_005261f4 + 3;
            DAT_005261f4 = iVar3;
            if (0xffeff < uVar5) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined2 *)(DAT_005261ec + DAT_005261f4) = (undefined2)uStack_10;
            DAT_005261f4 = DAT_005261f4 + 2;
          }
          else {
            DAT_00526204 = DAT_00526204 + 1;
            if (0xffeff < DAT_005261f4 + 1U) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 6;
            iVar3 = DAT_005261f4 + 1;
            uVar5 = DAT_005261f4 + 2;
            DAT_005261f4 = iVar3;
            if (0xffeff < uVar5) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined1 *)(DAT_005261ec + DAT_005261f4) = (undefined1)uStack_20;
            iVar3 = DAT_005261f4 + 1;
            uVar5 = DAT_005261f4 + 7;
            DAT_005261f4 = iVar3;
            if (0xffeff < uVar5) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            puVar6 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
            *puVar6 = *(undefined4 *)(puVar8 + 0x14);
            *(undefined2 *)(puVar6 + 1) = *(undefined2 *)(puVar8 + 0x18);
            DAT_005261f4 = DAT_005261f4 + 6;
          }
        }
        if ((float)_DAT_004c7020 < ABS(*(float *)(pcVar12 + 0x48) - *(float *)(puVar8 + 0x54))) {
          DAT_00526204 = DAT_00526204 + 1;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 8;
          iVar3 = DAT_005261f4 + 1;
          uVar5 = DAT_005261f4 + 2;
          DAT_005261f4 = iVar3;
          if (0xffeff < uVar5) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = (undefined1)uStack_20;
          iVar3 = DAT_005261f4 + 1;
          uVar5 = DAT_005261f4 + 5;
          DAT_005261f4 = iVar3;
          if (0xffeff < uVar5) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined4 *)(DAT_005261ec + DAT_005261f4) = *(undefined4 *)(puVar8 + 0x54);
          DAT_005261f4 = DAT_005261f4 + 4;
        }
        if (*(int *)(puVar8 + 0x11c) != 0) {
          if (*(int *)(pcVar12 + 0x70) != *(int *)(puVar8 + 0x124)) {
            DAT_00526204 = DAT_00526204 + 1;
            if (0xffeff < DAT_005261f4 + 1U) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0xd;
            iVar3 = DAT_005261f4 + 1;
            uVar5 = DAT_005261f4 + 2;
            DAT_005261f4 = iVar3;
            if (0xffeff < uVar5) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined1 *)(DAT_005261ec + DAT_005261f4) = (undefined1)uStack_20;
            iVar3 = DAT_005261f4 + 1;
            uVar5 = DAT_005261f4 + 4;
            DAT_005261f4 = iVar3;
            if (0xffeff < uVar5) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            puVar7 = (undefined2 *)(DAT_005261ec + DAT_005261f4);
            *puVar7 = *(undefined2 *)(puVar8 + 0x124);
            *(undefined1 *)(puVar7 + 1) = puVar8[0x126];
            DAT_005261f4 = DAT_005261f4 + 3;
          }
          if ((float)_DAT_004c7180 < ABS(*(float *)(pcVar12 + 0x74) - *(float *)(puVar8 + 0x120))) {
            DAT_00526204 = DAT_00526204 + 1;
            if (0xffeff < DAT_005261f4 + 1U) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0xe;
            iVar3 = DAT_005261f4 + 1;
            uVar5 = DAT_005261f4 + 2;
            DAT_005261f4 = iVar3;
            if (0xffeff < uVar5) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined1 *)(DAT_005261ec + DAT_005261f4) = (undefined1)uStack_20;
            iVar3 = DAT_005261f4 + 1;
            uVar5 = DAT_005261f4 + 5;
            DAT_005261f4 = iVar3;
            if (0xffeff < uVar5) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined4 *)(DAT_005261ec + DAT_005261f4) = *(undefined4 *)(puVar8 + 0x120);
            DAT_005261f4 = DAT_005261f4 + 4;
          }
        }
        if ((*(int *)(puVar8 + 0x8c) != -1) && (*(int *)(pcVar12 + 0x6c) != *(int *)(puVar8 + 0x90))
           ) {
          if (*(int *)(puVar8 + 0x90) == 0) {
            DAT_00526204 = DAT_00526204 + 1;
            if (0xffeff < DAT_005261f4 + 1U) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0xb;
          }
          else {
            DAT_00526204 = DAT_00526204 + 1;
            if (0xffeff < DAT_005261f4 + 1U) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0xc;
          }
          uVar5 = DAT_005261f4 + 2;
          DAT_005261f4 = DAT_005261f4 + 1;
          if (0xffeff < uVar5) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = (undefined1)uStack_20;
          DAT_005261f4 = DAT_005261f4 + 1;
        }
        pcVar12[0x78] = puVar8[0x184];
        *(undefined4 *)(pcVar12 + 100) = *(undefined4 *)(puVar8 + 0x7c);
        puVar6 = (undefined4 *)(puVar8 + 0x10);
        pcVar11 = pcVar12;
        for (iVar3 = 0x12; pcVar11 = pcVar11 + 4, iVar3 != 0; iVar3 = iVar3 + -1) {
          *(undefined4 *)pcVar11 = *puVar6;
          puVar6 = puVar6 + 1;
        }
        uVar2 = *(undefined4 *)(puVar8 + 0x60);
        *(int *)(pcVar12 + 0x4c) = iStack_1c;
        *(undefined4 *)(pcVar12 + 0x54) = uVar2;
        *(undefined4 *)(pcVar12 + 0x58) = *(undefined4 *)(puVar8 + 100);
        *(int *)(pcVar12 + 0x50) = iStack_18;
        *(undefined4 *)(pcVar12 + 0x5c) = *(undefined4 *)(puVar8 + 0x68);
        *(undefined4 *)(pcVar12 + 0x60) = *(undefined4 *)(puVar8 + 0x6c);
        pcVar12[1] = puVar8[3];
        *(undefined4 *)(pcVar12 + 0x68) = *(undefined4 *)(puVar8 + 0x84);
        *(undefined4 *)(pcVar12 + 0x6c) = *(undefined4 *)(puVar8 + 0x90);
        *(undefined4 *)(pcVar12 + 0x70) = *(undefined4 *)(puVar8 + 0x124);
        *(undefined4 *)(pcVar12 + 0x74) = *(undefined4 *)(puVar8 + 0x120);
        uVar5 = uStack_c;
        pcVar12 = pcStack_14;
      }
      *pcVar12 = puVar8[1];
      puVar8 = puVar8 + 400;
      uStack_20 = uStack_20 + 1;
      pcVar12 = pcVar12 + 0x7c;
    } while (uStack_20 < uVar5);
  }
  return;
}


