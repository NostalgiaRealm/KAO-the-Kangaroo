// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402f09

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00432df0(void)

{
  char cVar1;
  int iVar2;
  undefined1 uVar3;
  int iVar4;
  uint uVar5;
  undefined4 *puVar6;
  float *pfVar7;
  int *piVar8;
  undefined1 uVar9;
  short *psVar10;
  short *psVar11;
  undefined4 *puVar12;
  bool bVar13;
  int iStack_8;
  undefined4 uStack_4;
  
  if (DAT_00578de0 == 0) {
    if (DAT_00525870 != 0) {
      DAT_00525870 = 0;
      DAT_00526204 = DAT_00526204 + 1;
      if (0xffeff < DAT_005261f4 + 1U) {
        thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
      }
      *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x1f;
      DAT_005261f4 = DAT_005261f4 + 1;
    }
  }
  else if (DAT_00525870 == 0) {
    DAT_00525870 = 1;
    iStack_8 = DAT_00578de0 - DAT_00635794 >> 9;
    DAT_00526204 = DAT_00526204 + 1;
    if (0xffeff < DAT_005261f4 + 1U) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x1e;
    DAT_005261f4 = DAT_005261f4 + 1;
    thunk_FUN_00431540(&iStack_8,2);
  }
  if (((byte)DAT_00557d3c & 3) == 0) {
    DAT_00525054 = thunk_FUN_0046d470();
  }
  if ((DAT_00525054 != 0) &&
     ((((float)_DAT_004c7180 < ABS(DAT_0056602c - DAT_00525c94) ||
       ((float)_DAT_004c7180 < ABS(DAT_00566030 - _DAT_00525c98))) ||
      ((float)_DAT_004c7180 < ABS(DAT_00566034 - _DAT_00525c9c))))) {
    DAT_00526204 = DAT_00526204 + 1;
    if (0xffeff < DAT_005261f4 + 1U) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x1b;
    iVar4 = DAT_005261f4 + 1;
    uVar5 = DAT_005261f4 + 0xd;
    DAT_005261f4 = iVar4;
    if (0xffeff < uVar5) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    pfVar7 = (float *)(DAT_005261ec + DAT_005261f4);
    *pfVar7 = DAT_0056602c;
    pfVar7[1] = DAT_00566030;
    pfVar7[2] = DAT_00566034;
    DAT_005261f4 = DAT_005261f4 + 0xc;
  }
  if (DAT_00566028 == 0) {
    iVar4 = thunk_FUN_0046d490();
    if (DAT_00525c8c != iVar4) {
      if (iVar4 == 0) {
        uVar9 = 0x1d;
        uVar3 = 0x1d;
      }
      else {
        uVar9 = 0x1c;
        uVar3 = 0x1c;
      }
      iVar2 = DAT_00526204 + 1;
      if (0xffeff < DAT_005261f4 + 1U) {
        DAT_00526204 = DAT_00526204 + 1;
        thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        uVar3 = uVar9;
        iVar2 = DAT_00526204;
      }
      DAT_00526204 = iVar2;
      *(undefined1 *)(DAT_005261ec + DAT_005261f4) = uVar3;
      DAT_005261f4 = DAT_005261f4 + 1;
      DAT_00525c8c = iVar4;
    }
    if (DAT_004daad0 != DAT_0052586c) {
      uVar3 = (undefined1)DAT_004daad0;
      DAT_00526204 = DAT_00526204 + 1;
      if (0xffeff < DAT_005261f4 + 1U) {
        thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
      }
      *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x1a;
      iVar4 = DAT_005261f4 + 1;
      uVar5 = DAT_005261f4 + 2;
      DAT_005261f4 = iVar4;
      if (0xffeff < uVar5) {
        thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
      }
      *(undefined1 *)(DAT_005261ec + DAT_005261f4) = uVar3;
      DAT_005261f4 = DAT_005261f4 + 1;
      DAT_0052586c = DAT_004daad0;
    }
    cVar1 = DAT_00566058;
    if (DAT_00566058 != DAT_00525cc0) {
      DAT_00526204 = DAT_00526204 + 1;
      if (0xffeff < DAT_005261f4 + 1U) {
        thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
      }
      *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x10;
      iVar4 = DAT_005261f4 + 1;
      uVar5 = DAT_005261f4 + 2;
      DAT_005261f4 = iVar4;
      if (0xffeff < uVar5) {
        thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
      }
      *(char *)(DAT_005261ec + DAT_005261f4) = cVar1;
      DAT_005261f4 = DAT_005261f4 + 1;
    }
    if (DAT_00566058 != '\0') {
      if ((DAT_00525054 == 0) &&
         ((((float)_DAT_004c7180 < ABS(DAT_0056602c - DAT_00525c94) ||
           ((float)_DAT_004c7180 < ABS(DAT_00566030 - _DAT_00525c98))) ||
          ((float)_DAT_004c7180 < ABS(DAT_00566034 - _DAT_00525c9c))))) {
        DAT_00526204 = DAT_00526204 + 1;
        if (0xffeff < DAT_005261f4 + 1U) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x12;
        iVar4 = DAT_005261f4 + 1;
        uVar5 = DAT_005261f4 + 0xd;
        DAT_005261f4 = iVar4;
        if (0xffeff < uVar5) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        pfVar7 = (float *)(DAT_005261ec + DAT_005261f4);
        *pfVar7 = DAT_0056602c;
        pfVar7[1] = DAT_00566030;
        pfVar7[2] = DAT_00566034;
        DAT_005261f4 = DAT_005261f4 + 0xc;
      }
      iVar4 = 3;
      bVar13 = true;
      psVar10 = (short *)&DAT_00566038;
      psVar11 = &DAT_00525ca0;
      do {
        if (iVar4 == 0) break;
        iVar4 = iVar4 + -1;
        bVar13 = *psVar10 == *psVar11;
        psVar10 = psVar10 + 1;
        psVar11 = psVar11 + 1;
      } while (bVar13);
      if (!bVar13) {
        DAT_00526204 = DAT_00526204 + 1;
        if (0xffeff < DAT_005261f4 + 1U) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x13;
        iVar4 = DAT_005261f4 + 1;
        uVar5 = DAT_005261f4 + 7;
        DAT_005261f4 = iVar4;
        if (0xffeff < uVar5) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        puVar6 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
        *puVar6 = DAT_00566038;
        *(undefined2 *)(puVar6 + 1) = (undefined2)DAT_0056603c;
        DAT_005261f4 = DAT_005261f4 + 6;
      }
      if ((DAT_0056605b != DAT_00525cc3) ||
         ((DAT_0056605b != '\0' && (_DAT_00566064 != _DAT_00525ccc)))) {
        if (DAT_0056605b == '\0') {
          DAT_00526204 = DAT_00526204 + 1;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x19;
        }
        else {
          uVar3 = __ftol();
          DAT_00526204 = DAT_00526204 + 1;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x18;
          iVar4 = DAT_005261f4 + 1;
          uVar5 = DAT_005261f4 + 2;
          DAT_005261f4 = iVar4;
          if (0xffeff < uVar5) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = uVar3;
        }
        DAT_005261f4 = DAT_005261f4 + 1;
      }
      if ((DAT_0056605a != DAT_00525cc2) ||
         ((DAT_0056605a != '\0' && ((float)_DAT_004c7180 < ABS(DAT_00566060 - _DAT_00525cc8))))) {
        if (DAT_0056605a == '\0') {
          DAT_00526204 = DAT_00526204 + 1;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x15;
          DAT_005261f4 = DAT_005261f4 + 1;
        }
        else {
          DAT_00526204 = DAT_00526204 + 1;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x14;
          iVar4 = DAT_005261f4 + 1;
          uVar5 = DAT_005261f4 + 5;
          DAT_005261f4 = iVar4;
          if (0xffeff < uVar5) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(float *)(DAT_005261ec + DAT_005261f4) = DAT_00566060;
          DAT_005261f4 = DAT_005261f4 + 4;
        }
      }
      if ((DAT_00566059 != DAT_00525cc1) ||
         ((DAT_00566059 != '\0' && ((float)_DAT_004c7180 < ABS(DAT_0056605c - _DAT_00525cc4))))) {
        if (DAT_00566059 == '\0') {
          DAT_00526204 = DAT_00526204 + 1;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x17;
          DAT_005261f4 = DAT_005261f4 + 1;
        }
        else {
          DAT_00526204 = DAT_00526204 + 1;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x16;
          iVar4 = DAT_005261f4 + 1;
          uVar5 = DAT_005261f4 + 5;
          DAT_005261f4 = iVar4;
          if (0xffeff < uVar5) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(float *)(DAT_005261ec + DAT_005261f4) = DAT_0056605c;
          DAT_005261f4 = DAT_005261f4 + 4;
        }
      }
      if (((((DAT_00566044 != DAT_00525cac) || (DAT_00566040 != DAT_00525ca8)) ||
           (DAT_0056604c != DAT_00525cb4)) ||
          ((DAT_00566048 != DAT_00525cb0 || (DAT_00566050 != DAT_00525cb8)))) ||
         (DAT_00566054 != DAT_00525cbc)) {
        DAT_00526204 = DAT_00526204 + 1;
        iStack_8 = CONCAT22((short)DAT_00566040,
                            CONCAT11((undefined1)DAT_0056604c,(char)DAT_00566044));
        uStack_4._3_1_ = (undefined1)DAT_00566054;
        uStack_4._0_3_ = CONCAT12((char)DAT_00566050,(short)DAT_00566048);
        if (0xffeff < DAT_005261f4 + 1U) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x11;
        iVar4 = DAT_005261f4 + 1;
        uVar5 = DAT_005261f4 + 9;
        DAT_005261f4 = iVar4;
        if (0xffeff < uVar5) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        piVar8 = (int *)(DAT_005261ec + DAT_005261f4);
        *piVar8 = iStack_8;
        piVar8[1] = uStack_4;
        DAT_005261f4 = DAT_005261f4 + 8;
      }
    }
    cVar1 = DAT_0056607c._2_1_;
    if (DAT_0056607c._2_1_ != DAT_00525ce6) {
      DAT_00526204 = DAT_00526204 + 1;
      if (0xffeff < DAT_005261f4 + 1U) {
        thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
      }
      *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x23;
      iVar4 = DAT_005261f4 + 1;
      uVar5 = DAT_005261f4 + 2;
      DAT_005261f4 = iVar4;
      if (0xffeff < uVar5) {
        thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
      }
      *(char *)(DAT_005261ec + DAT_005261f4) = cVar1;
      DAT_005261f4 = DAT_005261f4 + 1;
    }
    if (DAT_0056607c._2_1_ != '\0') {
      if ((((float)_DAT_004c7180 < ABS(DAT_0056606c - _DAT_00525cd4)) ||
          ((float)_DAT_004c7180 < ABS(DAT_00566070 - _DAT_00525cd8))) ||
         ((float)_DAT_004c7180 < ABS(DAT_00566074 - _DAT_00525cdc))) {
        DAT_00526204 = DAT_00526204 + 1;
        if (0xffeff < DAT_005261f4 + 1U) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x21;
        iVar4 = DAT_005261f4 + 1;
        uVar5 = DAT_005261f4 + 0xd;
        DAT_005261f4 = iVar4;
        if (0xffeff < uVar5) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        pfVar7 = (float *)(DAT_005261ec + DAT_005261f4);
        *pfVar7 = DAT_0056606c;
        pfVar7[1] = DAT_00566070;
        pfVar7[2] = DAT_00566074;
        DAT_005261f4 = DAT_005261f4 + 0xc;
      }
      iVar4 = 3;
      bVar13 = true;
      psVar10 = (short *)&DAT_00566078;
      psVar11 = &DAT_00525ce0;
      do {
        if (iVar4 == 0) break;
        iVar4 = iVar4 + -1;
        bVar13 = *psVar10 == *psVar11;
        psVar10 = psVar10 + 1;
        psVar11 = psVar11 + 1;
      } while (bVar13);
      if (!bVar13) {
        DAT_00526204 = DAT_00526204 + 1;
        if (0xffeff < DAT_005261f4 + 1U) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x22;
        iVar4 = DAT_005261f4 + 1;
        uVar5 = DAT_005261f4 + 7;
        DAT_005261f4 = iVar4;
        if (0xffeff < uVar5) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        puVar6 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
        *puVar6 = DAT_00566078;
        *(undefined2 *)(puVar6 + 1) = (undefined2)DAT_0056607c;
        DAT_005261f4 = DAT_005261f4 + 6;
      }
      if (DAT_00566068 != DAT_00525cd0) {
        iStack_8 = DAT_00566068;
        DAT_00526204 = DAT_00526204 + 1;
        if (0xffeff < DAT_005261f4 + 1U) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x20;
        iVar4 = DAT_005261f4 + 1;
        uVar5 = DAT_005261f4 + 3;
        DAT_005261f4 = iVar4;
        if (0xffeff < uVar5) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined2 *)(DAT_005261ec + DAT_005261f4) = (undefined2)iStack_8;
        DAT_005261f4 = DAT_005261f4 + 2;
      }
    }
    puVar6 = &DAT_00566028;
    puVar12 = &DAT_00525c90;
    for (iVar4 = 0x16; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar12 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar12 = puVar12 + 1;
    }
  }
  return;
}


