/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004021bc thunk_FUN_00421120
 * Signature and identifiers may be inferred. Body: 004021bc-004021c0
 * Decompiler message: 
 */

void thunk_FUN_00421120(int param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  int iVar5;
  
  fVar1 = *(float *)(param_1 + 0xc);
  fVar2 = 178.0 - *(float *)(param_1 + 8);
  fVar4 = fVar1 - *(float *)(param_1 + 0xc);
  fVar3 = -217.0 - *(float *)(param_1 + 0x10);
  if ((SQRT(fVar2 * fVar2 + fVar4 * fVar4 + fVar3 * fVar3) < 210.0) && (DAT_00523854 == -1)) {
    DAT_00523854 = 0;
    iVar5 = thunk_FUN_004406d0(&DAT_004cf634);
    if (iVar5 == -1) {
      thunk_FUN_0042ec60(s_Ty_pizdo__ma_byc_klatka_z_nazwa_T_004cf604);
    }
    thunk_FUN_0043fcf0(iVar5,1,0);
    *(undefined4 *)(param_1 + 8) = 0x43320000;
    *(float *)(param_1 + 0xc) = fVar1;
    *(undefined4 *)(param_1 + 0x10) = 0xc3590000;
    *(float *)(param_1 + 0xc) = *(float *)(param_1 + 0xc) + 32.0;
    thunk_FUN_004083b0(param_1,7,0);
    *(undefined1 *)(param_1 + 0x60) = 0x48;
  }
  return;
}

