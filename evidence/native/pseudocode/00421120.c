// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00421120

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00421120(int param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  int iVar5;
  
  fVar1 = *(float *)(param_1 + 0xc);
  fVar2 = _DAT_004c75b0 - *(float *)(param_1 + 8);
  fVar4 = fVar1 - *(float *)(param_1 + 0xc);
  fVar3 = _DAT_004c75ac - *(float *)(param_1 + 0x10);
  if ((SQRT(fVar2 * fVar2 + fVar4 * fVar4 + fVar3 * fVar3) < (float)_DAT_004c75a0) &&
     (DAT_00523854 == -1)) {
    DAT_00523854 = 0;
    iVar5 = thunk_FUN_004406d0(&DAT_004cf634);
    if (iVar5 == -1) {
      thunk_FUN_0042ec60(s_Ty_pizdo__ma_byc_klatka_z_nazwa_T_004cf604);
    }
    thunk_FUN_0043fcf0(iVar5,1,0);
    *(undefined4 *)(param_1 + 8) = 0x43320000;
    *(float *)(param_1 + 0xc) = fVar1;
    *(undefined4 *)(param_1 + 0x10) = 0xc3590000;
    *(float *)(param_1 + 0xc) = *(float *)(param_1 + 0xc) + _DAT_004c7118;
    thunk_FUN_004083b0(param_1,7,0);
    *(undefined1 *)(param_1 + 0x60) = 0x48;
  }
  return;
}


