/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00445974 FUN_00445974
 * Signature and identifiers may be inferred. Body: 00445974-004459b8
 * Decompiler message: 
 */

void FUN_00445974(int *param_1,int param_2,char param_3)

{
  bool bVar1;
  undefined4 extraout_ECX;
  
  if (param_3 != '\0') {
    bVar1 = thunk_FUN_0042f0ad(param_2,param_1[0x83]);
    if (bVar1) {
      param_1[0x83] = *(int *)(param_2 + 0x24);
    }
  }
  bVar1 = thunk_FUN_0042f0ad(param_2,param_1[0x82]);
  if (bVar1) {
    FUN_004458bc(param_1,(int *)0x0,extraout_ECX);
  }
  return;
}

