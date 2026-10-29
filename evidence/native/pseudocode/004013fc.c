// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004013fc

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_00444d60(int param_1,float *param_2,uint param_3,float param_4)

{
  int iVar1;
  float *pfVar2;
  
  DAT_0054dd70 = param_2;
  pfVar2 = param_2;
  for (iVar1 = 7; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pfVar2 = 0.0;
    pfVar2 = pfVar2 + 1;
  }
  DAT_0054dd64 = param_4 + *(float *)(param_1 + 4);
  DAT_0054dd60 = param_3 | 0x60;
  DAT_0054dd6c = 0xc97423f0;
  DAT_0054dd68 = param_1;
  FUN_00444e90(param_1,DAT_0063573c,DAT_00635738,0);
  FUN_00444e90(param_1,DAT_00635744,DAT_00635740,1);
  FUN_00444e90(param_1,DAT_0063574c,DAT_00635748,0);
  FUN_00444e90(param_1,DAT_00635754,DAT_00635750,1);
  if (param_2[4] == 0.0) {
    return 0;
  }
  *(undefined4 *)(param_1 + 4) = DAT_0054dd6c;
  if (param_2[1] < _DAT_004c7084) {
    *param_2 = -*param_2;
    param_2[1] = -param_2[1];
    param_2[2] = -param_2[2];
    param_2[3] = -param_2[3];
  }
  return 1;
}


