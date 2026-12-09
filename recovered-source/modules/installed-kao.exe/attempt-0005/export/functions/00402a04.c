/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402a04 thunk_FUN_0041d470
 * Signature and identifiers may be inferred. Body: 00402a04-00402a08
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0041d470(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  int iStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  _DAT_004cf1a4 = 0x43200000;
  DAT_005238a0 = 0;
  _DAT_005238a4 = 0;
  DAT_004cf1a8 = 1;
  DAT_004cf1ac = 1;
  DAT_00523854 = 0xffffffff;
  DAT_0052389c = 0;
  DAT_005238b8 = 0;
  _DAT_00523858 = 0xffffffff;
  DAT_005238a8 = 0;
  DAT_005238ac = 0;
  thunk_FUN_0049e5c0(s_engine_enter_004cf5d4,1);
  if (DAT_004d2d48 == 1) {
    DAT_004cf1a0 = 2;
    DAT_004cf1c4 = 3000;
  }
  else if (DAT_004d2d48 == 2) {
    DAT_004cf1a0 = 3;
    DAT_004cf1c4 = 2000;
  }
  else if (DAT_004d2d48 == 4) {
    DAT_004cf1a0 = DAT_004d2d48;
    DAT_004cf1c4 = 0x5dc;
  }
  iVar3 = 0;
  _DAT_00523850 = 0;
  DAT_0052384c = 0;
  DAT_00523848 = 0;
  DAT_00523844 = 0;
  DAT_00523868 = -1;
  iStack_1c = 0;
  if (0 < DAT_00513c30) {
    piVar4 = &DAT_00513e50;
    do {
      if (*piVar4 == 1) {
        DAT_004cd5bc = thunk_FUN_004960c0(s_misc_bosses_2_004cf5c4,2);
        thunk_FUN_0049e5c0(s_charact_capatack_004cf5b0,1);
      }
      if (*piVar4 == 4) {
        if (DAT_004d2d48 == 1) {
          piVar4[-0x79] = 0x3f7df3b6;
        }
        else if (DAT_004d2d48 == 2) {
          piVar4[-0x79] = 0x3f7d70a4;
        }
        else if (DAT_004d2d48 == 4) {
          piVar4[-0x79] = 0x3f7ae148;
        }
        DAT_004cd5bc = thunk_FUN_004960c0(s_misc_bosses_4_004cf5a0,2);
      }
      if (0 < *piVar4) {
        if ((DAT_004d2d48 == 1) || (DAT_004d2d48 == 2)) {
          iVar1 = 0x14;
        }
        else if (DAT_004d2d48 == 4) {
          iVar1 = 0x19;
        }
        else {
          iVar1 = 100;
        }
        piVar4[-0x3e] = iVar1;
      }
      if (*piVar4 == 5) {
        piVar4[-0x3e] = 0;
      }
      if (*piVar4 == 7) {
        if ((char)piVar4[-0x38] == '0') {
          iStack_1c = iStack_1c + 1;
          DAT_0052387c = iVar3;
        }
        else {
          piVar4[-0x34] = piVar4[-0x34] & 0xfffffffc;
          iVar1 = FUN_004b31fd(piVar4 + -0x38);
          if (iVar1 == 0) {
            thunk_FUN_0042ec60(s_Error_in_enemies_def__There_shou_004cf51c);
          }
          (&DAT_0052387c)[iVar1] = iVar3;
          iStack_1c = iStack_1c + 1;
        }
      }
      if (*piVar4 == 5) {
        thunk_FUN_004a3ab0(&DAT_00523870,iVar3);
      }
      if (*piVar4 == 6) {
        DAT_00523868 = iVar3;
        thunk_FUN_0049e5c0(s_charact_100ton_004cf508,1);
        thunk_FUN_0049e5c0(s_charact_100tonz_004cf4f4,1);
        DAT_004cd5bc = thunk_FUN_004960c0(s_misc_bosses_1_004cf4e4,2);
        thunk_FUN_0049e5c0(s_charact_capatack_004cf5b0,1);
      }
      if (*piVar4 == 3) {
        piVar4[0x12] = -1;
        piVar4[0x11] = -1;
        piVar4[0x10] = -1;
        piVar4[0xf] = -1;
        DAT_004cd5bc = thunk_FUN_004960c0(s_misc_bosses_3_004cf4d4,2);
        thunk_FUN_0049e5c0(s_charact_100tonz_004cf4f4,1);
      }
      if (*piVar4 == 4) {
        piVar4[0x12] = -1;
        piVar4[0x11] = -1;
        piVar4[0x10] = -1;
        piVar4[0xf] = -1;
        uVar2 = thunk_FUN_0049e5c0(s_charact_b4_shild_004cf4c0,1,piVar4 + -0x82,0x44968000,
                                   0x45000000,0,0);
        iVar1 = thunk_FUN_0049e620(uVar2);
        piVar4[0x28] = iVar1;
        thunk_FUN_0049e5c0(s_charact_b4_r1_004cf420,1);
        thunk_FUN_0049e5c0(s_charact_b4_r2_004cf410,1);
        thunk_FUN_0049e5c0(s_charact_b4_r3_004cf400,1);
        thunk_FUN_0049e5c0(s_charact_b4_r4_004cf3f0,1);
      }
      iVar3 = iVar3 + 1;
      piVar4 = piVar4 + 0xb8;
    } while (iVar3 < DAT_00513c30);
    if ((iStack_1c == 6) || (iStack_1c < 1)) {
      if (iStack_1c != 0) {
        if ((DAT_004d2d48 & 1) != 0) {
          DAT_00523864 = 4;
          thunk_FUN_004a3e30(DAT_0052387c,DAT_00523888);
          DAT_0052385c = 0x3f333333;
        }
        if ((DAT_004d2d48 & 2) != 0) {
          DAT_00523864 = 5;
          thunk_FUN_004a3e30(DAT_0052387c,DAT_00523884);
          DAT_0052385c = 0x3f4ccccd;
        }
        if ((DAT_004d2d48 & 4) != 0) {
          DAT_00523864 = 6;
          thunk_FUN_004a3e30(DAT_0052387c,DAT_00523880);
          DAT_0052385c = 0x3f666666;
        }
        iVar1 = DAT_0052387c;
        iVar3 = DAT_0052387c * 0xb8;
        (&DAT_00513cbc)[DAT_0052387c * 0xb8] = 0;
        (&DAT_00513cc0)[iVar1 * 0xb8] = 0;
        thunk_FUN_004a3ab0(&DAT_00513c48 + iVar3,iVar1);
        if (DAT_004dc85c == -1) {
          DAT_004dc85c = thunk_FUN_00496390(s_charact_boss5_korek_output_bin_004cf430,
                                            s_charact_boss5_korek_texture_004cf458,0);
        }
        if (DAT_004cf1c0 != -1) {
          thunk_FUN_00496b10(DAT_004cf1c0);
        }
        DAT_004cf1c0 = thunk_FUN_004969b0(0,0,5,0);
        uStack_18 = 0x477fff00;
        uStack_14 = 0x477fff00;
        uStack_10 = 0x477fff00;
        uStack_c = 0xc77fff00;
        uStack_8 = 0xc77fff00;
        uStack_4 = 0xc77fff00;
        thunk_FUN_00496c30(DAT_004cf1c0,&uStack_c,&uStack_18);
        DAT_00523898 = thunk_FUN_00496610(DAT_004cf1c0,DAT_004dc85c);
        *(byte *)(DAT_00523898 + 0x6d) = *(byte *)(DAT_00523898 + 0x6d) & 0xfb;
        *(undefined1 *)(DAT_00523898 + 0x6c) = 0;
        *(byte *)(DAT_00523898 + 0x6d) = *(byte *)(DAT_00523898 + 0x6d) | 1;
      }
    }
    else {
      thunk_FUN_0042ec60(s_Error_in_enemies_def__There_shou_004cf47c);
    }
  }
  DAT_00523860 = 0;
  DAT_004cf1b0 = 0xffffffff;
  DAT_0052386c = 0x3f800000;
  return;
}

