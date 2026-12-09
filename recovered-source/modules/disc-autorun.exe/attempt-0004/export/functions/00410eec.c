/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00410eec reviewed_launcher_00410eec
 * Signature and identifiers may be inferred. Body: 00410eec-00410f4e
 * Decompiler message: 
 */

void reviewed_launcher_00410eec(int *param_1,int param_2)

{
  if ((param_2 < 0) || (param_1[4] <= param_2)) {
    FUN_004103dc(param_1,(undefined4 *)PTR_PTR_0047ccf8,param_2);
  }
  (**(code **)(*param_1 + 0x74))();
  FUN_0040450c(param_1[3] + param_2 * 8,&DAT_0040e47c);
  param_1[4] = param_1[4] + -1;
  if (param_2 < param_1[4]) {
    FUN_00402844((undefined4 *)(param_1[3] + 8 + param_2 * 8),
                 (undefined4 *)(param_1[3] + param_2 * 8),(param_1[4] - param_2) * 8);
  }
  (**(code **)(*param_1 + 0x70))();
  return;
}

