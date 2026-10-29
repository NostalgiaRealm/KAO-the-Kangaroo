/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402c02 thunk_FUN_004207e0
 * Signature and identifiers may be inferred. Body: 00402c02-00402c06
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004207e0(int param_1)

{
  float fVar1;
  undefined4 uVar2;
  undefined2 extraout_var;
  uint uVar3;
  float10 fVar4;
  float fStack_8c;
  float fStack_88;
  float fStack_84;
  float fStack_80;
  float fStack_7c;
  float fStack_78;
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  undefined4 uStack_28;
  
  fStack_88 = 0.0;
  fStack_8c = (_DAT_00513bd4 - DAT_00578d24) * 0.1;
  fStack_84 = (_DAT_00513bdc - DAT_00578d2c) * 0.1;
  fStack_80 = *(float *)(param_1 + 8) - DAT_00578d24;
  fStack_7c = *(float *)(param_1 + 0xc) - DAT_00578d28;
  fStack_78 = *(float *)(param_1 + 0x10) - DAT_00578d2c;
  fVar4 = (float10)thunk_FUN_0040b190(&fStack_80);
  fVar4 = -fVar4;
  fStack_74 = -32.0;
  fStack_70 = 128.0;
  fStack_6c = 256.0;
  fStack_8c = DAT_00578d24 + (float)((float10)fStack_8c * fVar4);
  fStack_84 = (float)(fVar4 * (float10)fStack_84 + (float10)DAT_00578d2c);
  fStack_88 = DAT_00578d28 + (float)(fVar4 * (float10)fStack_88) + 128.0;
  thunk_FUN_00466840(&fStack_74,&fStack_74,
                     CONCAT22(extraout_var,*(short *)(param_1 + 0x18) + 0x1000) << 3);
  fStack_74 = fStack_74 + *(float *)(param_1 + 8);
  fStack_70 = fStack_70 + *(float *)(param_1 + 0xc);
  fStack_6c = fStack_6c + *(float *)(param_1 + 0x10);
  thunk_FUN_004078f0(&fStack_8c,&fStack_74,0);
  fVar4 = (float10)FUN_004b314a();
  fStack_80 = (float)fVar4;
  FUN_004b314a();
  thunk_FUN_00407250(*(undefined4 *)(param_1 + 0x24),fStack_80);
  fVar4 = (float10)FUN_004b314a();
  fStack_80 = (float)fVar4;
  *(float *)(param_1 + 0x24) = (float)fVar4;
  uVar2 = thunk_FUN_004071e0(fStack_80);
  *(undefined4 *)(param_1 + 0x18) = uVar2;
  uVar3 = *(uint *)(param_1 + 0x34) % *(uint *)(param_1 + 0x38);
  if (uVar3 == 0) {
    if (DAT_005238b0 == 0) {
      thunk_FUN_00408660(param_1,0);
      uStack_28 = *(undefined4 *)(param_1 + 0x118);
      fStack_68 = *(float *)(param_1 + 0x178);
      fStack_64 = *(float *)(param_1 + 0x17c);
      fStack_60 = *(float *)(param_1 + 0x180);
      fStack_44 = *(float *)(param_1 + 0x19c) - fStack_68;
      fStack_40 = *(float *)(param_1 + 0x1a0) - fStack_64;
      fStack_3c = *(float *)(param_1 + 0x1a4) - fStack_60;
      fVar1 = SQRT(fStack_44 * fStack_44 + fStack_40 * fStack_40 + fStack_3c * fStack_3c);
      if (0.0 < fVar1) {
        fVar1 = 1.0 / fVar1;
        fStack_44 = fStack_44 * fVar1;
        fStack_40 = fStack_40 * fVar1;
        fStack_3c = fStack_3c * fVar1;
      }
      fStack_44 = fStack_44 * DAT_0052385c;
      fStack_40 = fStack_40 * DAT_0052385c;
      fStack_3c = fStack_3c * DAT_0052385c;
      thunk_FUN_004764e0(0x32,&fStack_68,0,1);
      DAT_00523894 = DAT_00523894 + 1;
      DAT_005238b0 = 8;
    }
LAB_00420ab5:
    if (DAT_00523894 < 5) {
      if (4 < (int)uVar3) {
        fStack_80 = (float)(*(int *)(param_1 + 0x38) + -4);
        fStack_7c = 0.0;
        DAT_0052386c = (float)(int)(uVar3 - 4) / (float)(int)fStack_80;
      }
      *(byte *)(DAT_00523898 + 0x6d) = *(byte *)(DAT_00523898 + 0x6d) | 1;
      goto LAB_00420b0d;
    }
  }
  else if ((4 < (int)uVar3) || ((int)uVar3 < 2)) goto LAB_00420ab5;
  *(byte *)(DAT_00523898 + 0x6d) = *(byte *)(DAT_00523898 + 0x6d) & 0xfe;
  DAT_0052386c = 0.0;
LAB_00420b0d:
  if (DAT_00566998 != 0) {
    *(undefined1 *)(param_1 + 0x60) = 1;
    thunk_FUN_004083b0(param_1,0,0);
    *(undefined4 *)(param_1 + 0x58) = 600;
    DAT_0052386c = 1.0;
    *(byte *)(DAT_00523898 + 0x6d) = *(byte *)(DAT_00523898 + 0x6d) | 1;
    DAT_00523894 = 5;
    return;
  }
  if ((DAT_00523894 == DAT_00523864) || (DAT_004daad0 < 1)) {
    *(undefined1 *)(param_1 + 0x60) = 0x45;
    thunk_FUN_004083b0(param_1,2,0);
    *(byte *)(DAT_00523898 + 0x6d) = *(byte *)(DAT_00523898 + 0x6d) & 0xfe;
  }
  if (DAT_005238b0 != 0) {
    DAT_005238b0 = DAT_005238b0 + -1;
  }
  return;
}

