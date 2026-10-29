// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00403035

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __fastcall thunk_FUN_004308f0(undefined4 param_1,float param_2)

{
  float fVar1;
  float *pfVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  float *pfVar6;
  undefined4 *puVar7;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar9;
  float *pfVar8;
  float *pfVar10;
  float *pfVar11;
  bool bVar12;
  undefined1 uStack_29;
  float *pfStack_28;
  uint uStack_24;
  uint uStack_20;
  uint uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  uStack_24 = 0;
  if (DAT_00635798 != 0) {
    pfVar10 = (float *)(DAT_00635794 + 0x128);
    pfVar6 = (float *)(DAT_00526210 + 0x20);
    do {
      uVar5 = uStack_24;
      uVar9 = (undefined2)((uint)param_2 >> 0x10);
      pfStack_28 = pfVar6;
      if (pfVar6[-3] != pfVar10[-7]) {
        uStack_29 = SUB41(pfVar10[-7],0);
        DAT_00526204 = DAT_00526204 + 1;
        uStack_20 = uStack_24;
        if (0xffeff < DAT_005261f4 + 1U) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x60;
        iVar3 = DAT_005261f4 + 1;
        uVar4 = DAT_005261f4 + 3;
        DAT_005261f4 = iVar3;
        if (0xffeff < uVar4) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined2 *)(DAT_005261ec + DAT_005261f4) = (undefined2)uStack_20;
        DAT_005261f4 = DAT_005261f4 + 2;
        thunk_FUN_00431540(&uStack_29,1);
        uVar9 = extraout_var;
      }
      if (((uint)pfVar10[-0x3d] & 0x2000) == 0) {
        if (pfVar6[-5] != pfVar10[-9]) {
          uStack_29 = SUB41(pfVar10[-9],0);
          DAT_00526204 = DAT_00526204 + 1;
          uStack_20 = uVar5;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x61;
          iVar3 = DAT_005261f4 + 1;
          uVar4 = DAT_005261f4 + 3;
          DAT_005261f4 = iVar3;
          if (0xffeff < uVar4) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined2 *)(DAT_005261ec + DAT_005261f4) = (undefined2)uStack_20;
          DAT_005261f4 = DAT_005261f4 + 2;
          thunk_FUN_00431540(&uStack_29,1);
          uVar9 = extraout_var_00;
        }
        if (pfVar6[-6] != pfVar10[-10]) {
          uStack_1c = CONCAT22(uVar9,SUB42(pfVar10[-10],0));
          DAT_00526204 = DAT_00526204 + 1;
          uStack_20 = uVar5;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x62;
          iVar3 = DAT_005261f4 + 1;
          uVar4 = DAT_005261f4 + 3;
          DAT_005261f4 = iVar3;
          if (0xffeff < uVar4) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined2 *)(DAT_005261ec + DAT_005261f4) = (undefined2)uStack_20;
          DAT_005261f4 = DAT_005261f4 + 2;
          thunk_FUN_00431540(&uStack_1c,2);
        }
      }
      if (pfVar6[-8] != pfVar10[-0x32]) {
        uStack_29 = SUB41(pfVar10[-0x32],0);
        DAT_00526204 = DAT_00526204 + 1;
        uStack_1c = uVar5;
        if (0xffeff < DAT_005261f4 + 1U) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 99;
        iVar3 = DAT_005261f4 + 1;
        uVar4 = DAT_005261f4 + 3;
        DAT_005261f4 = iVar3;
        if (0xffeff < uVar4) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined2 *)(DAT_005261ec + DAT_005261f4) = (undefined2)uStack_1c;
        DAT_005261f4 = DAT_005261f4 + 2;
        thunk_FUN_00431540(&uStack_29,1);
      }
      pfVar6 = pfVar10 + -2;
      if ((((float)_DAT_004c7020 < ABS(pfStack_28[-2] - *pfVar6)) ||
          ((float)_DAT_004c7020 < ABS(pfStack_28[-1] - pfVar10[-1]))) ||
         ((float)_DAT_004c7020 < ABS(*pfStack_28 - *pfVar10))) {
        DAT_00526204 = DAT_00526204 + 1;
        uStack_1c = uVar5;
        if (0xffeff < DAT_005261f4 + 1U) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 100;
        iVar3 = DAT_005261f4 + 1;
        uVar4 = DAT_005261f4 + 3;
        DAT_005261f4 = iVar3;
        if (0xffeff < uVar4) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined2 *)(DAT_005261ec + DAT_005261f4) = (undefined2)uStack_1c;
        DAT_005261f4 = DAT_005261f4 + 2;
        thunk_FUN_00431540(pfVar6,0xc);
      }
      if (pfStack_28[-7] != pfVar10[-0x2f]) {
        if ((int)pfVar10[-0x2f] < 0) {
          DAT_00526204 = DAT_00526204 + 1;
          uStack_1c = uVar5;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x6a;
          iVar3 = DAT_005261f4 + 1;
          uVar4 = DAT_005261f4 + 3;
          DAT_005261f4 = iVar3;
          if (0xffeff < uVar4) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined2 *)(DAT_005261ec + DAT_005261f4) = (undefined2)uStack_1c;
          DAT_005261f4 = DAT_005261f4 + 2;
        }
        else {
          fStack_c = pfVar10[-0x2d];
          fStack_8 = pfVar10[-0x2c];
          fStack_10 = pfVar10[-0x2e];
          uStack_20 = CONCAT22((short)((uint)fStack_c >> 0x10),*(undefined2 *)(pfVar10 + -0x2f));
          fStack_4 = pfVar10[-0x2b];
          DAT_00526204 = DAT_00526204 + 1;
          uStack_1c = uVar5;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x69;
          iVar3 = DAT_005261f4 + 1;
          uVar4 = DAT_005261f4 + 3;
          DAT_005261f4 = iVar3;
          if (0xffeff < uVar4) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined2 *)(DAT_005261ec + DAT_005261f4) = (undefined2)uStack_1c;
          DAT_005261f4 = DAT_005261f4 + 2;
          thunk_FUN_00431540(&uStack_20,2);
          thunk_FUN_00431540(&fStack_10,0x10);
        }
      }
      pfStack_28[-5] = pfVar10[-9];
      pfStack_28[-6] = pfVar10[-10];
      pfStack_28[-3] = pfVar10[-7];
      pfStack_28[-8] = pfVar10[-0x32];
      pfStack_28[-7] = pfVar10[-0x2f];
      pfStack_28[-2] = *pfVar6;
      param_2 = pfVar10[-1];
      pfStack_28[-1] = param_2;
      *pfStack_28 = *pfVar10;
      if (pfVar10[-0x43] == 4.2039e-45) {
        if ((((float)_DAT_004c7020 < ABS(pfStack_28[1] - pfVar10[0x14])) ||
            ((float)_DAT_004c7020 < ABS(pfStack_28[2] - pfVar10[0x15]))) ||
           ((float)_DAT_004c7020 < ABS(pfStack_28[3] - pfVar10[0x16]))) {
          DAT_00526204 = DAT_00526204 + 1;
          uStack_1c = uVar5;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x67;
          iVar3 = DAT_005261f4 + 1;
          uVar5 = DAT_005261f4 + 3;
          DAT_005261f4 = iVar3;
          if (0xffeff < uVar5) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined2 *)(DAT_005261ec + DAT_005261f4) = (undefined2)uStack_1c;
          iVar3 = DAT_005261f4 + 2;
          uVar5 = DAT_005261f4 + 0xe;
          DAT_005261f4 = iVar3;
          if (0xffeff < uVar5) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          pfVar6 = (float *)(DAT_005261ec + DAT_005261f4);
          *pfVar6 = pfVar10[0x14];
          pfVar6[1] = pfVar10[0x15];
          param_2 = pfVar10[0x16];
          pfVar6[2] = param_2;
          DAT_005261f4 = DAT_005261f4 + 0xc;
        }
        pfVar2 = pfStack_28;
        pfVar6 = pfVar10 + 8;
        iVar3 = 3;
        bVar12 = true;
        pfVar8 = pfStack_28 + 4;
        pfVar11 = pfVar6;
        do {
          if (iVar3 == 0) break;
          iVar3 = iVar3 + -1;
          bVar12 = *(short *)pfVar8 == *(short *)pfVar11;
          pfVar8 = (float *)((int)pfVar8 + 2);
          pfVar11 = (float *)((int)pfVar11 + 2);
        } while (bVar12);
        if ((!bVar12) || ((float)(uint)*(ushort *)((int)pfStack_28 + 0x16) != pfVar10[7])) {
          uStack_20 = CONCAT22((short)((uint)param_2 >> 0x10),*(undefined2 *)(pfVar10 + 7));
          DAT_00526204 = DAT_00526204 + 1;
          uStack_1c = uStack_24;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x68;
          iVar3 = DAT_005261f4 + 1;
          uVar5 = DAT_005261f4 + 3;
          DAT_005261f4 = iVar3;
          if (0xffeff < uVar5) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined2 *)(DAT_005261ec + DAT_005261f4) = (undefined2)uStack_1c;
          iVar3 = DAT_005261f4 + 2;
          uVar5 = DAT_005261f4 + 4;
          DAT_005261f4 = iVar3;
          if (0xffeff < uVar5) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined2 *)(DAT_005261ec + DAT_005261f4) = (undefined2)uStack_20;
          iVar3 = DAT_005261f4 + 2;
          uVar5 = DAT_005261f4 + 8;
          DAT_005261f4 = iVar3;
          if (0xffeff < uVar5) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          pfVar8 = (float *)(DAT_005261ec + DAT_005261f4);
          *pfVar8 = *pfVar6;
          *(undefined2 *)(pfVar8 + 1) = *(undefined2 *)(pfVar10 + 9);
          DAT_005261f4 = DAT_005261f4 + 6;
        }
        pfVar8 = pfStack_28;
        pfVar2[1] = pfVar10[0x14];
        pfVar2[2] = pfVar10[0x15];
        pfVar2[3] = pfVar10[0x16];
        param_2 = *pfVar6;
        pfVar2[4] = param_2;
        *(undefined2 *)(pfVar2 + 5) = *(undefined2 *)(pfVar10 + 9);
        *(undefined2 *)((int)pfVar2 + 0x16) = *(undefined2 *)(pfVar10 + 7);
        uVar5 = uStack_24;
        if (((uint)pfVar10[-0x3d] & 0x2000) != 0) {
          fVar1 = pfVar10[0x1d];
          if (((((pfStack_28[7] != *(float *)((int)fVar1 + 0x2f0)) ||
                (pfStack_28[6] != *(float *)((int)fVar1 + 0x2ec))) ||
               (pfStack_28[9] != *(float *)((int)fVar1 + 0x2f8))) ||
              ((pfStack_28[8] != *(float *)((int)fVar1 + 0x2f4) ||
               (pfStack_28[10] != *(float *)((int)fVar1 + 0x2fc))))) ||
             (pfStack_28[0xb] != *(float *)((int)fVar1 + 0x300))) {
            uStack_1c = uStack_24;
            DAT_00526204 = DAT_00526204 + 1;
            uStack_18 = CONCAT22(*(undefined2 *)((int)fVar1 + 0x2f0),
                                 CONCAT11(*(undefined1 *)((int)fVar1 + 0x2f4),
                                          *(undefined1 *)((int)fVar1 + 0x2ec)));
            uStack_14 = CONCAT13(*(undefined1 *)((int)fVar1 + 0x2fc),
                                 CONCAT12(*(undefined1 *)((int)fVar1 + 0x300),
                                          *(undefined2 *)((int)fVar1 + 0x2f8)));
            if (0xffeff < DAT_005261f4 + 1U) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x65;
            iVar3 = DAT_005261f4 + 1;
            uVar5 = DAT_005261f4 + 3;
            DAT_005261f4 = iVar3;
            if (0xffeff < uVar5) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined2 *)(DAT_005261ec + DAT_005261f4) = (undefined2)uStack_1c;
            iVar3 = DAT_005261f4 + 2;
            uVar5 = DAT_005261f4 + 10;
            DAT_005261f4 = iVar3;
            if (0xffeff < uVar5) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            puVar7 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
            *puVar7 = uStack_18;
            puVar7[1] = uStack_14;
            DAT_005261f4 = DAT_005261f4 + 8;
          }
          pfVar8[7] = *(float *)((int)fVar1 + 0x2f0);
          pfVar8[6] = *(float *)((int)fVar1 + 0x2ec);
          pfVar8[9] = *(float *)((int)fVar1 + 0x2f8);
          param_2 = *(float *)((int)fVar1 + 0x2f4);
          pfVar8[8] = param_2;
          pfVar8[0xb] = *(float *)((int)fVar1 + 0x300);
          pfVar8[10] = *(float *)((int)fVar1 + 0x2fc);
          uVar5 = uStack_24;
        }
      }
      pfVar6 = pfStack_28 + 0x14;
      pfVar10 = pfVar10 + 0x80;
      uStack_24 = uVar5 + 1;
    } while (uStack_24 < DAT_00635798);
  }
  return;
}


