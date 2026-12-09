/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041465c FUN_0041465c
 * Signature and identifiers may be inferred. Body: 0041465c-004146c4
 * Decompiler message: 
 */

void FUN_0041465c(int param_1,int *param_2)

{
  undefined4 local_8;
  
  local_8 = 0;
  if (param_2[8] != 0) {
    local_8 = *(undefined4 *)(param_2[8] + 0x18);
  }
  (**(code **)(*param_2 + 4))
            (param_2,&DAT_004146d0,*(short *)(param_1 + 0x18) != (short)local_8,&LAB_00414430,
             param_1,&LAB_00414408,param_1);
  (**(code **)(*param_2 + 4))
            (param_2,&DAT_004146e0,local_8._2_2_ != *(short *)(param_1 + 0x1a),&LAB_0041443c,param_1
             ,&LAB_0041441c,param_1);
  return;
}

