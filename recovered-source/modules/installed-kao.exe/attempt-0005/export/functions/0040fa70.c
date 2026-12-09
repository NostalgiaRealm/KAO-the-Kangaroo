/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040fa70 FUN_0040fa70
 * Signature and identifiers may be inferred. Body: 0040fa70-0040fb0b
 * Decompiler message: 
 */

void FUN_0040fa70(int param_1,int param_2,undefined4 param_3)

{
  float *pfVar1;
  float *pfVar2;
  int local_c;
  
  thunk_FUN_0042ebd0(&DAT_004cdf80,param_3);
  local_c = 4;
  pfVar2 = (float *)(param_1 + 4);
  pfVar1 = (float *)(param_2 + 8);
  do {
    thunk_FUN_0042ebd0(s__16_12f___16_12f___16_12f___16_1_004cdf28,(double)pfVar2[-1],
                       (double)*pfVar2,(double)*(float *)((param_1 - param_2) + (int)pfVar1),
                       (double)pfVar2[2],(double)pfVar1[-2],(double)pfVar1[-1],(double)*pfVar1,
                       (double)pfVar1[1]);
    pfVar1 = pfVar1 + 4;
    pfVar2 = pfVar2 + 4;
    local_c = local_c + -1;
  } while (local_c != 0);
  return;
}

