// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004019dd

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0041de70(int param_1)

{
  float *pfVar1;
  int iVar2;
  float fVar3;
  undefined4 uVar4;
  int iVar5;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  
  iVar5 = *(int *)(param_1 + 600) + -1;
  *(int *)(param_1 + 600) = iVar5;
  if (iVar5 < 1) {
    pfVar1 = (float *)(param_1 + 8);
    *(float *)(param_1 + 0xc) = *(float *)(param_1 + 0xc) - *(float *)(param_1 + 0x264);
    *(float *)(param_1 + 0x264) = *(float *)(param_1 + 0x264) + (float)_DAT_004c7140;
    fVar3 = -*(float *)(param_1 + 0x268);
    *pfVar1 = *pfVar1 - fVar3 * *(float *)(param_1 + 0x270);
    *(float *)(param_1 + 0xc) = *(float *)(param_1 + 0xc) - fVar3 * *(float *)(param_1 + 0x274);
    *(float *)(param_1 + 0x10) = *(float *)(param_1 + 0x10) - fVar3 * *(float *)(param_1 + 0x278);
    if ((float)_DAT_004c7280 < *(float *)(param_1 + 0x268)) {
      *(float *)(param_1 + 0x268) = *(float *)(param_1 + 0x268) + (float)_DAT_004c7290;
    }
    if (*(float *)(param_1 + 0xc) <= *(float *)(param_1 + 0x260)) {
      fVar3 = (float)_DAT_004c7180;
      *(undefined4 *)(param_1 + 0x268) = 0;
      *(float *)(param_1 + 0xc) = *(float *)(param_1 + 0x260) + fVar3;
      if (*(int *)(param_1 + 0x24c) == 0) {
        uVar4 = thunk_FUN_0049e5c0(s_charact_100tonz_004cf4f4,1,param_1 + 0x178,0x43ce0000,
                                   0x442f0000,0,0);
        thunk_FUN_0049e620(uVar4);
        *(undefined4 *)(param_1 + 0x24c) = 0x96;
        fStack_68 = *pfVar1;
        *(undefined4 *)(param_1 + 0x250) = 100;
        fStack_64 = *(float *)(param_1 + 0xc) + (float)_DAT_004c71f0;
        fStack_60 = *(float *)(param_1 + 0x10);
        thunk_FUN_004764e0(0x1c,&fStack_68,0,1);
      }
    }
    iVar5 = *(int *)(param_1 + 0x24c);
    if (0 < iVar5) {
      iVar2 = *(int *)(param_1 + 0x250);
      if ((iVar5 < iVar2) && (iVar2 + -100 < iVar5)) {
        uVar4 = __ftol();
        *(undefined4 *)(param_1 + 0x144) = uVar4;
      }
      else if (iVar5 < iVar2 + -100) {
        *(undefined4 *)(param_1 + 0x144) = 0xfffffff8;
      }
      if (iVar5 == 1) {
        *(undefined1 *)(param_1 + 0x60) = 8;
        *pfVar1 = DAT_00523870;
        *(undefined4 *)(param_1 + 0xc) = DAT_00523874;
        *(undefined4 *)(param_1 + 0x10) = DAT_00523878;
      }
      *(int *)(param_1 + 0x24c) = iVar5 + -1;
    }
    iVar5 = thunk_FUN_00407b50(param_1,0x41800000);
    if ((((iVar5 != 0) && (DAT_00566998 == 0)) && (*(int *)(param_1 + 0x24c) == 0)) &&
       (0 < *(int *)(param_1 + 0x144))) {
      DAT_00566998 = 0x104;
      thunk_FUN_00463690(CONCAT22((short)((uint)*(int *)(param_1 + 0x144) >> 0x10),
                                  *(short *)(param_1 + 0x18) << 3),0x19,0);
      thunk_FUN_0040b1d0(0,s_Nin_PaIN7__d_004cf5e4,*(undefined4 *)(param_1 + 0x118));
      *(float *)(param_1 + 0x270) = DAT_00578d24 - _DAT_00524920;
      *(float *)(param_1 + 0x274) = DAT_00578d28 - _DAT_00524924;
      *(float *)(param_1 + 0x278) = DAT_00578d2c - _DAT_00524928;
      fVar3 = SQRT(*(float *)(param_1 + 0x278) * *(float *)(param_1 + 0x278) +
                   *(float *)(param_1 + 0x274) * *(float *)(param_1 + 0x274) +
                   *(float *)(param_1 + 0x270) * *(float *)(param_1 + 0x270));
      if (_DAT_004c7084 < fVar3) {
        fVar3 = _DAT_004c707c / fVar3;
        *(float *)(param_1 + 0x270) = fVar3 * *(float *)(param_1 + 0x270);
        *(float *)(param_1 + 0x274) = fVar3 * *(float *)(param_1 + 0x274);
        *(float *)(param_1 + 0x278) = fVar3 * *(float *)(param_1 + 0x278);
      }
      *(undefined4 *)(param_1 + 0x268) = 0x3f800000;
      *(undefined4 *)(param_1 + 0x264) = 0xc0200000;
      fStack_64 = DAT_00578d28 + _DAT_004c7114;
      fStack_68 = DAT_00578d24;
      fStack_60 = DAT_00578d2c;
      thunk_FUN_004764e0(8,&fStack_68,0,1);
      uVar4 = thunk_FUN_0049e5c0(s_charact_100ton_004cf508,1,&DAT_00578d24,0x44000000,0x44800000,0,0
                                );
      thunk_FUN_0049e620(uVar4);
    }
    iVar5 = thunk_FUN_0041da80(param_1);
    if (iVar5 != 0) {
      *(float *)(param_1 + 0x270) = DAT_00578d24 - _DAT_00524920;
      *(float *)(param_1 + 0x274) = DAT_00578d28 - _DAT_00524924;
      *(float *)(param_1 + 0x278) = DAT_00578d2c - _DAT_00524928;
      fVar3 = SQRT(*(float *)(param_1 + 0x278) * *(float *)(param_1 + 0x278) +
                   *(float *)(param_1 + 0x274) * *(float *)(param_1 + 0x274) +
                   *(float *)(param_1 + 0x270) * *(float *)(param_1 + 0x270));
      if (_DAT_004c7084 < fVar3) {
        fVar3 = _DAT_004c707c / fVar3;
        *(float *)(param_1 + 0x270) = fVar3 * *(float *)(param_1 + 0x270);
        *(float *)(param_1 + 0x274) = fVar3 * *(float *)(param_1 + 0x274);
        *(float *)(param_1 + 0x278) = fVar3 * *(float *)(param_1 + 0x278);
      }
      *(float *)(param_1 + 0x270) = *(float *)(param_1 + 0x270) + *(float *)(param_1 + 0x270);
      *(float *)(param_1 + 0x274) = *(float *)(param_1 + 0x274) + *(float *)(param_1 + 0x274);
      *(float *)(param_1 + 0x278) = *(float *)(param_1 + 0x278) + *(float *)(param_1 + 0x278);
      *(undefined4 *)(param_1 + 0x268) = 0x40000000;
      *(undefined4 *)(param_1 + 0x264) = 0xc0200000;
      *(undefined4 *)(param_1 + 0x24c) = 800;
      *(undefined4 *)(param_1 + 0x250) = 0x2ee;
    }
  }
  return;
}


