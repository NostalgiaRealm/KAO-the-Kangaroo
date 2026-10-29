// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0048e450

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048e450(int param_1)

{
  float fVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  float10 fVar2;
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
  
  *(int *)(param_1 + 0x88) = *(int *)(param_1 + 0x88) + 1;
  if (DAT_00566044 != DAT_00566c70) {
    *(undefined4 *)(param_1 + 0x88) = 0x1e;
  }
  if (0x32 < *(int *)(param_1 + 0x88)) {
    fVar2 = (float10)thunk_FUN_004991f0();
    if (fVar2 * (float10)_DAT_004c7958 < (float10)_DAT_004c7684) {
      *(undefined4 *)(param_1 + 0x88) = 0;
      fStack_74 = 0.0;
      fStack_70 = 70.0;
      fStack_6c = -30.0;
      fStack_80 = 120.0;
      fStack_7c = 90.0;
      fStack_78 = -30.0;
      thunk_FUN_00466840(&fStack_74,&fStack_74,CONCAT22(extraout_var,DAT_00578d1c._2_2_));
      thunk_FUN_00466840(&fStack_80,&fStack_80,CONCAT22(extraout_var_00,DAT_00578d1c._2_2_));
      fVar1 = SQRT(fStack_80 * fStack_80 + fStack_7c * fStack_7c + fStack_78 * fStack_78);
      if (_DAT_004c7084 < fVar1) {
        fVar1 = _DAT_004c707c / fVar1;
        fStack_80 = fStack_80 * fVar1;
        fStack_7c = fStack_7c * fVar1;
        fStack_78 = fStack_78 * fVar1;
      }
      fStack_74 = DAT_00578d24 + fStack_74;
      fStack_70 = DAT_00578d28 + fStack_70;
      fStack_44 = fStack_80;
      fStack_6c = DAT_00578d2c + fStack_6c;
      fStack_40 = fStack_7c;
      fStack_3c = fStack_78;
      fStack_68 = fStack_74;
      fStack_64 = fStack_70;
      fStack_60 = fStack_6c;
      FUN_00477a10(0x2b,&fStack_68,0);
    }
  }
  return;
}


