// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0043edb0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0043edb0(undefined4 param_1,int param_2)

{
  int iVar1;
  float local_c;
  float local_8;
  float local_4;
  
  iVar1 = DAT_0063575c + param_2 * 0x4c;
  thunk_FUN_00426e90(s_vCameraOriginPos_____i_004d1e04,iVar1);
  local_c = (*(float *)(iVar1 + 0x20) + *(float *)(iVar1 + 0x2c)) * _DAT_004c714c;
  local_8 = (*(float *)(iVar1 + 0x24) + *(float *)(iVar1 + 0x30)) * _DAT_004c714c;
  local_4 = (*(float *)(iVar1 + 0x28) + *(float *)(iVar1 + 0x34)) * _DAT_004c714c;
  thunk_FUN_00429f50(&local_c);
  return 1;
}


