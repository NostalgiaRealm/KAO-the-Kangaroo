// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402ba3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004212b0(int param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  float10 fVar5;
  uint uStack_60;
  float fStack_5c;
  undefined4 uStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  undefined1 auStack_48 [72];
  
  if ((DAT_00523854 < 0) || (0x27 < DAT_00523854)) {
    fStack_5c = *(float *)(param_1 + 0xc);
    fStack_54 = _DAT_004c75b0 - *(float *)(param_1 + 8);
    uStack_60 = 0x43320000;
    uStack_58 = 0xc3590000;
    fStack_50 = fStack_5c - *(float *)(param_1 + 0xc);
    fStack_4c = _DAT_004c75ac - *(float *)(param_1 + 0x10);
    fVar5 = (float10)thunk_FUN_0040b190(&fStack_54);
    if ((fVar5 < (float10)_DAT_004c75a0) && (DAT_00523854 == -1)) {
      DAT_00523854 = 0;
      iVar4 = thunk_FUN_004406d0(&DAT_004cf634);
      if (iVar4 == -1) {
        thunk_FUN_0042ec60(s_Ty_pizdo__ma_byc_klatka_z_nazwa_T_004cf604);
      }
      thunk_FUN_0043fcf0(iVar4,1,0);
      *(uint *)(param_1 + 8) = uStack_60;
      *(float *)(param_1 + 0xc) = fStack_5c;
      *(undefined4 *)(param_1 + 0x10) = uStack_58;
      *(float *)(param_1 + 0xc) = *(float *)(param_1 + 0xc) + _DAT_004c7118;
      thunk_FUN_004083b0(param_1,7,0);
      *(undefined1 *)(param_1 + 0x60) = 0x48;
    }
  }
  else {
    DAT_00523854 = DAT_00523854 + 1;
    if (DAT_00523854 == 0x28) {
      iVar4 = thunk_FUN_004406d0(&DAT_004cf634);
      if (iVar4 == -1) {
        thunk_FUN_0042ec60(s_Ty_pizdo__ma_byc_klatka_z_nazwa_T_004cf604);
      }
      thunk_FUN_0043fcf0(iVar4,2,0);
    }
  }
  fStack_5c = 0.0;
  uStack_60 = DAT_00513c34;
  thunk_FUN_00408f20(param_1,0,(float)DAT_00513c34);
  thunk_FUN_00420f10(param_1 + 0x178,param_1 + 0x19c,auStack_48,DAT_0052386c);
  thunk_FUN_00496710(DAT_00523898,auStack_48);
  fVar1 = *(float *)(param_1 + 8) - DAT_00578d24;
  fVar3 = *(float *)(param_1 + 0xc) - DAT_00578d28;
  fVar2 = *(float *)(param_1 + 0x10) - DAT_00578d2c;
  if (((SQRT(fVar1 * fVar1 + fVar3 * fVar3 + fVar2 * fVar2) < (float)_DAT_004c75b8) &&
      (*(char *)(param_1 + 0x60) == '\x01')) && (*(int *)(param_1 + 0x58) == 0)) {
    uStack_60 = *(uint *)(param_1 + 8);
    uStack_58 = *(undefined4 *)(param_1 + 0x10);
    fStack_5c = *(float *)(param_1 + 0xc) + _DAT_004c75b4;
    iVar4 = thunk_FUN_00425240(0,1,&uStack_60,0x43480000,1);
    if ((iVar4 == 0) && (0 < DAT_004daad0)) {
      *(undefined1 *)(param_1 + 0x60) = 0x47;
      thunk_FUN_004083b0(param_1,4,0);
    }
  }
  return;
}


