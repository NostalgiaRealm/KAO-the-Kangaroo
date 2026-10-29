// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401758

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0043cb50(int param_1)

{
  float *pfVar1;
  undefined2 *puVar2;
  float fVar3;
  int iVar4;
  undefined2 extraout_var;
  float *pfVar5;
  float *pfVar6;
  float *pfVar7;
  float afStack_e0 [10];
  undefined4 uStack_b8;
  float *pfStack_b4;
  float *pfStack_b0;
  float fStack_ac;
  float fStack_a8;
  float fStack_a4;
  float fStack_a0;
  float fStack_9c;
  float fStack_98;
  float *pfStack_94;
  float *pfStack_90;
  float *pfStack_8c;
  undefined2 *puStack_88;
  float *pfStack_84;
  float *pfStack_80;
  float *pfStack_7c;
  float *pfStack_78;
  uint uStack_64;
  undefined2 uStack_5c;
  undefined2 uStack_5a;
  undefined2 uStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float afStack_48 [2];
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  uStack_64 = 0;
  if (DAT_0053eb78 != 0) {
    pfVar5 = (float *)&DAT_0052b3bc;
    do {
      if (*(char *)(pfVar5 + -0x31) == '\0') {
        pfVar1 = pfVar5 + -0x20;
        pfStack_78 = (float *)&DAT_0057d728;
        pfStack_80 = afStack_48;
        pfStack_84 = (float *)0x43cb90;
        pfStack_7c = pfVar1;
        thunk_FUN_0043d090();
        switch(pfVar5[0x32]) {
        case 0.0:
          if (DAT_0055b198 < fStack_40) {
LAB_0043cc94:
            pfVar5[0x31] = 0.0;
          }
          else {
            pfVar5[0x31] = 1.0;
          }
LAB_0043cc9a:
          pfVar5[0x32] = 1.4013e-45;
          break;
        case 1.4013e-45:
          if (pfVar5[0x31] == _DAT_004c7084) {
            if (fStack_40 < _DAT_0055b190) {
              pfVar5[0x32] = 2.8026e-45;
            }
          }
          else if (DAT_0055b198 < fStack_40) {
            pfVar5[0x32] = 4.2039e-45;
          }
          break;
        case 2.8026e-45:
          if ((pfVar5[0x31] < _DAT_004c707c) &&
             (fVar3 = pfVar5[0x31] + _DAT_004c765c, pfVar5[0x31] = fVar3, _DAT_004c707c <= fVar3)) {
            pfVar5[0x31] = 1.0;
            goto LAB_0043cc9a;
          }
          break;
        case 4.2039e-45:
          if ((_DAT_004c7084 < pfVar5[0x31]) &&
             (fVar3 = pfVar5[0x31] - _DAT_004c765c, pfVar5[0x31] = fVar3, fVar3 <= _DAT_004c7084))
          goto LAB_0043cc94;
        }
        if (param_1 == 0) {
          if (pfVar5[-0xd] != 0.0) {
            fVar3 = pfVar5[-0x2e];
            puVar2 = (undefined2 *)
                     (*(int *)(&DAT_00528ce0 + (int)fVar3 * 0xf4) * 0x10 +
                     *(int *)(&DAT_00528cf4 + (int)fVar3 * 0xf4));
            uStack_5c = *puVar2;
            uStack_5a = puVar2[2];
            uStack_58 = puVar2[4];
            pfStack_78 = pfVar5 + -0x2d;
            pfStack_7c = (float *)0x43cd09;
            pfStack_7c = (float *)__ftol();
            pfStack_80 = (float *)pfVar5[-0x19];
            puStack_88 = &uStack_5c;
            pfStack_84 = (float *)0x3;
            pfStack_8c = &fStack_24;
            pfStack_94 = (float *)0x43cd20;
            pfStack_90 = (float *)(&DAT_00528cd8 + (int)fVar3 * 0xf4);
            thunk_FUN_00416440();
            pfVar6 = pfVar5 + -4;
            pfStack_78 = (float *)0x0;
            fStack_24 = fStack_c + fStack_18 + fStack_24;
            fStack_20 = fStack_8 + fStack_14 + fStack_20;
            fStack_1c = fStack_4 + fStack_10 + fStack_1c;
            *pfVar6 = fStack_24 * _DAT_004c7138;
            pfVar5[-3] = fStack_20 * _DAT_004c7138;
            pfVar5[-2] = fStack_1c * _DAT_004c7138;
            pfVar5[-1] = pfVar5[-7] + *pfVar6;
            *pfVar5 = pfVar5[-6] + pfVar5[-3];
            pfVar5[1] = pfVar5[-5] + pfVar5[-2];
            pfVar5[2] = pfVar5[-10] + *pfVar6;
            pfVar5[3] = pfVar5[-9] + pfVar5[-3];
            pfVar5[4] = pfVar5[-8] + pfVar5[-2];
            if (pfVar5[-0xc] == 0.0) {
              fVar3 = pfVar5[-0xb];
              pfVar7 = afStack_e0;
              for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
                *pfVar7 = *pfVar6;
                pfVar6 = pfVar6 + 1;
                pfVar7 = pfVar7 + 1;
              }
              thunk_FUN_00477190(fVar3);
            }
            else {
              pfStack_84 = (float *)pfVar5[-0xe];
              pfStack_7c = (float *)0x0;
              puStack_88 = (undefined2 *)0x43cdd5;
              pfStack_80 = pfVar6;
              fVar3 = (float)thunk_FUN_004764e0();
              pfVar5[-0xb] = fVar3;
              pfVar5[-0xc] = 0.0;
            }
          }
          if (pfVar5[0x16] != 0.0) {
            pfStack_78 = (float *)(float)*(byte *)(pfVar5 + 0x18);
            pfStack_7c = (float *)(float)*(byte *)((int)pfVar5 + 0x61);
            pfStack_80 = (float *)(float)*(byte *)((int)pfVar5 + 0x62);
            pfStack_84 = (float *)pfVar5[0x19];
            puStack_88 = (undefined2 *)0x43ce3b;
            thunk_FUN_00499f20();
            puStack_88 = (undefined2 *)pfVar5[0x17];
            pfStack_8c = (float *)pfVar5[0x19];
            pfStack_90 = (float *)0x43ce48;
            thunk_FUN_00499f60();
            pfStack_94 = (float *)pfVar5[0x19];
            fStack_98 = 6.226992e-39;
            pfStack_90 = pfVar1;
            thunk_FUN_00499f90();
          }
          if ((*(char *)((int)pfVar5 + -0xc3) == '\0') || (pfVar5[0x30] == 0.0)) {
            pfStack_7c = pfVar5 + 0x1a;
            pfStack_78 = (float *)0x1;
            pfStack_80 = (float *)0x43cf45;
            thunk_FUN_0045ac80();
          }
          else {
            pfStack_78 = (float *)0x43ce77;
            pfStack_78 = (float *)__ftol();
            pfStack_7c = (float *)pfVar5[-0x19];
            pfStack_80 = &fStack_3c;
            pfStack_84 = &fStack_30;
            puStack_88 = (undefined2 *)(&DAT_00528cd8 + (int)pfVar5[-0x2e] * 0xf4);
            pfStack_8c = (float *)0x43cea2;
            thunk_FUN_004161c0();
            pfStack_8c = (float *)CONCAT22(extraout_var,*(undefined2 *)((int)pfVar5 + -0xae));
            pfStack_90 = &fStack_54;
            pfStack_94 = &fStack_54;
            fStack_54 = (fStack_3c + fStack_30) * _DAT_004c714c;
            fStack_50 = (fStack_38 + fStack_2c) * _DAT_004c714c;
            fStack_4c = (fStack_34 + fStack_28) * _DAT_004c714c;
            fStack_98 = 6.227212e-39;
            thunk_FUN_00466840();
            fStack_54 = fStack_54 + *pfVar1;
            fStack_98 = pfVar5[-0x16];
            fStack_9c = pfVar5[-0x17];
            fStack_a0 = pfVar5[-0x1a];
            fStack_a4 = pfVar5[-0x18];
            fStack_50 = fStack_50 + pfVar5[-0x1f];
            fStack_a8 = pfVar5[-0x1b];
            fStack_ac = pfVar5[-0x19];
            pfStack_b0 = &fStack_54;
            fStack_4c = fStack_4c + pfVar5[-0x1e];
            pfStack_b4 = pfVar5 + 0x1a;
            uStack_b8 = 0x43cf35;
            thunk_FUN_0045ada0();
          }
        }
      }
      uStack_64 = uStack_64 + 1;
      pfVar5 = pfVar5 + 100;
    } while (uStack_64 < DAT_0053eb78);
  }
  return;
}


