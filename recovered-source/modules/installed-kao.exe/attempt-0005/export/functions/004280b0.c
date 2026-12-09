/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004280b0 FUN_004280b0
 * Signature and identifiers may be inferred. Body: 004280b0-004282a7
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_004280b0(float *param_1,float *param_2,float param_3)

{
  undefined8 uVar1;
  int iVar2;
  undefined *puVar3;
  bool bVar4;
  undefined4 local_10;
  float local_c;
  undefined4 local_8;
  
  thunk_FUN_00426e90(s_CheckPosition___parms__org___2f__004cfa04,(double)*param_1,(double)param_1[1]
                     ,(double)param_1[2],(double)*param_2,(double)param_2[1],(double)param_2[2],
                     (double)param_3);
  if (DAT_0052488c + 100.0 < param_1[1]) {
    return false;
  }
  local_c = DAT_00578d28 + 50.0;
  local_10 = DAT_00578d24;
  local_8 = DAT_00578d2c;
  iVar2 = thunk_FUN_00425f70(&local_10,0x41800000,param_1,0x41e00000);
  if (iVar2 != 0) {
    return false;
  }
  uVar1 = rdtsc();
  bVar4 = DAT_00557d80 < (uint)uVar1;
  DAT_00557d80 = DAT_00557d80 - (uint)uVar1;
  DAT_00557d84 = (DAT_00557d84 - (int)((ulonglong)uVar1 >> 0x20)) - (uint)bVar4;
  iVar2 = FUN_00428330();
  uVar1 = rdtsc();
  bVar4 = CARRY4(DAT_00557d80,(uint)uVar1);
  DAT_00557d80 = DAT_00557d80 + (uint)uVar1;
  DAT_00557d84 = DAT_00557d84 + (int)((ulonglong)uVar1 >> 0x20) + (uint)bVar4;
  if (iVar2 != 0) {
    return false;
  }
  uVar1 = rdtsc();
  bVar4 = DAT_00557d78 < (uint)uVar1;
  DAT_00557d78 = DAT_00557d78 - (uint)uVar1;
  DAT_00557d7c = (DAT_00557d7c - (int)((ulonglong)uVar1 >> 0x20)) - (uint)bVar4;
  _DAT_00524870 = *param_2;
  _DAT_00524874 = param_2[1];
  _DAT_00524878 = param_2[2];
  _DAT_0052487c = *param_1;
  _DAT_00524880 = param_1[1];
  _DAT_00524884 = param_1[2];
  iVar2 = thunk_FUN_00422060();
  if (iVar2 != 0) {
    puVar3 = (undefined *)0x0;
    _DAT_00524810 = 0;
    _DAT_00524814 = 0.0;
    _DAT_00524818 = 0;
  }
  else {
    _DAT_00524810 = local_10;
    _DAT_00524814 = local_c;
    _DAT_00524818 = local_8;
    puVar3 = &DAT_005248b0;
  }
  DAT_0052480c = (uint)(iVar2 != 0);
  uVar1 = rdtsc();
  bVar4 = CARRY4(DAT_00557d78,(uint)uVar1);
  DAT_00557d78 = DAT_00557d78 + (uint)uVar1;
  DAT_00557d7c = DAT_00557d7c + (int)((ulonglong)uVar1 >> 0x20) + (uint)bVar4;
  return puVar3 == (undefined *)0x0;
}

