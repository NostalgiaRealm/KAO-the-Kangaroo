/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004029a5 thunk_FUN_00496e50
 * Signature and identifiers may be inferred. Body: 004029a5-004029a9
 * Decompiler message: 
 */

void thunk_FUN_00496e50(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  float *pfVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  float10 extraout_ST0;
  float10 extraout_ST0_00;
  int iStack_ac;
  undefined *puStack_a8;
  int iStack_a4;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined4 uStack_94;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined1 uStack_88;
  undefined1 uStack_87;
  undefined1 uStack_86;
  undefined1 uStack_85;
  undefined1 uStack_84;
  undefined1 uStack_83;
  undefined1 uStack_82;
  undefined1 uStack_81;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined1 uStack_68;
  undefined1 uStack_67;
  undefined1 uStack_66;
  undefined1 uStack_65;
  undefined1 uStack_64;
  undefined1 uStack_63;
  undefined1 uStack_62;
  undefined1 uStack_61;
  float fStack_60;
  float fStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  uint uStack_48;
  float fStack_40;
  float fStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  uint uStack_28;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  
  (*DAT_005ccda8)(1,0);
  if (-1 < DAT_005c8bd8 + -1) {
    puStack_a8 = &DAT_005b4c08;
    iStack_a4 = DAT_005c8bd8;
    do {
      if (*(int *)(puStack_a8 + 0x1c) == 0) {
        iVar3 = thunk_FUN_004a5be0(puStack_a8);
        *(int *)(puStack_a8 + 0x18) = iVar3;
        if (iVar3 != 0) {
          iStack_ac = *(int *)(puStack_a8 + -0x30);
          puVar5 = *(undefined4 **)(puStack_a8 + -0x28);
          if (iStack_ac != 0) {
            puVar6 = puVar5 + 3;
            do {
              if ((*(byte *)((int)puVar6 + 0x15) & 1) != 0) {
                DAT_00632cc8 = DAT_00632cc8 + 1;
                uStack_20 = *puVar5;
                uStack_1c = puVar5[1];
                uStack_10 = *puVar6;
                uStack_18 = puVar5[2];
                uStack_c = puVar6[1];
                uStack_8 = puVar6[2];
                thunk_FUN_00494f00(&fStack_60,&uStack_20,&DAT_0057d728,2);
                if ((uStack_48 & uStack_28) == 0) {
                  uVar1 = puVar6[3];
                  uVar2 = puVar6[4];
                  uStack_90 = 0;
                  uStack_84 = SUB41(&fStack_60,0);
                  uStack_83 = (undefined1)((uint)&fStack_60 >> 8);
                  uStack_82 = (undefined1)((uint)&fStack_60 >> 0x10);
                  uStack_81 = (undefined1)((uint)&fStack_60 >> 0x18);
                  uStack_8c = 0;
                  uStack_88 = (undefined1)uVar1;
                  uStack_87 = (undefined1)((uint)uVar1 >> 8);
                  uStack_86 = (undefined1)((uint)uVar1 >> 0x10);
                  uStack_85 = (undefined1)((uint)uVar1 >> 0x18);
                  uStack_64 = SUB41(&fStack_40,0);
                  uStack_63 = (undefined1)((uint)&fStack_40 >> 8);
                  uStack_62 = (undefined1)((uint)&fStack_40 >> 0x10);
                  uStack_61 = (undefined1)((uint)&fStack_40 >> 0x18);
                  uStack_70 = 0;
                  uStack_6c = 0;
                  uStack_68 = (undefined1)uVar2;
                  uStack_67 = (undefined1)((uint)uVar2 >> 8);
                  uStack_66 = (undefined1)((uint)uVar2 >> 0x10);
                  uStack_65 = (undefined1)((uint)uVar2 >> 0x18);
                  if ((uStack_48 & 0x10) == 0) {
                    if ((uStack_28 & 0x10) != 0) {
                      uStack_66 = __ftol();
                      uStack_67 = __ftol();
                      uStack_68 = __ftol();
                      uStack_65 = __ftol();
                      uStack_38 = 0x41800000;
                      pfVar4 = &fStack_40;
                      fStack_40 = (float)((float10)fStack_60 -
                                         ((float10)fStack_60 - (float10)fStack_40) * extraout_ST0_00
                                         );
                      fStack_3c = (float)((float10)fStack_5c -
                                         ((float10)fStack_5c - (float10)fStack_3c) * extraout_ST0_00
                                         );
                      goto LAB_004971d6;
                    }
                  }
                  else {
                    uStack_86 = __ftol();
                    uStack_87 = __ftol();
                    uStack_88 = __ftol();
                    uStack_85 = __ftol();
                    uStack_58 = 0x41800000;
                    pfVar4 = &fStack_60;
                    fStack_60 = (float)((float10)fStack_40 -
                                       ((float10)fStack_40 - (float10)fStack_60) * extraout_ST0);
                    fStack_5c = (float)((float10)fStack_3c -
                                       ((float10)fStack_3c - (float10)fStack_5c) * extraout_ST0);
LAB_004971d6:
                    thunk_FUN_004954a0(pfVar4,1);
                  }
                  uStack_98 = uStack_58;
                  uStack_a0 = uStack_50;
                  uStack_7c = uStack_2c;
                  uStack_9c = uStack_4c;
                  uStack_94 = uStack_54;
                  uStack_80 = uStack_30;
                  uStack_78 = uStack_38;
                  uStack_74 = uStack_34;
                  (*DAT_005ccda8)(5,*(undefined1 *)(puVar6 + 5));
                  (*DAT_005ccda8)(3,0);
                  thunk_FUN_0043b1e0(&uStack_a0);
                }
              }
              puVar5 = puVar5 + 9;
              puVar6 = puVar6 + 9;
              iStack_ac = iStack_ac + -1;
            } while (iStack_ac != 0);
          }
          FUN_004973e0(*(undefined4 *)(puStack_a8 + -0x1c),*(undefined4 *)(puStack_a8 + -0x24));
          FUN_00497900(*(undefined4 *)(puStack_a8 + -0x10),*(undefined4 *)(puStack_a8 + -0x18));
          FUN_00497730(*(undefined4 *)(puStack_a8 + -4),*(undefined4 *)(puStack_a8 + -0xc));
        }
      }
      puStack_a8 = puStack_a8 + 0x50;
      iStack_a4 = iStack_a4 + -1;
    } while (iStack_a4 != 0);
  }
  return;
}

