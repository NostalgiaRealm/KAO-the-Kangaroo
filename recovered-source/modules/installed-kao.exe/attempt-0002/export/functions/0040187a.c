/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040187a thunk_FUN_00449690
 * Signature and identifiers may be inferred. Body: 0040187a-0040187e
 * Decompiler message: 
 */

void thunk_FUN_00449690(int param_1,int param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined *apuStack_420 [4];
  char *pcStack_410;
  undefined1 auStack_400 [1024];
  
  uVar1 = (*DAT_005ccdac)(0xc);
  uVar2 = (*DAT_005ccdac)(0xb);
  thunk_FUN_00447f80(DAT_00632c9c,uVar2,uVar1,DAT_00557d44);
  if (DAT_00632c9c != 0) {
    thunk_FUN_0044cf90();
  }
  if (DAT_00557d44 == 0) {
    if (DAT_00632c9c != 0) {
      (*DAT_005ccd8c)(0x96,0,s___i__ds___s_004d304c,DAT_004d3468,&DAT_00557d94);
    }
    if (DAT_00632ca0 != 0) {
      apuStack_420[0] = &DAT_004d3020;
      apuStack_420[1] = &DAT_004d301c;
      apuStack_420[2] = &DAT_004d3018;
      apuStack_420[3] = &DAT_004d3014;
      pcStack_410 = s_DIPVB_004d300c;
      (*DAT_005ccd8c)(0xb4,0x14,s_dt__i_clip__i_lo__i_ct__i_cd__i_004d3024,DAT_00565c64,DAT_004dfa48
                     );
      (*DAT_005ccd8c)(0xb4,0x24,s__ix_i__i___s__004d2ffc,DAT_00632c88,DAT_00628c74,DAT_00632c98,
                      apuStack_420[DAT_004dfa41]);
      (*DAT_005ccd8c)(0,0x34,s__i_ents___i_wf___i_dl___i_sl___i_004d2fa4,DAT_00632c80,DAT_00632c7c,
                      DAT_00628c78,DAT_00632c90,DAT_00632c94,DAT_00632cc4,DAT_00632ccc,DAT_00632cc8,
                      DAT_00632cd0,DAT_006357ac);
    }
    if (DAT_00632ca8 != 0) {
      uVar1 = (*DAT_005ccdac)(0xe,DAT_005b4598,DAT_005b459c);
      uVar1 = (*DAT_005ccdac)(0xd,uVar1);
      uVar1 = (*DAT_005ccdac)(0xc,0,uVar1);
      uVar1 = (*DAT_005ccdac)(0xb,uVar1);
      (*DAT_005ccd8c)(0x14,0x140,s__6u_rtris___6u_rlines____6u___6u_004d2f34,uVar1);
    }
    if (DAT_004d3464 != 0) {
      if (-1 < DAT_004d2d58) {
        FUN_004b364e(apuStack_420,s_grab_04i_bmp_004d2f24,DAT_004d2d58);
        (*DAT_005ccd8c)(400,400,apuStack_420);
      }
      thunk_FUN_00443540(10,0xb4);
    }
    if (DAT_004cf684 == 0) {
      (*DAT_005ccd8c)(500,10,s__MDK__004d2f1c);
    }
    if (DAT_00632ca4 != 0) {
      uVar1 = thunk_FUN_00464370(auStack_400);
      (*DAT_005ccd8c)(0,0x46,uVar1);
      uVar1 = thunk_FUN_00463870(auStack_400);
      (*DAT_005ccd8c)(0,0x55,uVar1);
      uVar1 = thunk_FUN_00463e90(auStack_400);
      (*DAT_005ccd8c)(0,100,uVar1);
      uVar1 = thunk_FUN_00464110(auStack_400);
      (*DAT_005ccd8c)(0,0x73,uVar1);
      uVar1 = thunk_FUN_004641d0(auStack_400);
      (*DAT_005ccd8c)(0,0x82,uVar1);
      uVar1 = thunk_FUN_00464300(auStack_400);
      (*DAT_005ccd8c)(0,0x91,uVar1);
      uVar1 = thunk_FUN_00428cc0(auStack_400);
      (*DAT_005ccd8c)(0,0xa0,uVar1);
      uVar1 = thunk_FUN_00428d10(auStack_400);
      (*DAT_005ccd8c)(0,0xaf,uVar1);
      uVar1 = thunk_FUN_00428d60(auStack_400);
      (*DAT_005ccd8c)(0,0xbe,uVar1);
      uVar1 = thunk_FUN_00428e80(auStack_400);
      (*DAT_005ccd8c)(0,0xcd,uVar1);
      uVar1 = thunk_FUN_00428f00(auStack_400);
      (*DAT_005ccd8c)(0,0xdc,uVar1);
      uVar1 = thunk_FUN_00428f80(auStack_400);
      (*DAT_005ccd8c)(0,0xeb,uVar1);
      uVar1 = thunk_FUN_00429010(auStack_400);
      (*DAT_005ccd8c)(0,0xfa,uVar1);
    }
  }
  if (param_1 != 0) {
    (*DAT_005ccd50)();
  }
  if (param_2 != 0) {
    DAT_004d2d58 = thunk_FUN_0049bfc0(&DAT_0055a888);
  }
  return;
}

